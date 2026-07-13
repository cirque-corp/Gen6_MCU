/*--------------------------------------------------------------------------*\

    Filename       : StickPointerApi.cpp
    Description    : implementation of StickPointer Api
  ------------------
    Date           : 2020-03-20
    Copyright	   : (C) 2020 by Cirque Corporation
                     Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#include "StickPointer_GlobalRamMap.h"
#include "StickPointer.h"
#include "StickPointer_Config.h"
#include "StickPointerApi.h"

StickPointerConfig_t* pLocalSPConfig = NULL;
StickPointerData_t* pLocalSPData = NULL;

// this is the U1 const config array used to init the statically allocated global memory
extern const unsigned char DevCfg[256];

STICKPOINTER_API int StickPointer_Init(StickPointerInfo_t* pSPInfo)
{
    pLocalSPConfig = pSPInfo->pSPConfig;
    pLocalSPData = pSPInfo->pSPData;

    // zero init working ram
    memset(pSPInfo->pSPData, 0, sizeof(StickPointerData_t));

    // -- from AFE_INITIALIZE() --
    // SP reference value setting					            ;SP
    pSPInfo->pSPData->SP_Initialize_Counter = 0x0F;								// SP reference value initialization wait counter set
    pSPInfo->pSPData->SP_Initialize_Counter |= cSP_Ref_Init_f;					// SP standard value initialization flag set
    pSPInfo->pSPData->SP_FIFO32_Counter = 0;									// SP Sensing ADC data 32 FIFO buffer counter reset
    SP_CLR_F(cSP_FIFO32_complete_f);							// Reset FIFO buffer full flag for 32 SP sensing ADC data

    SP_INIT_PARAMETER();

#if (STICKPOINTERDLL_BUILD == 1)
    StickPointerConfig_InitDefault();
#endif

    // Reset SP Scan counter
    pSPInfo->pSPData->SP_Scan_Counter = 0;
    pSPInfo->pSPData->Power_Mode = Power_mode_Active;

    return 0;
}

STICKPOINTER_API int StickPointer_Process(StickPointerInfo_t* pSPInfo, int16_t xMeas, int16_t yMeas, int16_t zMeas)
{
    pLocalSPConfig = pSPInfo->pSPConfig;
    pLocalSPData = pSPInfo->pSPData;

    // make values absolute
    pSPInfo->pSPData->sp_XMeasValue = (uint16_t)((int32_t)xMeas + 32768);
    pSPInfo->pSPData->sp_YMeasValue = (uint16_t)((int32_t)yMeas + 32768);
    pSPInfo->pSPData->sp_ZMeasValue = (uint16_t)((int32_t)zMeas + 32768);

    // this was the U1 AFE ISR code that was called to handle the stick pointer measurements
    Update_ADC_SP_RAW();										// ADC value storage (ADC register -> g_SP_Raw)

    pSPInfo->pSPData->SP_Scan_Counter++;										// Update scan counter

    //if (g_SP_Scan_Counter == cSP_Scan_Time)			        // Go to data operation when it is the last data set
    if (pSPInfo->pSPData->SP_Scan_Counter == pSPInfo->pSPConfig->SP_NumScanPerFrame)			        // Go to data operation when it is the last data set
    {
        Update_SP_ADC();										// Update SP scan data

        SPGP_SET_F(cData_Ready_f);							// Set scan data prepared flag
        pSPInfo->pSPData->SP_Scan_Counter = 0;						    // Control the repetition of this counter
    }

    // this was the U1 main loop stick processing task
    SP_Data_Processing_Job();

    SPGP_CLR_F(cData_Ready_f);							// clear scan data prepared flag

    return pSPInfo->pSPData->SP_Scan_Counter;
}

STICKPOINTER_API bool StickPointer_IsBeingTouched(StickPointerInfo_t* pSPInfo)
{
	// if were running as mouse
	if ((g_Device_Ctrl_Flag & cI2C_SP_As_Mouse_Enable_f) != 0)
	{
		return (pSPInfo->pSPData->sp_f & cSP_Touch_f) != 0;
	}
	else // abs mode
	{
		return pSPInfo->pSPData->SP_ABS[2] >= pSPInfo->pSPConfig->SP_RawAbs_Send_Threshold;
	}
}

STICKPOINTER_API void StickPointer_GetDeltas(StickPointerInfo_t* pSPInfo, int8_t* pXDelta, int8_t* pYDelta)
{
	// deltas are clipped to INT8_MAX/INT8_MIN

	*pXDelta = pSPInfo->pSPData->_Xdir.Rel_sum > INT8_MAX ? INT8_MAX :
				pSPInfo->pSPData->_Xdir.Rel_sum < INT8_MIN ? INT8_MIN :
				(int8_t)pSPInfo->pSPData->_Xdir.Rel_sum;

	*pYDelta = pSPInfo->pSPData->_Ydir.Rel_sum > INT8_MAX ? INT8_MAX :
				pSPInfo->pSPData->_Ydir.Rel_sum < INT8_MIN ? INT8_MIN :
				(int8_t)pSPInfo->pSPData->_Ydir.Rel_sum;
}

STICKPOINTER_API void StickPointer_ClearDeltas(StickPointerInfo_t* pSPInfo)
{
	pSPInfo->pSPData->_Xdir.Rel_sum = 0;
	pSPInfo->pSPData->_Ydir.Rel_sum = 0;
}

STICKPOINTER_API void StickPointer_SetFeedType_0Rel1Abs(StickPointerInfo_t* pSPInfo, uint8_t feedType)
{
	pSPInfo->pSPConfig->Device_Ctrl_Flag &= (uint32_t)~cI2C_SP_As_Mouse_Enable_f;

	if(feedType == 0)
		pSPInfo->pSPConfig->Device_Ctrl_Flag |= cI2C_SP_As_Mouse_Enable_f;
}

#ifdef __cplusplus
}
#endif
