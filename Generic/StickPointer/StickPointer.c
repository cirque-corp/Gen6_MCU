/*--------------------------------------------------------------------------*\

    Filename       : StickPointer.c
    Description    : conatins core stick pointer code from U1 source
  ------------------
    Date           : 2020-04-10
    Copyright	   : (C) 2020 by Cirque Corporation
                     Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/

#include "StickPointer_GlobalRamMap.h"					// Global variables
#include "FWMisc.h"
#include "StickPointer.h"
#include "StickPointer_Config.h"

/********************************************************************************
+-------------------------------------------------------------------------------+
|  Save the SP_ADC data															|
+-------------------------------------------------------------------------------+
*********************************************************************************/
// this is applying low level filters on the ADC results.
// it is called from the AFE int for each result. 
void Update_ADC_SP_RAW(void)
{
    uint32_t 	filter;
    uint16_t 	*sp_raw;

    // g_SP_Raw
    filter = No_Filter;
    if (g_Image_Filter & cABS_Moving_Average_Enable)
    {
        if (g_Middle_Noise_Timer)	filter = Filter1_2;			// 1/2 moving average
        if (g_Big_Noise_Timer)		filter = Filter1_4;			// 1/4 moving average
    }

    sp_raw = &g_SP_Raw[g_SP_Scan_Counter][0];

    if (filter == No_Filter)
    {
        *sp_raw = *ADC_REG_SP_X;
        *(sp_raw + 1) = *ADC_REG_SP_Y;
        *(sp_raw + 2) = *ADC_REG_SP_Z;
    }
    else if (filter == Filter1_2)
    {
        U16_FIR_Filter_1_2((uint16_t)*ADC_REG_SP_X, (uint16_t*)sp_raw);
        U16_FIR_Filter_1_2((uint16_t)*ADC_REG_SP_Y, (uint16_t*)(sp_raw + 1));
        U16_FIR_Filter_1_2((uint16_t)*ADC_REG_SP_Z, (uint16_t*)(sp_raw + 2));
    }
    else
    {
        U16_FIR_Filter_1_4((uint16_t)*ADC_REG_SP_X, (uint16_t*)sp_raw);		//
        U16_FIR_Filter_1_4((uint16_t)*ADC_REG_SP_Y, (uint16_t*)(sp_raw + 1));	//
        U16_FIR_Filter_1_4((uint16_t)*ADC_REG_SP_Z, (uint16_t*)(sp_raw + 2));	//
    }
}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  SP Scan data update															|
+-------------------------------------------------------------------------------+
*********************************************************************************/
// 176 Update the SP moving average value based on the average value of four integrated data
// Noise cancellation process *: If there is abnormal data in the 4-part data, the abnormal data is excluded.
// Noise cancellation process *: Sum total of 4-part data variation, abnormal noise state is detected, filtering weight changes.

void Update_SP_ADC(void)
{
    uint16_t *sp_raw;
    uint32_t *noise;
    
    uint32_t i, j, k;
    int32_t ave, max, min, delta, sum;

    Clear_UINT16(3, g_SP_AVG);										// Initialize the current average value

    for (i = 0; i < 3; i++)
    {
        //SP sensing RAW data 176 times Creates the average value (X, Y, Z) for 4 integral data
        sp_raw = &g_SP_Raw[0][i];
        delta = 0;
        sum = 0;
        for (j = 0; j < 4; j++, sp_raw += 3)
        {
            sum += *sp_raw;													// Integrated value calculation
            if (j)	delta += Abs((int16_t)((int32_t)(*sp_raw) - (int32_t)(*(sp_raw - 3))));	// sum of the variation
        }

        // SP noise detection variation value
        noise = &g_SP_Noise[i];												//
        
        U32_FIR_SUM4((uint32_t)delta, noise);									//
        
        if ((*noise >> 2) >= (uint16_t)g_SP_Noise_delta_Th)					// Noise check (total fluctuation sum of 4> = noise judgment threshold)
            g_SP_Noise_Continue_Counter = cSP_Noise_Continue_Time;			// Noise filter time set for 3 seconds = 300 * 10ms

        //SP sensing RAW data 176 times Max and Min value check for 4 integral data
        sp_raw = &g_SP_Raw[0][i];
        max = *sp_raw;
        min = *sp_raw;
        for (j = 0; j < 4; j++, sp_raw += 3)
        {
            if (*sp_raw > max)	max = *sp_raw;
            if (*sp_raw < min)	min = *sp_raw;
        }
        ave = sum / 4;

        // Max value, or Min value exceeds the mean value  the noise removal threshold of 4-parts
        // Max value that exceeds the noise removal threshold (or Min value), delete as abnormal data
        k = 4;																// Denominator after abnormal data removal (initial value)
        if (max > (ave + g_SP_Noise_Th))
        {
            sum -= max;
            k--;
        }
        if (min < (ave - g_SP_Noise_Th))
        {
            sum -= min;
            k--;
        }
        ave = sum / (int32_t)k;														//Averaged by the number of data after removal of abnormal data (K = 4, 3, 2)

        // SP sensing ADC data moving average 2,4,8,16,32 times (X, Y, Z) update
        g_SP_AVG[i] = (uint16_t)ave;

        U32_FIR_SUM2((uint32_t)ave, &g_SP_SUM2[i]);
        U32_FIR_SUM4((uint32_t)ave, &g_SP_SUM4[i]);
        U32_FIR_SUM8((uint32_t)ave, &g_SP_SUM8[i]);
        U32_FIR_SUM16((uint32_t)ave, &g_SP_SUM16[i]);
        
        U32_FIR_SUM32((uint32_t)ave, &g_SP_SUM32[i]);
        //SP sensing ADC data FIFO buffer set & 32 cumulative values AVG 32 (X, Y, Z) update
        U32_FIFO_AVG32((uint32_t)ave, &g_SP_FIFO[g_SP_FIFO32_Counter][i], &g_SP_AVG32[i]);
        //Update two cumulative values AVG 2 (X, Y, Z)
        g_SP_AVG2[i] = 0;																		// 2 cumulative values AVG 2 (X, Y, Z) clear
        for (j = 0; j < 2; j++)	g_SP_AVG2[i] += g_SP_FIFO[((g_SP_FIFO32_Counter + 31 + j) % 32)][i];	// Accumulate FIF
        g_SP_AVG4[i] = 0;																		// 4 cumulative values AVG 4 (X, Y, Z) clear
        for (j = 0; j < 4; j++)	g_SP_AVG4[i] += g_SP_FIFO[((g_SP_FIFO32_Counter + 29 + j) % 32)][i];	// Accumulate FI
    }
    if (g_SP_FIFO32_Counter < 31)		g_SP_FIFO32_Counter++;				// SP Sensing ADC data 32 FIFO buffer counter + 1
    else
    {
        g_SP_FIFO32_Counter = 0;											// SP Sensing ADC data 32 FIFO buffer counter reset
        SP_SET_F(cSP_FIFO32_complete_f);									// SP Sensing ADC data 32 FIFO buffer full flag set
    }
}


/********************************************************************************************
+-------------------------------------------------------------------------------------------+
|  SP data calculation processing management																	|
+-------------------------------------------------------------------------------------------+
*********************************************************************************************/
void SP_Data_Processing_Job(void)
{
	if(g_gp_f & cData_Ready_f)											// Is there sensor data?
	{
		if(g_SP_Initialize_Counter == 0)								// SP reference value initialization counter(forSP)
		{
			SP_ABS_Data_Processing();										// ABS data generation

			// only do additional computation if were running as mouse
			if ((g_Device_Ctrl_Flag & cI2C_SP_As_Mouse_Enable_f) != 0)
			{
				SP_Calc_Vector_data();											// SP vector data operation
				SP_Tap_Detection();												// Tap judgment(SW emulation)
				SP_Press_Detection();											// Press judgment (SW emulation)
				SP_ZSW_Make();													// Tap & Press integrated processing
				SP_Calc_Relative_data();										// Output data creation & accumulation buffer update
			}
		}
		else
		{
			if(g_SP_Initialize_Counter & cSP_Ref_Init_f)					// SP reference value initialization flag
			{
				g_SP_Initialize_Counter &= (uint8_t)~(cSP_Ref_Init_f);
				SP_SUM_INIT();												// Initial value input (speed up)
			}
			else
			{
				g_SP_Initialize_Counter--;									// SP reference value initialization counter - 1
				if(g_SP_Initialize_Counter == 0)	SP_REF_INIT();			// SP reference value setting
			}
		}
	}
}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  SP operation check & ABS data generation									|
+-------------------------------------------------------------------------------+
*********************************************************************************/
// AVG32 (Xch, Ych, Zch) or AVG4 (Xch, Ych)
// Operation presence check 1 (for high - speed stroke operation detection) : Check SP operation presence(AVG4 - PREREF) for each Scan
//   Operation check 2 (for normal operation detection): Checks for SP operation (AVG32-PREREF) for each Scan
// When there is an operation, the displacement reference value (PREREF) is updated by the amount exceeding the operation presence / absence judgment threshold.
// If no operation has been performed for a certain period of time (Max 5.1s = 10ms * 2 * 255),
// Update SP output judgment reference value and SP operation judgment reference value with AVG32.
// If the noise is abnormal (g_SP_Noise_Continue_Counter! = 0), the filtering of the ABS data is increased.
//
// Recovery processing when erroneous correction occurs during constant load operation
//   Recovery processing when erroneous correction occurs during constant load operation
//   When the Z output abnormality & no operation state has passed for a certain period of time, the SP output judgment reference value and SP operation judgment reference value are updated with AVG32.
//
// Background calibration processing
//   If there is no data output every 640ms and no difference in AVG32⇔REF,
//   Bring the SP output judgment reference value (REF value) closer to AVG32 by ± 1 count

void SP_ABS_Data_Processing(void)
{
	uint32_t i, j;
	uint16_t calib_interval;					// Calib execution interval
	
	if(g_SP_Stability_Counter < 0xFFFF)		g_SP_Stability_Counter++;			// SP operation non-continuous measurement time + 1
	if(g_SP_Noise_Continue_Counter != 0)	g_SP_Noise_Continue_Counter--;		// SP noise filter duration - 1
	
	//SP calibration completion check
	if(g_sp_f & cSP_calib_complete_f)	j=0;
	else								j=1;
	
    for (i = 0; i < 3; i++)
	{
		//Operation check 1（AVG4-PREREF (X, Y) determines whether or not a stroke is performed）
        //g> Operation check 1 (judge whether to stroke by AVG 4 - PREREF (X, Y))
		g_SP_ABS[i]	= (int16_t)((g_SP_AVG4[i] / 4) - g_SP_PREREF[i]);				// SP change amount AVG4 [] _ ​​14bit, PREREF [] _ ​​12bit
		
        // apply scaler
        //g_SP_ABS[i] = (uint16_t)((uint32_t)g_SP_ABS[i] * *(((uint8_t*)&pLocalSPConfig->SP_X_Abs_Scaler) + i) / 128);
        g_SP_ABS[i] = (int16_t)((int32_t)g_SP_ABS[i] * *(((uint8_t*)&pLocalSPConfig->SP_X_Abs_Scaler) + i) / 128);

		if( i < 2 )
		{
			if( Abs((int16_t)g_SP_ABS[i]) > g_SP_Naderu_Move_TH_XY)				// XchYch threshold set
			{
				SP_SET_F(cSP_ch_motion_active_f);								// SP_each channel operation flag set
				SP_SET_F(cSP_motion_active_f);									// SP operation flag set
			}
		}
		//Operation check 2 (Normal operation is judged by AVG32-PREREF (displacement X, Y, Z))
        //g> Operation Presence / Absence Check 2 (Judge whether or not normal operation is performed by AVG 32 - PREREF (displacement amount X, Y, Z))
		g_SP_ABS[i]	= (int16_t)((uint32_t)(g_SP_AVG32[i] / 32) - g_SP_PREREF[i]);	// SP change amount AVG32 [] _ ​​17bit, PREREF [] _ ​​12bit
		
        // apply scaler
		//g_SP_ABS[i] = (uint16_t)((uint32_t)g_SP_ABS[i] * *(((uint8_t*)&pLocalSPConfig->SP_X_Abs_Scaler) + i) / 128);
		g_SP_ABS[i] = (int16_t)((int32_t)g_SP_ABS[i] * *(((uint8_t*)&pLocalSPConfig->SP_X_Abs_Scaler) + i) / 128);

		//Until the first SP calibration is completed immediately after initialization, set to the operation presence / absence judgment threshold x2
		if( i < 2 )
		{
			if( Abs((int16_t)g_SP_ABS[i]) > (g_SP_Move_TH_XY << j))				// Operation presence / absence judgment XchYch threshold set
			{
				SP_SET_F(cSP_ch_motion_active_f);								// SP_each channel operation flag set
				SP_SET_F(cSP_motion_active_f);									// SP operation flag set
			}
		}
		else
		{
			if( Abs((int16_t)g_SP_ABS[i]) > (g_SP_Move_TH_Z << j))				// Operation presence judgment Zch threshold value set
			{
				SP_SET_F(cSP_ch_motion_active_f);								// SP_each channel operation flag set
				SP_SET_F(cSP_motion_active_f);									// SP operation flag set
			}
		}
		//SP_Each CH operation?
		if(g_sp_f & cSP_ch_motion_active_f)
		{
			//Update SP operation judgment reference value (XorYorZch)
			SP_CLR_F(cSP_ch_motion_active_f);																	// SP_Each CH operation flag reset
			if( i < 2 )
			{
				if(g_SP_ABS[i] > 0)	g_SP_PREREF[i] = (uint16_t)((uint32_t)(g_SP_AVG32[i] >> 5) - (uint16_t)(g_SP_Move_TH_XY));	// SP operation judgment reference value update
				else				g_SP_PREREF[i] = (uint16_t)((uint32_t)(g_SP_AVG32[i] >> 5) + (uint16_t)(g_SP_Move_TH_XY));	//
			}
			else
			{
				if(g_SP_ABS[i] > 0)	g_SP_PREREF[i] = (uint16_t)((uint32_t)(g_SP_AVG32[i] >> 5) - (uint16_t)(g_SP_Move_TH_Z));	// SP operation judgment reference value update
				else				g_SP_PREREF[i] = (uint16_t)((uint32_t)(g_SP_AVG32[i] >> 5) + (uint16_t)(g_SP_Move_TH_Z));	//
			}
		}
		//ABS data generation
		
		//No filtering of output data if feed data output for SP test mode is enabled (SUM2 → AVG)
		if(g_Device_Ctrl_Flag & cSP_Test_Mode_Enable_f)							// Enable feed data output for SP test mode?
			g_SP_ABS[i]	= (int16_t)(g_SP_AVG[i] - g_SP_REF[i]);					// ABS data generation AVG [] _ ​​12bit, REF [] _ ​​12bit
		else
		{
		//If the noise is abnormal, increase the filtering of output data (SUM2 → SUM8)
			if(g_SP_Noise_Continue_Counter != 0)
				g_SP_ABS[i]	= (int16_t)((g_SP_SUM8[i] / 8) - g_SP_REF[i]);		// ABS data generation SUM8 [] _ ​​15bit, REF [] _ ​​12bit
			else
			{
        //! looks to me like this is the "normal" calculation of X/Y/Z
				g_SP_ABS[i]	= (int16_t)((g_SP_SUM2[i] / 2) - g_SP_REF[i]);		// ABS data generation SUM2 [] _ ​​13bit, REF [] _ ​​12bit
			}
		}
		
        // apply scaler
        //g_SP_ABS[i] = (uint16_t)((uint32_t)g_SP_ABS[i] * *(((uint8_t*)&pLocalSPConfig->SP_X_Abs_Scaler) + i) / 128);
		g_SP_ABS[i] = (int16_t)((int32_t)g_SP_ABS[i] * *(((uint8_t*)&pLocalSPConfig->SP_X_Abs_Scaler) + i) / 128);
		
		// Jitter filter
		if(g_SP_Filter_Ctrl & cSP_Jitter_Filter_Enable)							// Jitter filter
			SP_Abs_Jitter_Filter(&g_SP_ABS_ORG[i], &g_SP_ABS[i]);				//
	}
	// Converting ABS_Z data to a positive number
	if(g_SP_ABS[cSP_Z] > 0)			g_SP_ABS[cSP_Z] = 0;						// If it is a positive number, set it to 0 because it is an abnormal value

	g_SP_ABS[cSP_Z] = (int16_t)Abs(g_SP_ABS[cSP_Z]);								//! get absolute value
	
	// Inversion processing of X-axis coordinate data
	if(g_SP_Config & cReverse_SP_Xpos)											// X axis direction inversion?
	{
	g_SP_ABS[cSP_X]	^=	(int16_t)0xFFFF;										// X axis direction inversion applied
	g_SP_ABS[cSP_X]	+=	1;														//
	}
	
	//Are there any SP operations?
	if(g_sp_f & cSP_motion_active_f)
	{
		SP_CLR_F(cSP_motion_active_f);											// Operation flag reset
		g_SP_Stability_Counter	=	0;											// SP operation discontinued counter reset
	}
	
	//SP_Zch abnormal output?
	if(((int16_t)((uint32_t)(g_SP_AVG32[cSP_Z] >> 5) - g_SP_REF[cSP_Z])) > g_SP_Zch_Output_Err_TH)	// Z output is positive (abnormal)?
	{
		if(g_SP_Zch_Err_Counter < 0xFF)			g_SP_Zch_Err_Counter++;					// SP_Zch abnormal output continuous detection count + 1
		if((g_SP_Zch_Err_Counter % cSP_Zch_output_Err_Time) == 0) 						// SP_Zch abnormal output error Number of consecutive detections to judge
		{
			//SP operation judgment criterion value (X, Y, Z) update
			for(i=0; i<3; i++) 		g_SP_PREREF[i]	=	(uint16_t)((uint32_t)(g_SP_AVG32[i] >> 5));	// SP_PREREF[] 12bit / SP_AVG32[] 17bit
		}
	}
	else	g_SP_Zch_Err_Counter	=	0;												// SP_Zch abnormal output continuous detection count counter reset
	
	//SP operation no measurement time elapsed?
	//Elapsed abnormal output stabilization wait time during SP error correction?
	if(g_Power_Mode == Power_mode_Active)	calib_interval = (uint16_t)(g_SP_Stability *2);			// Calib execution interval (when Active)
	else									calib_interval = (uint16_t)((g_SP_Stability *2)/4);		// Calib execution interval (Equivalent interval for Active at Idle: Active scan interval at Idle is fixed at 4)
	
	if((g_SP_Stability_Counter >= calib_interval ) ||							// SP operation no measurement time elapsed?
		((g_SP_Stability_Counter >= cSP_MissCalib_recovery_Time) &&				// Abnormal output stabilization time at SP error correction
			(g_SP_Zch_Err_Counter >= cSP_Zch_output_Err_Time)))					// Is the Z output plus value (abnormal) continuously detected over the set value?
	{
		g_SP_Stability_Counter	=	0;											// SP operation discontinued counter reset
		g_SP_Zch_Err_Counter	=	0;											// SP_Zch abnormal output continuous detection count counter reset
		SP_SET_F(cSP_calib_complete_f);											// SP calibration complete flag set
		//SP operation judgment criterion value (X, Y, Z) update
		//Update SP output judgment reference value (X, Y, Z)
		for(i=0; i<3; i++)
		{
			g_SP_PREREF[i]	=	(uint16_t)((uint32_t)(g_SP_AVG32[i] >> 5));					// SP_PREREF[] 12bit / SP_AVG32[] 17bit
			g_SP_REF[i]		=	(uint16_t)((uint32_t)(g_SP_AVG32[i] >> 5));					// SP_REF[] 12bit	 / SP_AVG32[] 17bit
		}
		//SP sensor input (AVG32) dynamic range check
		for(i=0; i<3; i++)
		{
			if(((g_SP_AVG32[i] >> 5) < cADC_Range_Low_Limit) || 		// AVG32 is within normal range?
			   ((g_SP_AVG32[i] >> 5) > cADC_Range_High_Limit))			// If even 1ch is NG, all calibration
			{
				// SUM32 initializes AFE due to overrange error
				SPGP_SET_F(cForce_INIT_AFE_f);								// * Implement GP AFE initialization processing
				break;													// Processing Exit
			}
		}
	}
	
	if(g_SP_Calib_Ctrl & cSP_BkGnd_Calib_Enable)						// Background calibration
	{
	    if(g_Power_Mode == Power_mode_Active)	calib_interval = (uint16_t)(g_SP_BkGnd_Calib_Time);		// Calib execution interval (when Active)
	    else 									calib_interval = (uint16_t)(g_SP_BkGnd_Calib_Time /4);	// Calib execution interval (Equivalent interval for Active at Idle: Active scan interval at Idle is fixed at 4)
	    //If there is no data output at every SP background calibration interval and there is a difference between AVG32 and REF, bring the REF value closer to AVG32 by ± 1 count
	    //If there is no data output at every SP background calibration execution interval & there is a difference between AVG32 and PREREF, the PREREF value approaches AVG32 by ± 1 count
		
        if(((g_SP_Stability_Counter % calib_interval) == (calib_interval - 1)) &&					// Every SP background calib interval
			((g_SP_Vector_SUM4 >> 2) <= g_SP_Output_TH_Normal))										// No data output (May be judged as no SP operation during constant load operation)
		{
			for(i=0; i<3; i++)
			{
				if((g_SP_AVG32[i] >> 5) > g_SP_REF[i])
				{
					g_SP_REF[i]		+= 1;
					g_SP_PREREF[i]	+= 1;
				}
				if((g_SP_AVG32[i] >> 5) < g_SP_REF[i])
				{
					g_SP_REF[i]		-= 1;
					g_SP_PREREF[i]	-= 1;
				}
			}
		}
	}
}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  SP vector data operation														|
+-------------------------------------------------------------------------------+
*********************************************************************************/
// Vector data generation
// Vector moving average SUM4 update
// Vector change update 
// Update XY output vector quantity

void SP_Calc_Vector_data(void)
{
	// Calculate vector data from ABS data
	g_SP_Vector_data		=	(uint16_t)(VectorXY((int32_t)g_SP_ABS[cSP_X],(int32_t)g_SP_ABS[cSP_Y]));
	// Vector moving average SUM4 update
	g_SP_Vector_SUM4		=	(g_SP_Vector_SUM4 * 3)/4 + g_SP_Vector_data;
	// Vector change update
	g_SP_Vector_Change		=	(int16_t)((g_SP_Vector_SUM4) /4 - g_SP_Vector_data);
	if(g_SP_Vector_Change < 0)	g_SP_Vector_Change	= 0;						//0 data set when the vector amount increases
	// Update XY output vector quantity
	
	if(g_SP_Vector_data >= g_SP_Brake_TH)										//Brake processing effective load or more?
	{
		g_SP_Output_Vector	=	(int16_t)(g_SP_Vector_data - g_SP_Vector_Change);
		if(g_SP_Output_Vector < 0)	g_SP_Output_Vector	= 0;					//Correct to 0 if negative
		if(g_SP_Vector_Change > 0)	SP_SET_F(cSP_Braking_continue_f);			//Brake processing continuation flag set
	}
	else
	{
		if(g_SP_Vector_Change <= g_SP_Vector_data)
			SP_CLR_F(cSP_Braking_continue_f);									//Clear brake processing continuation flag
		if(g_sp_f & cSP_Braking_continue_f)
		{
			g_SP_Output_Vector	=	(int16_t)(g_SP_Vector_data - g_SP_Vector_Change);
			if(g_SP_Output_Vector < 0)	g_SP_Output_Vector	= 0;				//Correct to 0 if negative
		}
		else
		{
			g_SP_Output_Vector	=	(int16_t)g_SP_Vector_data;					//Do nothing below the braking effective load
		}
	}
}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  SP output data creation & accumulation buffer update				   	 		                |
+-------------------------------------------------------------------------------+
*********************************************************************************/
// Generate relative value data from the vector amount for XY output and add to the accumulation counter
// When SP Feed data output is prohibited, set ABS data to 0 (Relative & ABS data is not generated)

void SP_Calc_Relative_data(void)
{
	uint8_t calc_xy_threshold; 			// XY calculation start threshold
	
	if(g_sp_f & cSP_over_load_f){
		calc_xy_threshold = g_SP_Output_TH_Overload;		// Change the calculation threshold value when the load is excessive
	}else{
		if(g_sp_f & cSP_calib_complete_f)					// SP calibration completion check
		calc_xy_threshold = g_SP_Output_TH_Normal;			// Normally use the calculation threshold set in RAM
		else
		calc_xy_threshold = (g_SP_Output_TH_Normal << 1);	// When calibration is not completed, the calculation threshold value set on the RAM x 2
	}
	if(g_Big_Noise_Timer | g_Middle_Noise_Timer)
		calc_xy_threshold = g_SP_Output_TH_Noisy;			// Change the operation threshold when detecting TP large noise or medium noise
	
	// When TP large noise or medium noise is detected, if the SP_XY data output threshold is less, ABS data = 0
	// ABS data = 0 when vector amount is less than SP_XY data output threshold & less than SP_Z data output threshold or cursor movement is prohibited or SP Feed data output is prohibited
	if(((g_SP_Output_Vector <= calc_xy_threshold) && ((g_Big_Noise_Timer | g_Middle_Noise_Timer) != 0)) ||	// When TP large noise or medium noise is detected and SP_XY data output threshold is less than
	   ((g_SP_Output_Vector <= calc_xy_threshold) && (g_SP_ABS[cSP_Z] < g_SP_Output_TH_Z)) ||	// Perform processing if valid vector value or Z data value is obtained and cursor movement is not prohibited
	   ((g_sp_f & cSP_disable_cursor_f) != 0) ||					// When cursor movement is prohibited
	   ((g_Device_Ctrl_Flag & cSP_Feed_Disable_f) != 0))			// When SP Feed data output is prohibited
	{																//
		g_SP_ABS[cSP_X]    	= 0;									// ABS data_x, y, z = 0
		g_SP_ABS[cSP_Y]    	= 0;									//
		g_SP_ABS[cSP_Z]    	= 0;									//
	}
	else
	// When there is an effective XY vector value even below the Z data effective threshold
	// Pointer movement cancellation processing by KBC communication detection interrupt is applied only to relative data
	{
		if(g_SP_Output_Vector > calc_xy_threshold)
		{
			//g_No_Finger_Counter = 0;												// Initialize time when finger is not recognized
			
			// Pointer movement canceled by KBC communication detection interrupt?
			if(g_Pointer_Cancel_Timer == 0)											// It is not the pointer output cancellation period
			{
                //DT NOTE: Rel_sum values clipped
                if (Xdir.Rel_sum > 254) Xdir.Rel_sum = 254;
                if (Xdir.Rel_sum < -254) Xdir.Rel_sum = -254;
                if (Ydir.Rel_sum > 254) Ydir.Rel_sum = 254;
                if (Ydir.Rel_sum < -254) Ydir.Rel_sum = -254;

				// Perform processing if the internal cumulative counter does not overflow (> ± 256).
                //!!!! seems odd to have two 16 bit vars to create one 8 bit output
				if((Abs(Xdir.Rel_sum) < 0xFF) && (Abs(Ydir.Rel_sum) < 0xFF))
				{
					// Acceleration
					SP_Acceleration_Filter();										// Apply acceleration curve
					
					// Internal accumulation counter update
					DisableInterrupts;												// Disable interrupt
					Xdir.Rel_sum += Xdir.Rel_data;									// X Cumulative counter update
					Ydir.Rel_sum += Ydir.Rel_data;									// Y cumulative counter update

					EnableInterrupts;												// Enable interrupt
					
					// Filter processing
					SP_Cursor_Brake_Filter();										// Cursor brake filter processing
					SP_Straight_Line_Assistance_Filter();							// Linear motion auxiliary filter processing
                        
					if (cSP_ToWheel & g_sp_f) {
						Xdir.SPtoWheel += Xdir.Rel_sum;
						Xdir.Rel_sum = 0;
						// a minimal amount of hysteresis due to < and >
						// may want more
						// ok if both while run (leaving output 0)
						while (Xdir.SPtoWheel < (SP_TO_WHEEL_COUNTS / 2)) {
							// seems possibly not worthwhile to check overflow but here it is
							if (g_scroll_count_H == INT8_MIN) {
								break;
							}
							g_scroll_count_H--;
							Xdir.SPtoWheel += SP_TO_WHEEL_COUNTS;
						}
						while (Xdir.SPtoWheel > ( - (SP_TO_WHEEL_COUNTS / 2))) {
							if (g_scroll_count_H == INT8_MAX) {
								break;
							}
							g_scroll_count_H++;
							Xdir.SPtoWheel -= SP_TO_WHEEL_COUNTS;
						}

						Ydir.SPtoWheel += Ydir.Rel_sum;
						Ydir.Rel_sum = 0;
						while (Ydir.SPtoWheel < (SP_TO_WHEEL_COUNTS / 2)) {
							// seems possibly not worthwhile to check overflow but here it is
							if (g_scroll_count_V == INT8_MIN) {
								break;
							}
							g_scroll_count_V--;
							Ydir.SPtoWheel += SP_TO_WHEEL_COUNTS;
						}
						while (Ydir.SPtoWheel > ( - (SP_TO_WHEEL_COUNTS / 2))) {
							if (g_scroll_count_V == INT8_MAX) {
								break;
							}
							g_scroll_count_V++;
							Ydir.SPtoWheel -= SP_TO_WHEEL_COUNTS;
						}
					} else {
						Xdir.SPtoWheel = 0;
						Ydir.SPtoWheel = 0;
					}
				}
			}
		}
	}
}

/********************************************************************************************
+-------------------------------------------------------------------------------------------+
|  Acceleration filter		                			                    		|
|   Apply acceleration according to the generated relative coordinates			    |
+-------------------------------------------------------------------------------------------+
*********************************************************************************************/
void SP_Acceleration_Filter(void)
{
	uint32_t Acl;
	int16_t sp_output_vec;
	
	// Select acceleration coefficient from vector quantity
	sp_output_vec		= g_SP_Output_Vector;								//
	Acl = SP_Acceleration((uint32_t)(sp_output_vec * g_SP_Accel_Ratio));		// Use g_SP_Output_Vector after brake processing
																			// Adjustment of magnification (%) for relative movement vector amount
	// Calculation of acceleration relative coordinates and remainder value
	// If the direction of the remainder value differs from the current data, clear the remainder value (do not add)
	if(((g_SP_ABS[cSP_X] >= 0) && (Xdir.SP_Acl_Remainder < 0)) || ((g_SP_ABS[cSP_X] < 0) && (Xdir.SP_Acl_Remainder >= 0)))
		Xdir.SP_Acl_Remainder	= 0;												// Clear surplus value
	if(((g_SP_ABS[cSP_Y] >= 0) && (Ydir.SP_Acl_Remainder < 0)) || ((g_SP_ABS[cSP_Y] < 0) && (Ydir.SP_Acl_Remainder >= 0)))
		Ydir.SP_Acl_Remainder	= 0;												// Clear surplus value
	
	Xdir.Rel_data 			= (int16_t)((((g_SP_ABS[cSP_X] * (int32_t)Acl)/ sp_output_vec) + (int32_t)Xdir.SP_Acl_Remainder) / 1000);
	Xdir.SP_Acl_Remainder	= (int32_t)((((g_SP_ABS[cSP_X] * (int32_t)Acl)/ sp_output_vec) + (int32_t)Xdir.SP_Acl_Remainder) % 1000);
	Ydir.Rel_data 			= (int16_t)((((g_SP_ABS[cSP_Y] * (int32_t)Acl)/ sp_output_vec) + (int32_t)Ydir.SP_Acl_Remainder) / 1000);
	Ydir.SP_Acl_Remainder	= (int32_t)((((g_SP_ABS[cSP_Y] * (int32_t)Acl)/ sp_output_vec) + (int32_t)Ydir.SP_Acl_Remainder) % 1000);
}

/********************************************************************************************
+-------------------------------------------------------------------------------------------+
|  Acceleration coefficient calculation
|  Returns acceleration coefficient according to vector quantity
+-------------------------------------------------------------------------------------------+
*********************************************************************************************/
uint32_t SP_Acceleration(uint32_t h)
{
	uint32_t i;
	uint32_t x1;
	uint32_t y1;
	uint32_t x2;
	uint32_t y2;

	if( g_SP_Cusor_Curve_Type == Standard1 )
	{
//		if( h > 18915 )  return 67336;										// Max value limiter setting (integration 360 times)
		if( h > 16799 )  return 69996;										// Max value limiter setting (integration 360 times)
	}
	else
	{
		if( h > 18100 )  return 44250;										// Max value limiter setting
	}

	// Perform a table search
    // Find h before and after index by comparing h to X value of table
    // Because the loop end judgment is omitted, it is larger than the maximum value of the table
    // Hangs when calling function with input value ♪
    // The judgment on the first line is necessary so that the denominator of the formula a below does not become zero.

	if( g_SP_Cusor_Curve_Type == Standard1 )
	{
		for(i=0; i<15; i++)
		{
			if( sp_curve[i].Vector_In == h)	return sp_curve[i].Accel_Out;	// If it becomes Just on the table, do not calculate, just return
			if( sp_curve[i].Vector_In > h)	break;							// 
		}
    
		x1=sp_curve[i-1].Vector_In;
		y1=sp_curve[i-1].Accel_Out;
		x2=sp_curve[i].Vector_In;
		y2=sp_curve[i].Accel_Out;
	}
	else
	{
		for(i=0; i<13; i++)
		{
			if( tp_curve[i].Vector_In == h)	return tp_curve[i].Accel_Out;	// If it becomes Just on the table, do not calculate, just return
			if( tp_curve[i].Vector_In > h)	break;							// 
		}
    
		x1=tp_curve[i-1].Vector_In;
		y1=tp_curve[i-1].Accel_Out;
		x2=tp_curve[i].Vector_In;
		y2=tp_curve[i].Accel_Out;
	}
    //Calculate the following equation
    // a=(y2-y1)*(h-x1)/(x2-x1);
	
    // (X2-x1) / 2 is added before the division in the actual routine.
    // In order to convert it to an integer.
    // The maximum value during the operation of a is (y2-y1) * (h-x1) + (x2-x1) / 2, and when h = x2-1
    // And the maximum value is close to ΔX * ΔY of the adjacent element in the table.
    // ΔX * ΔY of elements between adjacent tables is about 300M (7000 * 42000) at maximum in the current table.
	// Therefore, uint32_t (32bit) is required in the current table.
    // uint32_t is 32bit (0 <= X <= 4300M).

	if( y1 == y2 )	return y1;											// If Accel_Out before and after is the same value (constant value area), return constant value
	return(((y2-y1)*(h-x1)+(x2-x1)/2)/(x2-x1)+y1);
}

/********************************************************************************************
+-------------------------------------------------------------------------------------------+
|  Cursor brake filter processing																|
|    Check the deceleration of the vector fluctuation and set the cursor movement to 0									|
+-------------------------------------------------------------------------------------------+
*********************************************************************************************/
void SP_Cursor_Brake_Filter(void)
{
	// g_Vector_Change >= g_Brake_Threshold then Cursor Brake
	if(g_SP_Vector_Change >= g_SP_Cursor_STOP_TH)
	{
		DisableInterrupts;							// Disable interrupt
		
		// Clear all internal counters
		Xdir.Rel_sum			=	0;				// X relative coordinate Internal accumulation counter
		Xdir.Rel_data			=	0;				// X relative coordinates (filter applied)
		Xdir.SP_Acl_Remainder	=	0;				// X acceleration remainder
		Ydir.Rel_sum			=	0;				// Y relative coordinate Internal accumulation counter
		Ydir.Rel_data			=	0;				// Y relative coordinates (filter applied)
		Ydir.SP_Acl_Remainder	=	0;				// Y acceleration remainder value
		
		EnableInterrupts;							// Enable interrupt
	}
}

/********************************************************************************************
+-------------------------------------------------------------------------------------------+
|  Linear motion auxiliary filter processing
|    Improves the straightness of cursor movement in the horizontal (vertical) direction
|    If a relative output within ± 9.5 degrees in the horizontal (vertical) direction occurs, correct it so that the output is 0 degrees
|    Cumulative counter range = -256 to +255
+-------------------------------------------------------------------------------------------+
*********************************************************************************************/
void SP_Straight_Line_Assistance_Filter(void)
{
	DisableInterrupts;							// Disable interrupt
	
	//Calculate ratio of absolute value of internal cumulative counter
	//| X | / | Y |> 6 (within ± 9.5 degrees) then Y = 0
	if((Abs(Ydir.Rel_sum) != 0) && ((Abs(Xdir.Rel_sum)/ Abs(Ydir.Rel_sum)) > 6))
		Ydir.Rel_sum		=	0;				// Y relative coordinate Internal accumulation counter clear
	//| Y | / | X |> 6 (within ± 9.5 degrees) then X = 0
	if((Abs(Xdir.Rel_sum) != 0) && ((Abs(Ydir.Rel_sum)/ Abs(Xdir.Rel_sum)) > 6))
		Xdir.Rel_sum		=	0;				// X relative coordinate Internal accumulation counter clear
	
	EnableInterrupts;							// Enable interrupt
}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  SP tap judgment (SW emulation)				   	 		                |
+-------------------------------------------------------------------------------+
*********************************************************************************/
void SP_Tap_Detection(void)
{
	int32_t hendo_ryo;		// Variation calculation work
	uint32_t hendo_ryo_x;
	uint32_t hendo_ryo_y;
	uint32_t hendo_ryo_z;
	uint8_t hendo_over_f;		// Threshold over flag
	uint8_t sp_waittm;
	uint8_t sp_tapwaittm;
	uint8_t sp_dragoff;
	uint8_t interface_f;		// PS2=1, I2C=0
	uint16_t now_hendo_ryo;	// Current variation ABS_X ^ 2 + ABS_Y ^ 2 + (ABS_Z * 4) ^ 2
	uint8_t *tap_param;
	
	if(g_SP_Tap_Ctrl & cSP_tap_enable_f){
		// TAP judgment standard value set
		if(g_Device_Ctrl_Flag & cReport_Interface_f){	// I2C interface report allowed?
			// I2C Interface
			interface_f		= 0;
			sp_waittm		= cSP_WAITTM_I2C;
			sp_tapwaittm	= cSP_TAPWAITTM_I2C;
			sp_dragoff		= cSP_DRAGOFF_I2C;
		}else{
			// PS2 Interface
			interface_f		= 1;
			sp_waittm		= cSP_WAITTM_PS2;
			sp_tapwaittm	= cSP_TAPWAITTM_PS2;
			sp_dragoff		= cSP_DRAGOFF_PS2;
		}
		tap_param		= &g_SP_tap_p_Low;									// Tap judgment reference value start address set
		tap_param 		+= ((g_SP_Tap_Ctrl & cSP_tap_setting) >> 2 ) *5;	// Address offset for each tap sensitivity setting (+0, +5, +10)
				//#define g_SP_tap_p_Low			(*((vuint8*)0x8000A8)) 	// 109 SP Tap valid judgment Peak data reference value		+0
				//#define g_SP_tapdlt_p_Low			(*((vuint8*)0x8000A9)) 	// 110 SP Tap valid judgment change peak data reference value	+1
				//#define g_SP_tapoktm_Low			(*((vuint8*)0x8000AA)) 	// 111 SP Tap effective time counter setting value			+2
				//#define g_SP_w_acttm_Low			(*((vuint8*)0x8000AB)) 	// 112 SP Double action wait time setting		+3
				//#define g_SP_taptm_p_Low			(*((vuint8*)0x8000AC)) 	// 113 SP Tap effective peak time set value			+4
		
		// X direction, fluctuation calculation
		hendo_ryo = Abs((int16_t)((g_SP_AVG4[cSP_X] >> 2)-g_SP_REF[cSP_X]));	// |AVG4_X-REFRGX|
		//hendo_ryo = (int32_t)((hendo_ryo * (*SP_GAIN_X_INI)) / 128);			// Sensitivity adjustment × Trim_GAIN_X
		hendo_ryo *= hendo_ryo;												// X axis variation = | AVG4_X-REFRGX | ^ 2
		hendo_ryo_x = (uint32_t)hendo_ryo;									//
		
		// Y direction, variation calculation
		hendo_ryo = Abs((int16_t)((g_SP_AVG4[cSP_Y] >> 2)-g_SP_REF[cSP_Y]));	// |AVG4_Y-REFRGY|
		//hendo_ryo = (int32_t)((hendo_ryo * (*SP_GAIN_Y_INI)) / 128);			// Sensitivity adjustment × Trim_GAIN_Y
		hendo_ryo *= hendo_ryo;												// X axis variation = | AVG4_Y-REFRGY | ^ 2
		hendo_ryo_y = (uint32_t)hendo_ryo;									//
		
		// Z direction, variation calculation
		hendo_ryo = (Abs((int16_t)((g_SP_AVG4[cSP_Z] >> 2) - g_SP_REF[cSP_Z]))) *4 ;	// |AVG4_Z-REFRGZ| *4
		//hendo_ryo = (int32_t)((hendo_ryo * (*SP_GAIN_Z_INI)) / 128);					// Sensitivity adjustment × Trim_GAIN_X
		hendo_ryo *= hendo_ryo;														// Z-axis variation = (| AVG4_Z-REFRGZ | * 4) ^ 2
		hendo_ryo_z = (uint32_t)hendo_ryo;											//
		
		//Current fluctuation calculation
		hendo_ryo = (int32_t)(hendo_ryo_x + hendo_ryo_y + hendo_ryo_z);		// now_hendo_ryo = |AAVG4_X-REFRGX|^2 + |AVG4_Y-REFRGY|^2 + (|AVG4_Z-REFRGZ|*4)^2
		if(hendo_ryo > 256*256)	hendo_ryo = 65535;							//
		now_hendo_ryo = (uint16_t)hendo_ryo;									//
		
		//Set the fluctuation amount flag
		if(g_SP_Output_Vector > g_SP_Output_TH_Normal){	// When a valid vector value is obtained
			hendo_over_f = cSET;						//
		}else{											//
			hendo_over_f = cCLR;						// No XY valid data
		}
		
		switch(g_SP_tap_job_no) {						// Tap job selection
		
			case (0):
				if(hendo_over_f == cSET){				// Perform processing when the amount of change is greater than or equal to the threshold
					g_SP_taptm++;						// Tap effective time + 1
					g_SP_tapdt 		= now_hendo_ryo;	// Tap enabled state peak data initial value
					g_SP_tap_job_no++;					// Job number + 1
				}										//
				break;									//
			
			case (1):
			case (2):
				
				if(now_hendo_ryo > g_SP_tapdt){			// Save for peak data
					g_SP_tapdt		= now_hendo_ryo;	// Update peak value
					g_SP_t_peak_tm	= g_SP_taptm;		// Update time to peak
				}
				
				if(g_SP_taptm != 255){					//
					g_SP_taptm++;
				}
				
				if(g_SP_taptm >= (((*(tap_param + cSP_tapoktm))*4)/(4 + interface_f))){		// Has the tap expiration time passed? (g_tapoktm setting value) Initial value 210mS
					
					// Judgment that the tap is not a tap because the effective time is over (cursor movement)
					if(g_SP_tapwait != 255){			// 
						g_SP_tapwait++;					// Operation end stabilization wait time + 1
					}									//
					if(hendo_over_f == cSET){			// When the amount of change is above the threshold
						g_SP_tapwait = 0;				// Operation end stabilization wait time clear
					}else{
						if(g_SP_tapwait > sp_waittm){	// If the change amount is less than the threshold value and the stable time has elapsed, reset the tap processing
							SP_Tap_All_Init();			//
						}
					}
				}else{
					// Tap judgment
					if(g_SP_tap_job_no == 1){			// JOB = 1?
						if(hendo_over_f == cCLR){		// When the amount of change is less than the threshold
							g_SP_tapwait++;				// Operation end stabilization wait time + 1
							g_SP_tap_job_no++;			// Job number + 1 (Go to JOB2)
						}								// 
					}else{								// *JOB(2-1)
						if(g_SP_tapwait != 255){		// 
							g_SP_tapwait++;				// Operation end stabilization wait time + 1
						}								//
						if(hendo_over_f == cSET){		// When the amount of change is above the threshold		
							g_SP_tapwait = 0;			// Clear the operation end stabilization wait time and end
						}else{
							if(g_SP_tapwait >= sp_tapwaittm){													// If the amount of change is less than the threshold value and the stable time has elapsed, a tap validity determination
								if(g_SP_tapdt >= (*(tap_param + cSP_tap_p) * 500)){ 							// Peak load (TAPDT) is more than TAP_P
									if(g_SP_t_peak_tm < (((*(tap_param + cSP_taptm_p))*4)/(4 + interface_f))){	// If the time to peak value does not exceed TAPTM_P, tap is confirmed.
										SP_SET_F(cSP_tap_on_f);													// Tap SW ON!
										g_SP_tap_job_no++;														// Job number + 1
										SP_Tap_Parameter_Init();												//
										SP_SET_F(cSP_disable_cursor_f);											// Cursor movement prohibited
										if(g_SP_Tap_Ctrl & cSP_single_tap_f){									// Single tap mode?
											g_SP_tap_job_no = 8;												// Job number = 8
										}
									}else{
										SP_Tap_All_Init();								//
									}
								}else{
									SP_Tap_All_Init();									//
								}
							}
						}
					}
				}
				break;
			
			case (3):
			
				if(g_SP_tapwait != 255){				// 
					g_SP_tapwait++;						// Operation end stabilization wait time + 1
				}										//
				if(g_SP_tapwait > (((*(tap_param + cSP_w_acttm))*4)/(4 + interface_f))){		// W action wait time (TAPWAIT) ≤ W_ACTTM?
					//No double action
					SP_CLR_F(cSP_tap_on_f);				// Tap SW OFF
					SP_Tap_All_Init();					// Reset all parameters
				}else{
					//Maybe a double action
					if(hendo_over_f == cSET){			// When the amount of change is above the threshold
						g_SP_tapwait = 0;				// Clear the operation end stabilization wait time and end
						g_SP_taptm++;					// Tap valid state time +1
						g_SP_tapdt = now_hendo_ryo;		// Update tap data in tap valid state
						g_SP_tap_job_no++;				// Job number + 1
					}
				}
				break;
			
			case (4):
			case (5):
				
				if(now_hendo_ryo > g_SP_tapdt){			// Save for peak data
					g_SP_tapdt		= now_hendo_ryo;	// Update peak value
					g_SP_t_peak_tm	= g_SP_taptm;		// Update time to peak
				}										//
				
				if(g_SP_taptm != 255){					//
					g_SP_taptm++;
				}
				
				if(g_SP_taptm >= (((*(tap_param + cSP_tapoktm))*4)/(4 + interface_f))){		// Has the tap expiration time passed? (g_tapoktm setting value) Initial value 210mS
					
					// Judgment of drag operation when tap effective time is exceeded
					SP_CLR_F(cSP_disable_cursor_f);		// Release cursor movement prohibition
					if(g_SP_tapwait != 255){			//
						g_SP_tapwait++;					// Operation end stabilization wait time + 1
					}									//
					if(hendo_over_f == cSET){			// When the amount of change is above the threshold
						g_SP_tapwait = 0;				// Operation end stabilization wait time clear
					}else{
						//End of drag operation
						if(g_SP_tapwait > sp_dragoff){	// If the change amount is less than the threshold value and the stable time has elapsed, reset the tap processing
							SP_CLR_F(cSP_tap_on_f);		// Tap SW OFF
							SP_Tap_All_Init();			// Reset all parameters
						}
					}
				}else{
					// Double tap judgment
					if(g_SP_tap_job_no == 4){			// JOB = 4?
						if(hendo_over_f == cCLR){		// When the amount of change is less than the threshold
							g_SP_tap_job_no++;			// Job number + 1 (Go to JOB5)
						}								// 
					}else{								// *JOB(5-1)
						if(g_SP_tapwait != 255){		// 
							g_SP_tapwait++;				// Operation end stabilization wait time + 1
						}								//
						if(hendo_over_f == cSET){		// When the amount of change is above the threshold
							g_SP_tapwait = 0;			// Clear the operation end stabilization wait time and end
						}else{
							if(g_SP_tapwait >= sp_tapwaittm){													// If the change amount is less than the threshold value and the tap completion stabilization time has elapsed, a tap validity judgment is performed.
								SP_CLR_F(cSP_tap_on_f);															// Tap SW OFF
								if(g_SP_tapdt >= (*(tap_param + cSP_tap_p) * 500)){ 							// Peak load (TAPDT) is more than TAP_P
									if(g_SP_t_peak_tm < (((*(tap_param + cSP_taptm_p))*4)/(4 + interface_f))){	// If the time to peak value does not exceed TAPTM_P, tap is confirmed.
										g_SP_tap_job_no++;														// Job number + 1
									}else{
										SP_Tap_All_Init();								//
									}
								}else{
									SP_Tap_All_Init();									//
								}
							}
						}
					}
				}
				break;
			case (6):
				g_SP_tap_job_no++;			// Job number + 1
				break;
			case (7):
				SP_SET_F(cSP_tap_on_f);		// Tap SW ON!
				g_SP_tap_job_no++;			// Job number + 1
				break;
			
			case (8):
				g_SP_tap_job_no++;			// Job number + 1
				break;
			
			case (9):
				SP_CLR_F(cSP_tap_on_f);		// Tap SW OFF
				SP_Tap_All_Init();			// Reset all parameters
				break;
			
			default:
				SP_Tap_All_Init();			// Reset all parameters
				break;
		}
	}
}

/********************************************************************************
+-------------------------------------------------------------------------------+
| Parameter initialization for SP tap identification       		                                |
+-------------------------------------------------------------------------------+
*********************************************************************************/
void SP_Tap_All_Init(void)
{
	g_SP_tap_job_no          = 0;	// TAPJOBNO ←0
	SP_CLR_F(cSP_disable_cursor_f);	// Movement data output possible (output stop state released)v
	SP_Tap_Parameter_Init();		// Other parameter initialization
}

void SP_Tap_Parameter_Init(void)
{
	g_SP_taptm			= 0;		// Tap active state time reset
	g_SP_tapdt			= 0;		// Tap data in peak valid state
	g_SP_t_peak_tm		= 0;		// Time to tap value
	g_SP_tapwait		= 0;		// Completion stabilization wait time
}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  SP Press judgment (SW emulation)					   	 		                |
+-------------------------------------------------------------------------------+
*********************************************************************************/
void SP_Press_Detection(void)
{
	uint32_t Vector_data;						// Work for vector quantity calculation
	
	// ADC reference value adjustment (by HW_Gain setting)
// This process is unnecessary because the ADC reference value has been adjusted to Ruby equivalent in SW_Gain setting
//	Vector_data = (uint32_t)(g_SP_Vector_data * SP_ADC_ratio()) /100;	// Adjust sensitivity to ±? (@ 500g)-> ± 164 (@ 500g)
	Vector_data = (uint32_t)(g_SP_Vector_data);						// HW_GAIN = 3 fixed
	
	// Excess load detection processing
	if(Vector_data > g_SP_OverLoad_Vector){			// Excessive load operation?
		// During overload detection
		if(g_SP_over_load_Counter != 255){			//
			g_SP_over_load_Counter++;				// Excessive load operation time + 1
			if(g_SP_over_load_Counter > 63){		// 12mSec x 63 = 750mSec or more overload?
				SP_SET_F(cSP_over_load_f);			// Excessive load operation flag ON
				SP_CLR_F(cSP_press_on_f);			// Press Cancel
				g_sp_f |= cSP_Touch_f;				// Touch flag ON
			}else{									// Press check continues if overload is detected but 750mSec or less
				SP_Press_Check_Sub();				// Press check
			}
		}
	}else{
		// No overload detection
		if(g_SP_over_load_Counter != 0){			//
			g_SP_over_load_Counter--;				// Excessive load operation time - 1
		}else{										//
			SP_CLR_F(cSP_over_load_f);				// Excessive load operation flag OFF
		}											//
		SP_Press_Check_Sub();						// Press check
	}
	
	if((g_SP_Press_Ctrl & cSP_press_enable_f) == cCLR){		// Press ban
		SP_CLR_F(cSP_press_on_f);							// Press ON flag clear
		g_sp_f &= (uint32_t)~(cSP_old_press_status_f);				//
	}
}

void SP_Press_Check_Sub(void)
{
	uint32_t Vector_data;						// Work for vector quantity calculation
	
	// ADC reference value adjustment (by HW_Gain setting)
// This process is unnecessary because the ADC reference value has been adjusted to Ruby equivalent in SW_Gain setting
//	Vector_data = (uint32_t)(g_SP_Vector_data * SP_ADC_ratio()) /100;	// Adjust sensitivity to ±? (@ 500g)-> ± 164 (@ 500g)
	Vector_data = (uint32_t)(g_SP_Vector_data);						// HW_GAIN = 3 fixed
	
	if((g_sp_f & cSP_Touch_f) == cCLR){					// Are you touching the sensor?
		if(Abs(g_SP_ABS[cSP_Z]) >= g_SP_z_on){			// FSZ > Z_ON?
			if(Abs(g_SP_ABS[cSP_Z]) >= (Abs(g_SP_ABS[cSP_X]) + Abs(g_SP_ABS[cSP_Y]))){		// |FSX|＋|FSY| ≧ |FSZ| ?
				SP_SET_F(cSP_press_on_f);				// Press ON
			}											//
			g_sp_f |= cSP_Touch_f;						// Touch flag ON
		}
	}else{												// Confirm no operation
		if(Abs(g_SP_ABS[cSP_Z]) <= (g_SP_z_on / 2)){	// Load drop in Z direction? (FSZ ≤ Z_ON / 2?)
			if(Vector_data < g_SP_Output_TH_Normal){	// XY direction operation?
				g_SP_press_wait_Counter++;				// No-operation time counter + 1
				if(g_SP_press_wait_Counter >= g_SP_press_wait){			// No operation beyond the set value?
					SP_CLR_F(cSP_press_on_f);			// Press OFF
					g_sp_f &= (uint32_t)~(cSP_Touch_f);			// Touch flag OFF
//					g_SP_REF[cSP_Z] = (g_SP_SUM4[cSP_Z] >> 2);	// Removal of residual stress in Z direction // Replace with background Calib
				}										//
			}else{										//
			g_SP_press_wait_Counter = 0;				// With operation, no operation Clear counter
			}											//
		}else{											//
			g_SP_press_wait_Counter = 0;				// With operation, no operation Clear counter
		}
	}
}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  SP Tap & press output integrated processing												|
+-------------------------------------------------------------------------------+
*********************************************************************************/
void SP_ZSW_Make(void)
{
	if((g_SP_Tap_Ctrl & cSP_tap_enable_f)||(g_SP_Press_Ctrl & cSP_press_enable_f)){		// Perform processing when one of TAP & PRESS permits detection
		// Tap status check
		if(g_sp_f & cSP_old_tap_status_f){				// Last time Tap ON?
			if((g_sp_f & cSP_tap_on_f) == cCLR){		// right now Tap OFF?  Tap OFF Edge Found
				if((g_sp_f & cSP_press_on_f) == cCLR){	// right now Press OFF?
					SP_CLR_F(cSP_zsw_on_f);				// ZSW = OFF
					g_SP_Tap_Out 	= cCLR;				//debug
					g_sp_f |= cSP_zsw_wait_f;			// Routine Wait ON
														// Press Cancel check and finish
				}else{									//
					SP_ZSW_Make_Press_Check();			// Press status check
				}										//
			}else{										//
				SP_ZSW_Make_Press_Check();				// No change in Tap, confirm press status
			}											//
		}else{											// The previous Tap was OFF
			if(g_sp_f & cSP_tap_on_f){					// Now Tap ON?
				SP_SET_F(cSP_zsw_on_f);					// Changed by ON this time with the previous TapOFF, ZSW = ON
				g_SP_Tap_Out 	= cSWL_OUT;				//debug
			}											//
			SP_ZSW_Make_Press_Check();					// No change in Tap, confirm press status
		}
		if(g_sp_f & cSP_tap_on_f)	g_sp_f |= (cSP_old_tap_status_f);	// Old tap Flag update
		else						g_sp_f &= (uint32_t)~(cSP_old_tap_status_f);	//
	}
}

	// Press status check
void SP_ZSW_Make_Press_Check(void)
{
	if((g_sp_f & cSP_zsw_wait_f) == cCLR){				// Wait Flag ON?
		if((g_sp_f & cSP_press_on_f) == cCLR){			// Press OFF Now
			if(g_sp_f & cSP_old_press_status_f){		// Press OFF edge found
				g_SP_zsw_wait_cnt = 9;					// 9 x 15mSec = 135mSec
				if(g_SP_tap_job_no > 2){									// Tap Job > 2 then
				     g_sp_f &= (uint32_t)~(cSP_zsw_deley_on_f | cSP_zsw_deley_off_f);	// Delay ON  flag Clear
																			// Delay OFF flag Clear
				}															//
			}else{													// Press OFF, No Change   ZSmake5
				if(g_SP_zsw_wait_cnt ==0){							// Deley Counter = 0, Now?
					if(g_sp_f & cSP_zsw_deley_on_f){				// Delay ON Output?
						g_sp_f &= (uint32_t)~(cSP_zsw_deley_on_f);			//
						g_sp_f |= (cSP_zsw_wait_f);					//
						SP_SET_F(cSP_zsw_on_f);						// ZSW = ON
						g_SP_Tap_Out 	= cSWL_OUT;					//debug
					}else{											//
						if(g_sp_f & cSP_zsw_deley_off_f){			// Delay OFF Output?
							g_sp_f &= (uint32_t)~(cSP_zsw_deley_off_f);		//
							SP_CLR_F(cSP_zsw_on_f);					// ZSW = OFF
							g_SP_Tap_Out 	= cCLR;					//debug
						}											//
					}												//
				}else{												//
					g_SP_zsw_wait_cnt--;							// Deley Counter != 0, Now
					if(g_SP_zsw_wait_cnt != 0){						// Deley Counter -1 ==> 0?
						if(g_SP_tap_job_no > 2){										// Tap Job > 2 then
						     	g_sp_f &= (uint32_t)~(cSP_zsw_deley_on_f | cSP_zsw_deley_off_f);	//
						}																//
					}else{											// Deley Counter = 0
						if((g_sp_f & cSP_tap_on_f) == cCLR){		// Tap OFF then
							g_sp_f |= (cSP_zsw_wait_f);				//
							SP_CLR_F(cSP_zsw_on_f);					// ZSW = OFF
							g_SP_Tap_Out 	= cCLR;					//debug
						}											//
					}												//
				}													//
			}														//
			if(g_sp_f & cSP_press_on_f)	g_sp_f |= (cSP_old_press_status_f);		// Old Flag Update
			else						g_sp_f &= (uint32_t)~(cSP_old_press_status_f);	//
		}else{																	// Press ON Now
			if((g_sp_f & cSP_old_press_status_f) == cCLR){						// Press ON edge found
				if(g_sp_f & cSP_tap_on_f){										// Tap ON?
					if(g_SP_tap_job_no < 8){									// Tap Job > 2 then   <==============New!!
						g_sp_f |= (cSP_zsw_deley_on_f | cSP_zsw_deley_off_f);	//
						SP_SET_F(cSP_zsw_on_f);									// ZSW = ON
						g_SP_Tap_Out 	= cSWL_OUT;								//debug
						if(g_sp_f & cSP_press_on_f)	g_sp_f |= (cSP_old_press_status_f);		// Old Flag Update
						else						g_sp_f &= (uint32_t)~(cSP_old_press_status_f);	//
					}
				}else{
					if(g_SP_zsw_wait_cnt ==0){					// Press OFF Wait Action
						SP_SET_F(cSP_zsw_on_f);					// ZSW = ON
						g_SP_Tap_Out 	= cSWL_OUT;				//debug
						if(g_sp_f & cSP_press_on_f)	g_sp_f |= (cSP_old_press_status_f);		// Old Flag Update
						else						g_sp_f &= (uint32_t)~(cSP_old_press_status_f);	//
					}else{										//
						g_SP_zsw_wait_cnt = 0;					// Deley Counter = 0
						g_sp_f |= (cSP_zsw_wait_f);				//
						SP_CLR_F(cSP_zsw_on_f);					// ZSW = OFF
						g_SP_Tap_Out 	= cCLR;					//debug
																// No change Old Press Status
					}
				}
			}else{												//
				if(g_SP_tap_job_no > 2){										// Tap Job > 2 then
				     	g_sp_f &= (uint32_t)~(cSP_zsw_deley_on_f | cSP_zsw_deley_off_f);	// Delay ON  flag Clear
																				// Delay OFF flag Clear
				}																//
				if(g_sp_f & cSP_press_on_f)	g_sp_f |= (cSP_old_press_status_f);	// Old Flag Update
				else						g_sp_f &= (uint32_t)~(cSP_old_press_status_f);//
			}
		}
	}else{
		g_sp_f &= (uint32_t)~(cSP_zsw_wait_f);			        // No weight next time
	}
}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  SP parameter initialization														|
|  (Note) It is better to limit the initialization range for PS2 command reset and I2C command reset.	|
+-------------------------------------------------------------------------------+
*********************************************************************************/
void SP_INIT_PARAMETER(void)
{
// HOT / COLD common initialization processing
	
	// SP excessive load setting
	SP_SET_F(cSP_over_load_f);										// SP excessive load operation flag ON <=== Initially increase output threshold value (clear at correction)
	g_SP_over_load_Counter	= 100;									// SP overload counter 10mSec x 100 = 1000ms
	
// Processing only at COLD START

}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  SP operation flag clear & set										      	|
+-------------------------------------------------------------------------------+
*********************************************************************************/
void SP_CLR_F(uint32_t CLR_bit)
{
	DisableInterrupts;												// Disable interrupt
	g_sp_f &= ~(CLR_bit);											// Bit clear
	EnableInterrupts;												// Enable interrupt
}
void SP_SET_F(uint32_t SET_bit)
{
	DisableInterrupts;												// Disable interrupt
	g_sp_f |= SET_bit;												// Bit set
	EnableInterrupts;												// Enable interrupt
}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  SP_SUM value initialization																|
|  // (Note) Initial value input for speeding up										|
+-------------------------------------------------------------------------------+
*********************************************************************************/
void SP_SUM_INIT(void)
{
	uint32_t i;
	uint32_t sp_avg;
	
	for(i=0; i<3; i++)
	{
		sp_avg			=	(uint32_t)g_SP_AVG[i];			// SP_AVG[]		12bit
		g_SP_SUM2[i]	=	(uint32_t)(sp_avg << 1);			// SP_SUM2[]	13bit
		g_SP_SUM4[i]	=	(uint32_t)(sp_avg << 2);			// SP_SUM4[]	14bit
		g_SP_SUM8[i]	=	(uint32_t)(sp_avg << 3);			// SP_SUM8[]	15bit
		g_SP_SUM16[i]	=	(uint32_t)(sp_avg << 4);			// SP_SUM16[]	16bit
		g_SP_SUM32[i]	=	(sp_avg << 5);					// SP_SUM32[]	17bit
	}
}

/********************************************************************************
+-------------------------------------------------------------------------------+
|  SP reference value initialization															|
+-------------------------------------------------------------------------------+
*********************************************************************************/
void SP_REF_INIT(void)
{
	uint32_t i, j;
	uint32_t sp_sum, sp_avg;
	
	for(i=0; i<3; i++)
	{
		sp_sum			=	(uint32_t)g_SP_SUM8[i];	// SP_SUM8[]	15bit
		g_SP_SUM16[i]	=	(uint32_t)(sp_sum << 1);	// SP_SUM16[]	16bit
		g_SP_SUM32[i]	=	(sp_sum << 2);			// SP_SUM32[]	17bit
		g_SP_PREREF[i]	=	(uint16_t)(sp_sum >> 3);	// SP_PREREF[]	12bit
		g_SP_REF[i]		=	(uint16_t)(sp_sum >> 3);	// SP_REF[]		12bit
		
		//SP_AVG32[] Initialisation							// Cumulative value (X, Y, Z) for 32 SP sensing ADC data    17bit
		//SP_FIFO[32][]; Initialisation						// FIFO buffer for 32 (X, Y, Z) SP sensing ADC data         12bit
		//Initialize SP_AVG32 [] and SP_FIFO [32] [] based on AVG32 data at the time of calling this routine.
		//Does nothing if the 32 FIFO buffers are full
		if((g_sp_f & cSP_FIFO32_complete_f) == cCLR)				//
		{
			sp_avg		=	(g_SP_AVG32[i] / g_SP_FIFO32_Counter);	//
			//SP sensing ADC data FIFO buffer set & 32 accumulated values ​​(X, Y, Z) update
			for(j=g_SP_FIFO32_Counter; j<32; j++)
			{
				U32_FIFO_AVG32(sp_avg, &g_SP_FIFO[j][i], &g_SP_AVG32[i]);
			}
		}
	}
}

/********************************************************************************************
+-------------------------------------------------------------------------------------------+
|  Jitter filter	                                                                  		|
|  Jitter Window Return coordinate value with varying width                                      		|
+-------------------------------------------------------------------------------------------+
*********************************************************************************************/
void SP_Abs_Jitter_Filter(int16_t *org, int16_t *sp_abs)
{
	int32_t Abs_diff;
	int32_t tmp;
	uint32_t jitter_window;
	
	jitter_window = g_SP_Jitter_Window;
	
	Abs_diff = (int32_t)(*sp_abs) - (int32_t)(*org);						// Calculate difference from standard
		if(Abs((int16_t)Abs_diff) >= jitter_window)						// Has movement beyond the Window occurred?
		{
			// If the value exceeds the window range, the value added based on the value beyond the window is used as the output value
			tmp = (int32_t)(*org) + Abs_diff;								// Addition based on the amount exceeding Window
			if(Abs_diff < 0)											// Move back by Window
				tmp += g_SP_Jitter_Window;								//
			else														//
				tmp -= g_SP_Jitter_Window;								//
			*sp_abs	= (int16_t)tmp;										// Update filtering data
			*org 	= (int16_t)tmp;										// Update reference value
		}
		else
		{
			// If the value does not exceed the window range, output the reference value
			*sp_abs	= *org;												//
		}
}

