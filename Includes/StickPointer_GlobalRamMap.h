/*--------------------------------------------------------------------------*\

    Filename       : global_ram_map.h
    Description    : derived from U1 global_ram.h
                     this file maps the global memory used in U1 code
                     to StickPointerConfig_t and StickPointerData_t structures
  ------------------
    Date           : 2020-02-10
    Copyright	   : (C) 2020 by Cirque Corporation
                     Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __GLOBAL_RAM_MAP_H__
#define __GLOBAL_RAM_MAP_H__

#include "StickPointer.h"
#include "StickPointerApi.h"

extern StickPointerConfig_t* pLocalSPConfig;
extern StickPointerData_t* pLocalSPData;

#define		ADC_REG_SP_X	(&pLocalSPData->sp_XMeasValue)	//;SP
#define		ADC_REG_SP_Y	(&pLocalSPData->sp_YMeasValue)	//;SP
#define		ADC_REG_SP_Z	(&pLocalSPData->sp_ZMeasValue)	//;SP

// Mapping of structured RAM to U1 global RAM
#define g_SP_NumScanPerFrame        (pLocalSPConfig->SP_NumScanPerFrame)
//#define g_Device_Ctrl_Flag			(pLocalSPData->Device_Ctrl_Flag)   	// Device control flag
#define g_Device_Ctrl_Flag			(pLocalSPConfig->Device_Ctrl_Flag)   	// Device control flag
#define 	cPS2_Monitor_Cmd				(cBIT0)			// PS2 Monitor command flag											0x800041
#define 	cPS2_ALPS_Cmd					(cBIT1)			// PS2 Alps command flag
#define 	cMeasurement_Noise_f			(cBIT2)			// Noise measurement permission flag
#define 	cReport_Protocol_f				(cBIT3)			// I2C SET / GET_PROTOCOL command set value (currently unused, but save)
#define 	cLock_Report_Interface_f		(cBIT4)			// Lock Report interface   (0:UnLock, 1:Lock) 
#define 	cReport_Interface_f				(cBIT5)			// Current Report interface(0:PS2  1:I2C)
#define 	cSet_PowerOff_Cmd_f				(cBIT6)			// SET POWER OFF command reception flag
#define 	cAFE_Init_at_Reset_Command_f	(cBIT7)			// Schedule the AFS initialization when the next reset command is received
#define 	cI2C_Mouse_KB_Data_Enable_f		(cBIT8)			// I2C ID1 & ID2 Input Report permission flag								0x800040
#define 	cI2C_Vendor1_Data_Enable_f		(cBIT9)			// I2C ID3 Vendor Class 1 (XYZ)     Input Report permission flag
#define 	cI2C_Vendor2_Data_Enable_f		(cBIT10)		// I2C ID4 Vendor Class 2 (PalmBit) Input Report permission flag
#define 	cFrq_Hopping_Disable			(cBIT11)		// Frequency hopping disable
#define 	cFix_Idle_Mode_f				(cBIT12)		// Debugging setting flags that are fixed in Idle mode
#define 	cGRV_Gamma_Calc_Enable			(cBIT13)		// Gamma correction calculation setting of the center of gravity calculation(0=Disable 1=Enable)
#define 	cPTP_Data_Enable_f				(cBIT14)		// I2C PTP Input Report permission flag
#define 	cSP_Data_Enable_f				(cBIT15)		// I2C StickPointer Data Input Report permission flag
#define 	cGP_Button_Disable_f			(cBIT16)		// GP button output disable flag (0 = Enable 1 = Disable)
#define 	cSP_Button_Disable_f			(cBIT17)		// SP button output disable flag (0 = Enable 1 = Disable)
#define 	cGP_Feed_Disable_f				(cBIT18)		// GP Feed data output disable flag (0 = Enable 1 = Disable)
#define 	cSP_Feed_Disable_f				(cBIT19)		// SP Feed data output disable flag (0 = Enable 1 = Disable)
#define 	cSP_Test_Mode_Enable_f			(cBIT20)		// Feed data output enable flag for SP test mode
#define     cI2C_SP_As_Mouse_Enable_f       (cBIT21) // currently same as cPTP_Data_Enable_f, but may be different in future

#define g_Image_Filter		 		(pLocalSPConfig->Image_Filter) 	// 53 Image data filter settings
#define		cABS_Moving_Average_Enable	(cBIT0)				// 		ADC ABS value moving average setting
#define		cCHG_Moving_Average_Enable	(cBIT1)				// 		CHANGE value moving average setting
#define		cSharpness_Filter_Enable	(cBIT2)				// 		ON data creation for the sharpness filter (Regardless of aspect oblique direction)
#define		cDiagonal_S_Filter_Enable	(cBIT3)				// 		Diagonal sharpness filter for creating ON data (add diagonal direction)
#define		cSmallFinger_Filter_Enable	(cBIT4)				// 		ON data for creating data between the peak prediction filter
#define		cMovable_Filter_Enable		(cBIT5)				// 		high-low-low-high ON data block recognition filter
#define 	cADC_Noise_Reduction_Enable	(cBIT6 | cBIT7)		// 		Noise Reduction ()0...OFF  1...1/2    2...1/4)

#define g_SP_Config					(pLocalSPConfig->SP_Config) 	// 99 Stick Pointer Configration
#define 	cReverse_SP_Xpos		(cBIT0)					//    1=X-axis coordinate inversion
#define 	cSP_Z_Function			(cBIT1)					//    0:XY      1=XYZ
#define 	cSP_Sensor_Type			(cBIT2|cBIT3|cBIT4)		//    0:EB      1=EC       2=ED      3=EE 
#define 	cSP_Cap_Type			(cBIT5|cBIT6)			//    0:STD     1=DELL     2=Lenovo  3=xxx

#define g_SP_Noise_Th				(pLocalSPConfig->SP_Noise_Th)  // 105 SP Noise abnormal data removal threshold
#define g_SP_Noise_delta_Th			(pLocalSPConfig->SP_Noise_delta_Th)  // 106 SP Noise decision variable threshold (cumulative value of the difference of the four data)
#define g_SP_Cusor_Curve_Type		(pLocalSPConfig->SP_Cusor_Curve_Type)  // 107 SP Acceleration curve selection
#define g_SP_Accel_Ratio			(pLocalSPConfig->SP_Accel_Ratio)  // 108 SP Acceleration magnification

#define g_SP_Filter_Ctrl			(pLocalSPConfig->SP_Filter_Ctrl)  // 109 SP Filtering control
#define 	cSP_Jitter_Filter_Enable	(cBIT0)				//		  Jitter filter enable bit

#define g_SP_Calib_Ctrl				(pLocalSPConfig->SP_Calib_Ctrl) 	// 110 SP SP calibration control
#define 	cSP_BkGnd_Calib_Enable		(cBIT0) 			// 		  Background calibration enable bit

#define g_SP_Output_TH_Normal		(pLocalSPConfig->SP_Output_TH_Normal)  // 111 SP Data output decision threshold 23gf
#define g_SP_Output_TH_Overload		(pLocalSPConfig->SP_Output_TH_Overload)  // 112 SP Data output decision threshold 60gf (when excessive load)
#define g_SP_Move_TH_XY				(pLocalSPConfig->SP_Move_TH_XY)  // 113 SP Operation presence or absence (Xch, Ych) decision threshold
#define g_SP_Move_TH_Z				(pLocalSPConfig->SP_Move_TH_Z)  // 114 SP Operation presence or absence (Zch) decision threshold
#define g_SP_Stability				(pLocalSPConfig->SP_Stability)  // 115 SP Operation no continuation counter setting  Max. 2.55s＝10ms*255
#define g_SP_Brake_TH				(pLocalSPConfig->SP_Brake_TH)  // 116 SP Braking processing effective threshold ()about 100gf)
#define g_SP_Cursor_STOP_TH			(pLocalSPConfig->SP_Cursor_STOP_TH)  // 117 SP Cursor stop processing effective threshold
#define g_SP_Naderu_Move_TH_XY		(pLocalSPConfig->SP_Naderu_Move_TH_XY)  // 118 SP Pat operation presence or absence (Xch, Ych) decision threshold

#define g_SP_Tap_Ctrl				(pLocalSPConfig->SP_Tap_Ctrl)  // 119 SP Tap control
#define 	cSP_tap_enable_f		(cBIT0)					// 		  Tap permission flag 0=Disable 1=Enable
#define 	cSP_single_tap_f		(cBIT1)					// 		  Single tap mode flag  0=Disable 1=Enable
#define 	cSP_tap_setting			(cBIT2|cBIT3)			// 		  Tap sensitivity setting  0=Low, 1=Mid, 2=High

#define g_SP_Output_TH_Z			(pLocalSPConfig->SP_Output_TH_Z)  // 120 SP Z data output (for RAW mode) decision threshold 60gf
#define g_SP_tap_p_Low				(pLocalSPConfig->SP_tap_p_Low)  // 122 SP Tap Enable decision peak data reference value
#define g_SP_tapdlt_p_Low			(pLocalSPConfig->SP_tapdlt_p_Low)  // 123 SP Tap effective judgment variation peak data reference value				(unused)
#define g_SP_tapoktm_Low			(pLocalSPConfig->SP_tapoktm_Low)  // 124 SP Tap valid time counter set value
#define g_SP_w_acttm_Low			(pLocalSPConfig->SP_w_acttm_Low)  // 125 SP Double action latency settings
#define g_SP_taptm_p_Low			(pLocalSPConfig->SP_taptm_p_Low)  // 126 SP Tap Enable peak time setting
#define g_SP_tap_p_Normal			(pLocalSPConfig->SP_tap_p_Normal)  // 127 SP Tap Enable decision peak data reference value
#define g_SP_tapdlt_p_Normal		(pLocalSPConfig->SP_tapdlt_p_Normal)  // 128 SP Tap effective judgment variation peak data reference value				(unused)
#define g_SP_tapoktm_Normal			(pLocalSPConfig->SP_tapoktm_Normal)  // 129 SP Tap valid time counter set value
#define g_SP_w_acttm_Normal			(pLocalSPConfig->SP_w_acttm_Normal)  // 130 SP Double action latency settings
#define g_SP_taptm_p_Normal			(pLocalSPConfig->SP_taptm_p_Normal)  // 131 SP Tap Enable peak time setting
#define g_SP_tap_p_High				(pLocalSPConfig->SP_tap_p_High)  // 132 SP Tap Enable decision peak data reference value
#define g_SP_tapdlt_p_High			(pLocalSPConfig->SP_tapdlt_p_High)  // 133 SP Tap effective judgment variation peak data reference value				(unused)
#define g_SP_tapoktm_High			(pLocalSPConfig->SP_tapoktm_High)  // 134 SP Tap valid time counter set value
#define g_SP_w_acttm_High			(pLocalSPConfig->SP_w_acttm_High)  // 135 SP Double action latency settings
#define g_SP_taptm_p_High			(pLocalSPConfig->SP_taptm_p_High)  // 136 SP Tap Enable peak time setting

#define g_SP_Press_Ctrl				(pLocalSPConfig->SP_Press_Ctrl) 	// 137 SP Press control
#define 	cSP_press_enable_f		(cBIT0)					// 		  Press permission flag 0=Disable 1=Enable

#define g_SP_press_wait				(pLocalSPConfig->SP_press_wait) 	// 138 SP Press for the end of the operation stability confirmation counter set value
#define g_SP_OverLoad_Vector		(pLocalSPConfig->SP_OverLoad_Vector) 	// 139 SP Vector value at the time of excessive load(300gf) 
#define g_SP_z_on					(pLocalSPConfig->SP_z_on) 	// 140 SP Press for Z_ONE determination reference value
#define g_SP_Jitter_Window			(pLocalSPConfig->SP_Jitter_Window)  // 153 SP Jitter window set value of ABS data
#define g_SP_Zch_Output_Err_TH		(pLocalSPConfig->SP_Zch_Output_Err_TH)  // 154 SP Zch abnormal output decision threshold
#define g_SP_BkGnd_Calib_Time		(pLocalSPConfig->SP_BkGnd_Calib_Time)  // 155 SP Background calibration implementation interval time
#define g_SP_Output_TH_Noisy		(pLocalSPConfig->SP_Output_TH_Noisy)  // 162 SP Middle & Big Data output determination threshold at noise detection

/*===========================*/
/*   Control flag	         */
/*===========================*/
//EXTERN vuint32	g_gp_f;
#define g_gp_f                      (pLocalSPData->gp_f)
	#define cScan_Timer_f			(cBIT0)		// b0...Scan cycle timer generation flag
	#define cSense_Reserved_f		(cBIT1)		// b1...Sensor scan reservation flag
	#define cSense_Complete_f		(cBIT2)		// b2...Sensor scan interrupt flag
	#define cData_Ready_f			(cBIT3)		// b3...Sensor scan data ready flag
	#define cForce_Calib_f 			(cBIT4)		// b4...Calibration run flag
	#define cPosition_Calc_GRV_f 	(cBIT5)		// b5...Flag to specify the coordinates to the center of gravity calculation method
	#define cPS2_2nd_Packet_f		(cBIT6)		// b6...second packet output reservation flag of PS2 Raw Mode
	#define cAA_00_Out_f			(cBIT7)		// b7..PS2 AA00 code output reservation flag	
	#define cPOR_DR_Out_f			(cBIT8)		// b8..I2C POR DR output reservation flag
	#define cDouble_Tap_f			(cBIT9)		// b9..Double tap bit (1 finger)
	#define cLast_output_code_f		(cBIT10)	// b10..PS2 final output data type (0 = command response 1 = packet)
	#define cCmd_conv_set_Addr_f	(cBIT11)	// b11..PS2 monitor command mode address set instruction flag
	#define cTimer0_TimeUp_f		(cBIT12)	// b12..Timer0 interrupt occurrence flag
	#define cTimer1_TimeUp_f		(cBIT13)	// b13..Timer1 interrupt occurrence flag
	#define cTimer2_TimeUp_f		(cBIT14)	// b14..Timer2 flag to detect that it has changed to the interrupt generation flag RV (0 = QUD 1 = GRV)
	#define cON_After_NegCalib_f	(cBIT15)	// b15..Finger discovery flag after negative capacity Calibration generation
	#define cLast_Pointing_GRV		(cBIT16)	// b16..If you had the last time the center of gravity calculation 1
	#define cGPIO_Input_f			(cBIT17)	// b17..GPIO interrupt flag
	#define cForce_INIT_AFE_f		(cBIT18)	// b18..AFE Initialization
	#define cVette_Data_Ready_f		(cBIT19)	// b19..PS2 ADC data output for plug
	#define cFinger_Over_f			(cBIT20)	// b20..Flag that indicates that it has detected more than the detection index finger
	#define cDouble_Tap_2finger_f	(cBIT21)	// b21..Double-tap bit (2 finger)
	#define cKeyScan_Reserved_f		(cBIT22)	// b22..Key scan reservation flag
	#define cPS2_NAKCODE_f			(cBIT23)	// b23..PS2 NAK code selection flag
	#define cMeasure_Internal_Cap_f	(cBIT24)	// b24.. Internal capacity measurement flag
	#define cOSC_STOP_CANCEL_f		(cBIT25)	// b25.. OSC75M stop cancellation flag
	#define cPTP_Finger_Over_f		(cBIT26)	// b26.. PTP finger overflow flag (required in order to pass the HCK of PTP-Ver.1)
	#define cIdle_Touch_f			(cBIT27)	// b27.. Indicates a touch occurred during Idle
    #define cFingerProcComplete_f   (cBIT28)

///*===========================================*/
///*   Idle scan noise scan			         */
///*===========================================*/
enum ePower_mode
{
	Power_mode_Active = 0x07,
	Power_mode_Idle1 = 0x10,
	Power_mode_Idle2 = 0x2F,
	Power_mode_Sleep = 0x7F
};
//EXTERN uint8_t g_Power_Mode;                                //
#define g_Power_Mode    (pLocalSPData->Power_Mode) 

//EXTERN uint16_t	g_Big_Noise_Timer;							// Large noise detection timer
#define g_Big_Noise_Timer   (pLocalSPData->Big_Noise_Timer)
//EXTERN uint16_t	g_Middle_Noise_Timer;						// Medium noise detection timer
#define g_Middle_Noise_Timer   (pLocalSPData->Middle_Noise_Timer)

//EXTERN struct Pointer_Data Xdir;
#define Xdir    (pLocalSPData->_Xdir)
//EXTERN struct Pointer_Data Ydir;
#define Ydir    (pLocalSPData->_Ydir)

//EXTERN int8_t		g_scroll_count_V;			// Scroll code (vertical direction)
#define g_scroll_count_V    (pLocalSPData->scroll_count_V)
//EXTERN int8_t		g_scroll_count_H;			// Scroll code (horizontal direction)
#define g_scroll_count_H    (pLocalSPData->scroll_count_H)

//EXTERN uint16_t	g_Pointer_Cancel_Timer;				// Pointer movement cancel timer
#define g_Pointer_Cancel_Timer  (pLocalSPData->Pointer_Cancel_Timer)

/*===========================*/
/*   SP control flag		 */
/*===========================*/
//EXTERN vuint32	g_sp_f;
#define g_sp_f                      (pLocalSPData->sp_f)
	#define cSP_motion_active_f		(cBIT0)		// b0...SP operation presence flag
	#define cSP_ch_motion_active_f	(cBIT1)		// b1...SP_CH operation presence flag
	#define cSP_Braking_continue_f	(cBIT2)		// b2...SP brake processing continuation flag
	#define cSP_tap_on_f			(cBIT3)		// b3...SP tap ON flag
	#define cSP_press_on_f			(cBIT4)		// b4...SP Press ON flag
	#define cSP_zsw_on_f			(cBIT5)		// b5...SP ZSW ON flag
	#define cSP_over_load_f			(cBIT6)		// b6...SP excessive load flag
	#define cSP_disable_cursor_f	(cBIT7)		// b7...SP cursor movement ban flag
	#define cSP_Touch_f				(cBIT8)		// b8...SP
	#define cSP_old_tap_status_f	(cBIT9)		// b9...SP
	#define cSP_old_press_status_f	(cBIT10)	// b10..SP
	#define cSP_zsw_wait_f			(cBIT11)	// b11..SP
	#define cSP_zsw_deley_on_f		(cBIT12)	// b12..SP
	#define cSP_zsw_deley_off_f		(cBIT13)	// b13..SP
	#define cSP_old_zsw_status_f	(cBIT14)	// b14..SP
	#define cSP_calib_complete_f	(cBIT15)	// b15..SP calibration completion flag
	#define cSP_FIFO32_complete_f	(cBIT16)	// b16..SP Sensing ADC data 32 FIFO buffer full flag
	#define cSP_ToWheel             (cBIT17)
//	#define							(cBIT18)	// b18..
//	#define							(cBIT19)	// b19..
//	#define							(cBIT20)	// b20..
//	#define							(cBIT21)	// b21..
//	#define							(cBIT22)	// b22..
//	#define							(cBIT23)	// b23..
//	#define							(cBIT24)	// b24..
//	#define							(cBIT25)	// b25..
//	#define							(cBIT26)	// b26..
//	#define							(cBIT27)	// b27..
//	#define							(cBIT28)	// b28..
//	#define							(cBIT29)	// b29..
//	#define							(cBIT30)	// b30..
//	#define							(cBIT31)	// b31..

/*=================================================================*/
/*   SP sensor sensing 											   */
/*=================================================================*/
//EXTERN uint16_t 	g_SP_REF[3];				// SP data output reference value(X,Y,Z)										12bit
#define g_SP_REF                        (pLocalSPData->SP_REF)
//EXTERN uint16_t 	g_SP_PREREF[3];				// SP operation existence determination reference value(X,Y,Z)					12bit
#define g_SP_PREREF                     (pLocalSPData->SP_PREREF)
//EXTERN uint16_t 	g_SP_Raw[4][3];				// SP sensing RAW data (360 times the integral data [1,2,3,4] [x, y, z])		12bit
#define g_SP_Raw                        (pLocalSPData->SP_Raw)
//EXTERN uint16_t 	g_SP_AVG[3];				// SP sensing RAW data 360 times integral data 4 pieces of average value(X,Y,Z)	12bit
#define g_SP_AVG                        (pLocalSPData->SP_AVG)
//EXTERN uint16_t 	g_SP_SUM2[3];				// SP sensing ADC data moving average 2 times(X,Y,Z)							13bit
#define g_SP_SUM2                       (pLocalSPData->SP_SUM2)
//EXTERN uint16_t 	g_SP_SUM4[3];				// SP sensing ADC data moving average 4 times(X,Y,Z)							14bit
#define g_SP_SUM4                       (pLocalSPData->SP_SUM4)
//EXTERN uint16_t 	g_SP_SUM8[3];				// SP sensing ADC data moving average 8 times(X,Y,Z)							15bit
#define g_SP_SUM8                       (pLocalSPData->SP_SUM8)
//EXTERN uint16_t 	g_SP_SUM16[3];				// SP sensing ADC data moving average 16 times(X,Y,Z)							16bit
#define g_SP_SUM16                      (pLocalSPData->SP_SUM16)
//EXTERN uint32_t 	g_SP_SUM32[3];				// SP sensing ADC data moving average 32 times(X,Y,Z)							17bit
#define g_SP_SUM32                      (pLocalSPData->SP_SUM32)
//EXTERN uint16_t 	g_SP_AVG2[3];				// Cumulative value for two SP sensing ADC data(X,Y,Z)							13bit
#define g_SP_AVG2                       (pLocalSPData->SP_AVG2)
//EXTERN uint16_t 	g_SP_AVG4[3];				// Cumulative value for four SP sensing ADC data(X,Y,Z)							14bit
#define g_SP_AVG4                       (pLocalSPData->SP_AVG4)
//EXTERN uint32_t 	g_SP_AVG32[3];				// Cumulative value for 32 SP sensor sensing ADC data(X,Y,Z)					17bit
#define g_SP_AVG32                      (pLocalSPData->SP_AVG32)
//EXTERN uint16_t 	g_SP_FIFO[32][3];			// SP Sensing FIFO buffer for 32 pieces (X, Y, Z) of ADC data					12bit
#define g_SP_FIFO                       (pLocalSPData->SP_FIFO)
//EXTERN uint8_t 	g_SP_FIFO32_Counter;		// SP Sensing ADC data 32 FIFO buffer counter
#define g_SP_FIFO32_Counter             (pLocalSPData->SP_FIFO32_Counter)
//EXTERN int16_t 	g_SP_ABS[3];				// SP_ABS data(X,Y,Z)															12bit
#define g_SP_ABS                        (pLocalSPData->SP_ABS)
//EXTERN int16_t 	g_SP_ABS_ORG[3];			// SP_ABS reference data(X,Y,Z)												12bit
#define g_SP_ABS_ORG                    (pLocalSPData->SP_ABS_ORG)
//EXTERN uint16_t 	g_SP_Noise[3];				// SP noise determination variation value (X, Y, Z) the moving average of the integrated value of the difference between the four pieces of data (3 times)
#define g_SP_Noise                      (pLocalSPData->SP_Noise)
//EXTERN vuint8 	g_SP_Scan_Counter;			// SP scan repetition counter
#define g_SP_Scan_Counter               (pLocalSPData->SP_Scan_Counter)
//EXTERN uint16_t	g_SP_Stability_Counter;		// SP operation no continuation counter(forSP)						Max. 655s＝256*256*10ms
#define g_SP_Stability_Counter          (pLocalSPData->SP_Stability_Counter)

// PTP has g_SP_Noise_Cancel_Counter--not sure why, maybe older version of SP?

//EXTERN uint8_t	g_SP_Zch_Err_Counter;		// SP_Zch Abnormal output continuous detection number
#define g_SP_Zch_Err_Counter            (pLocalSPData->SP_Zch_Err_Counter)
//EXTERN uint8_t	g_SP_Initialize_Counter;	// SP reference value initialization waiting counter(forSP)
#define g_SP_Initialize_Counter         (pLocalSPData->SP_Initialize_Counter)
#define 			cSP_Ref_Init_f		(cBIT7)		// b7...SP standard value initialization flag
//EXTERN uint16_t 	g_SP_Noise_Continue_Counter;// SP noise filter duration(for SP)  3 seconds = 300*10ms
#define g_SP_Noise_Continue_Counter     (pLocalSPData->SP_Noise_Continue_Counter)
//EXTERN uint16_t 	g_SP_Vector_data;			// Vector data of SP_ABS data													14bit
#define g_SP_Vector_data                (pLocalSPData->SP_Vector_data)
//EXTERN uint16_t 	g_SP_Vector_SUM4;			// Moving average of SP vector data SUM4										14bit
#define g_SP_Vector_SUM4                (pLocalSPData->SP_Vector_SUM4)
//EXTERN int16_t 	g_SP_Vector_Change;			// SP vector data amount of change												14bit
#define g_SP_Vector_Change              (pLocalSPData->SP_Vector_Change)
//EXTERN int16_t 	g_SP_Output_Vector;			// SP output vector quantity													14bit
#define g_SP_Output_Vector              (pLocalSPData->SP_Output_Vector)
////EXTERN uint16_t 	g_SP_debug[120];			// debug
//#define g_SP_debug                      (globalMemory.g_SP_debug)

/*=================================================================*/
/*   SP tap processing											   */
/*=================================================================*/

// PTP has g_SP_tamp_ref[] etc--not sure why, maybe older version of SP?

//EXTERN uint8_t	g_SP_tap_job_no;			// SP tap job number
#define g_SP_tap_job_no                 (pLocalSPData->SP_tap_job_no)
//EXTERN uint8_t	g_SP_taptm;					// SP tap valid time counter
#define g_SP_taptm                      (pLocalSPData->SP_taptm)
//EXTERN uint16_t	g_SP_tapdt;					// SP tap active state peak data
#define g_SP_tapdt                      (pLocalSPData->SP_tapdt)
//EXTERN uint8_t	g_SP_tapdelta;				// SP tap effective state variation peak data
#define g_SP_tapdelta                   (pLocalSPData->SP_tapdelta)
//EXTERN uint8_t	g_SP_t_peak_tm;				// Time until the SP tap peak
#define g_SP_t_peak_tm                  (pLocalSPData->SP_t_peak_tm)
//EXTERN uint8_t	g_SP_tapwait;				// SP tap the end of the operation stabilization wait time
#define g_SP_tapwait                    (pLocalSPData->SP_tapwait)
//EXTERN uint8_t	g_SP_Tap_Out;				// SP tap output bit(b0=SWL, b1=SWR, b2-b7=0)
#define g_SP_Tap_Out                    (pLocalSPData->SP_Tap_Out)

/*=================================================================*/
/*   SP Press Processing										   */
/*=================================================================*/
//EXTERN uint8_t	g_SP_press_wait_Counter;	// SP press for the end of the operation stability confirmation counter
#define g_SP_press_wait_Counter         (pLocalSPData->SP_press_wait_Counter)
//EXTERN uint8_t	g_SP_over_load_Counter;		// SP excessive load time measurement counter
#define g_SP_over_load_Counter          (pLocalSPData->SP_over_load_Counter)

/*=================================================================*/
/*   SP Tap & Press integration process							   */
/*=================================================================*/
//EXTERN uint8_t	g_SP_zsw_wait_cnt;			// SP processing wait counter
#define g_SP_zsw_wait_cnt               (pLocalSPData->SP_zsw_wait_cnt)

#endif // __GLOBAL_RAM_MAP_H__

#ifdef __cplusplus
}
#endif
