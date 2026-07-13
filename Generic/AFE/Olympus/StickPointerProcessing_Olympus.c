#if (STICKPOINTER_SUPPORT == 1)

#ifdef __cplusplus
extern "C" {
#endif

#include <string.h>
#include "QuickMeasView.h"
#include "HID.h"
#include "HidReports.h"
#include "HidReports_Mouse.h"
#include "GenericMouseGestures.h"
#include "CRQ_ButtonApi.h"
#include "StickPointer.h"
#include "StickPointerAPI.h"
#include "StickPointerProcessing_Olympus.h"

//static void AfeResultProcess( const Config_StickPointer_RO_t *configRO, size_t iteration, size_t electrodeIndex, int16_t *results )
//{
//	StickPointerData_t* pSPData = (StickPointerData_t*) configRO->configDataHeader.nonPersistData;
//
//    pSPData->sp_XMeasValue = results[0];
//    pSPData->sp_YMeasValue = results[1];
//    pSPData->sp_ZMeasValue = results[2];
//}

void StickPointerOlympus_Init( const TaskOlympusMeasToContactInfo_t *info, const MeasEngineSet_Olympus_t *stickPointerMeasSet )
{
	StickPointer_Init(info->pStickPointerInfo);

    // Record measurement set pointer for stick pointer
    info->pStickPointerInfo->pSPData->_pMeasInfo = (void*)stickPointerMeasSet;
}

MeasEngineStatus_t StickPointerOlympus_StartMeas( const TaskOlympusMeasToContactInfo_t *info )
{
    //if ( configRW->enabled )
    if(true)
    {
        MeasEngineSet_Olympus_t measSet = *((MeasEngineSet_Olympus_t*)info->pStickPointerInfo->pSPData->_pMeasInfo);
        measSet.resultBaseAddr = info->pStickPointerInfo->pSPData->_sp_MeasValues;

        // Setup state variables
        return StartMeasSet_Olympus( &info->measEngine, &measSet );
    }
    else
    {
        return MeasEngineStatus_Inactive;
    }
}

uint8_t StickPointerOlympus_Process( const TaskOlympusMeasToContactInfo_t *info)
{
	StickPointerData_t* pSPData = info->pStickPointerInfo->pSPData;
	StickPointerConfig_t* pSPConfig = info->pStickPointerInfo->pSPConfig;

	#if (DEBUG_TRACING == 1)
	int16_t spQMVData[10];
	uint32_t i = 0;
	#endif // DEBUG_TRACING

	// !! there's some refactoring that can be done here...
	pSPData->SP_Scan_Counter = 0;
	// process the 12 meas results as 4 groups of 4 values (x,y,z,0, AFE forces even numbered groups)
	for( uint32_t mIndex = 0; mIndex < 4; ++mIndex)
	{
		#if (DEBUG_TRACING == 1)
		if ( QMV_IS_ENABLED( QMV_StickPointer ) )
		{
			i = 0;
			// send each xyz raw stick measurement out via QMV
			spQMVData[i++] = (int16_t)pSPData->_sp_MeasValues[mIndex * 4 + 0],
			spQMVData[i++] = (int16_t)pSPData->_sp_MeasValues[mIndex * 4 + 1],
			spQMVData[i++] = (int16_t)pSPData->_sp_MeasValues[mIndex * 4 + 2],

			QuickMeasView_SendMeasPacket( QMV_StickPointer, QmvId_StickPointer_Raw, i, 1, spQMVData );
		}
		#endif // DEBUG_TRACING

		StickPointer_Process(info->pStickPointerInfo, pSPData->_sp_MeasValues[mIndex * 4 + 0],
									  pSPData->_sp_MeasValues[mIndex * 4 + 1],
									  pSPData->_sp_MeasValues[mIndex * 4 + 2]);
		#if (DEBUG_TRACING == 1)
		if ( QMV_IS_ENABLED( QMV_StickPointer ) )
		{
			i = 0;
			// send scaled and offset xyz stick measurement out via QMV
			// avg only changes every fourth frame but I want it in this channel to graph avg over raw
			spQMVData[i++] = (int16_t)pSPData->sp_XMeasValue,
			spQMVData[i++] = (int16_t)pSPData->sp_YMeasValue,
			spQMVData[i++] = (int16_t)pSPData->sp_ZMeasValue,
			spQMVData[i++] = (int16_t)pSPData->SP_AVG[0],
			spQMVData[i++] = (int16_t)pSPData->SP_AVG[1],
			spQMVData[i++] = (int16_t)pSPData->SP_AVG[2],

			QuickMeasView_SendMeasPacket( QMV_StickPointer, QmvId_StickPointer_ScaledOffsetToAvg, i, 1, spQMVData );
		}
		#endif // DEBUG_TRACING
	}

	#if (DEBUG_TRACING == 1)
	if ( QMV_IS_ENABLED( QMV_StickPointer ) )
	{
		i = 0;
		// send generated stick pointer abs
		spQMVData[i++] = pSPData->SP_ABS[0];
		spQMVData[i++] = pSPData->SP_ABS[1];
		spQMVData[i++] = pSPData->SP_ABS[2];

		QuickMeasView_SendMeasPacket( QMV_StickPointer, QmvId_StickPointer_SPAbs, i, 1, spQMVData );
	}
	#endif // DEBUG_TRACING

	// get buttons
	uint16_t buttons = Cirque_GetButtons();

	// if not stick as mouse, send stick raw data packet
	if ((pSPConfig->Device_Ctrl_Flag & cI2C_SP_As_Mouse_Enable_f) == 0)
	{
		bool bSendReport = false;
		bool bForceEmptyABSVals = false;

		// if stick being touched
		if(pSPData->SP_ABS[2] >= pSPConfig->SP_RawAbs_Send_Threshold)
		{
			bSendReport = true;
			pSPData->SP_ZIdleCount = pSPConfig->SP_ZIdle_Value;
		}
		else
		{
			if(pSPData->SP_ZIdleCount > 0)
			{
				pSPData->SP_ZIdleCount--;
				bSendReport = true;
				bForceEmptyABSVals = true;
			}
		}

		if( (buttons & (CRQ_ButtonLeft_StickPointer | CRQ_ButtonRight_StickPointer | CRQ_ButtonMiddle_StickPointer)) != pSPData->SP_LastButtons )
		{
			bSendReport = true;
		}

		if(bSendReport)
		{
			Hid_Report_t report;
			report.length_LittleEndian = STORE_LITTLE_ENDIAN_16(2 + 1 + 7);
			report.id = HID_Rep_ID_Alps_StickPointerAbs;

			report.data[0] = (buttons & CRQ_ButtonLeft_StickPointer) != 0 ? 0x01 : 0;
			report.data[0] |= (buttons & CRQ_ButtonRight_StickPointer) != 0 ? 0x02 : 0;
			report.data[0] |= (buttons & CRQ_ButtonMiddle_StickPointer) != 0 ? 0x04 : 0;

			if(bForceEmptyABSVals)
			{
				for(size_t i = 1; i < 7; ++i)
				{
					report.data[i] = 0;
				}
			}
			else
			{
				report.data[1] = pSPData->SP_ABS[0] & 0xFF;
				report.data[2] = (pSPData->SP_ABS[0] >> 8) & 0xFF;
				report.data[3] = pSPData->SP_ABS[1] & 0xFF;
				report.data[4] = (pSPData->SP_ABS[1] >> 8) & 0xFF;
				report.data[5] = pSPData->SP_ABS[2] & 0xFF;
				report.data[6] = (pSPData->SP_ABS[2] >> 8) & 0xFF;
			}

			Cirque_Hid.PendInputReport(info->hid, report.length_LittleEndian, (uint8_t*)&report);
		}
	}
	else // mouse mode
	{
		// reset abs settings
		pSPData->SP_ZIdleCount = pSPConfig->SP_ZIdle_Value;

		// send mouse data
		GenericMouseGestures_Data_t mouseData = {0};
		StickPointer_GetDeltas(info->pStickPointerInfo, &mouseData.xDeltaAccum, &mouseData.yDeltaAccum);

		if((pSPConfig->SP_Tap_Ctrl & cSP_tap_enable_f) && (pSPData->SP_Tap_Out != 0))
		{
			buttons |= CRQ_ButtonLeft_StickPointer;
		}

		if(mouseData.xDeltaAccum != 0 || mouseData.yDeltaAccum != 0 ||
			(buttons & (CRQ_ButtonLeft_StickPointer | CRQ_ButtonRight_StickPointer | CRQ_ButtonMiddle_StickPointer)) != pSPData->SP_LastButtons)
		{
			if(HidReports_Mouse_PendReport(GetHidHwContext(info->hid), &mouseData, buttons, ( CRQ_ButtonLeft_StickPointer | CRQ_ButtonRight_StickPointer | CRQ_ButtonMiddle_StickPointer ) ) == osOK)
			{
				StickPointer_ClearDeltas(info->pStickPointerInfo);
			}
		}
	}

	pSPData->SP_LastButtons = buttons & (CRQ_ButtonLeft_StickPointer | CRQ_ButtonRight_StickPointer | CRQ_ButtonMiddle_StickPointer);

	return 0;
}

#ifdef __cplusplus
}
#endif

#endif
