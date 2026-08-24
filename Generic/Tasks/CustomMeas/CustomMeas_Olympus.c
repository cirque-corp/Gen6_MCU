/**
 ******************************************************************************
 * @file    CustomMeas_Oly1p0.c
 * @brief   This file contains the implementation of the CustomMeas measurement
 * 			task for Olympus
 *
 * @date    2019-10-01
 * @copyright (C) 2017 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

/** @addtogroup CustomMeasMeasurementTaskGeneric CustomMeas Measurement Task (Generic)
 * @brief CustomMeas Measurement Task (Generic)
 * @{
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "ProjectConfig.h"
#include "CirqueApi.h"
#include "OlympusRegUnions.h"
#include "CRQ_TimestampApi.h"
#include "CRQ_PersistentStorageApi.h"
#include "CRQ_HostDataReadyApi.h"
#include "AfePwrMgmt.h"
#include "AfePwrMgmt_Olympus.h"
#include "PowerManager.h"
#include "UpsetRecovery.h"
#include "PersistentStorage_CustomMeas.h"
#include "ExtAccess_MeasInterfaces.h"
#include "ExtAccess_MeasInterfaces_CustomMeas.h"
#include "HID.h"
#include "CustomMeas_BckgndComp.h"
#include "CustomMeas_TransientSuppression.h"

#include "CustomMeas.h"
#include "CustomMeas_Olympus.h"
#include "CustomMeas_Olympus_AFEConfigData.h"
#include "CustomMeas_PersistentStorage.h"

// debug
#include "DebugGpio.h"

#if (DEBUG_TRACING == 1)
#include "QuickMeasView.h"
#endif

#if (REAL_HW == 1)
#if AFE_OLYMPUS_VER >= 102
	#include <esirisc/interrupt.h>
	#define AFE_INTERRUPT_DISABLE() {esi_interrupt_set_mask(esi_interrupt_get_mask() & ~(1 << VectorNumber_Vafe));}
	#define AFE_INTERRUPT_ENABLE()  {esi_interrupt_set_mask(esi_interrupt_get_mask() | (1 << VectorNumber_Vafe));}

    extern unsigned long START_CUSTOM_MEAS_INFO, STOP_CUSTOM_MEAS_INFO;

    #include "CRQ_HostDataReadyApi_Gpio.h"
    bool IsI2CBusy() { return ((*A_I2C_CTL & A_I2C_CTL__BUSY) != 0); }
#else
    #error Olympus 1p1 and 0pX has been deprecated
#endif
    #define IMAGE_BASE_ADDR ((const uint8_t *)&START_CUSTOM_MEAS_INFO)
    #define IMAGE_LENGTH_ADDR (((const uint8_t *)&STOP_CUSTOM_MEAS_INFO) - ((const uint8_t *)&START_CUSTOM_MEAS_INFO))

#else // TEST
	#define AFE_INTERRUPT_DISABLE() {}
	#define AFE_INTERRUPT_ENABLE()  {}

    extern uint8_t* pCustomMeasArraysMem;
    extern uint32_t CustomMeasArraysMemSize;
    #define IMAGE_BASE_ADDR (pCustomMeasArraysMem)
    #define IMAGE_LENGTH_ADDR (CustomMeasArraysMemSize)

    bool IsI2CBusy() { return false; }
	void HostDataReady_ProcessDelay(){}
#endif

// define project id if not defined by headers or project
#ifndef PROJECT_ID
#define PROJECT_ID (0)
#endif // PROJECT_ID

// NOTE: the first + 1 is just to keep the header size even (1 + 5) to prevent
// unaligned access errors when putting results into the buffer as int16 values after the header.
// the first byte of the buffer is not used or sent.
uint8_t ResultSendBuffer[1 + 5 + (CUSTOMMEAS_NUM_MEAS * CUSTOMMEAS_NUM_RESULTS_PER_MEAS * CUSTOMMEAS_NUM_BYTES_PER_RESULT)];


// allocated in ProjectConfig.c
extern ExtAccess_MeasInterface_ProcessInfo_t ExtAccess_MeasInterface_CustomMeas_ProcessInfo;

// local functions declarations

/**
 * @fn static void CustomMeas_ProcessMeas(void* callbackContext, MeasEngineDescriptor_Olympus_t descriptor, Olympus_MeasurementResult_t *resultData, bool *repeatDescriptor);
 *
 * @brief Custom meas process meas
 *
 * @param [in] callbackContext  If non-null, context for the callback.
 * @param [in] descriptor	    The descriptor.
 * @param [in] resultData	    If non-null, information describing the result.
 * @param [in] repeatDescriptor If non-null, true to repeat descriptor.
 */
static void CustomMeas_ProcessMeas(void* callbackContext,
	MeasEngineDescriptor_Olympus_t descriptor,
	Olympus_MeasurementResult_t *resultData,
	bool *repeatDescriptor);

/**
 * @fn static void CustomMeas_ProcessNoiseGroup( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
 *
 * @brief Custom meas process noise group
 *
 * @param [in,out] pCustomMeasTaskInfo If non-null, information describing the custom meas task.
 */
static void CustomMeas_ProcessNoiseGroup( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

/**
 * @fn static void CustomMeas_ProcessStandardGroups( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );
 *
 * @brief Custom meas process standard groups
 *
 * @param [in,out] pCustomMeasTaskInfo If non-null, information describing the custom meas task.
 */
static void CustomMeas_ProcessStandardGroups( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

/**
 * @fn static void CustomMeas_SendResults( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );
 *
 * @brief Custom meas send results
 *
 * @param [in,out] pCustomMeasTaskInfo If non-null, information describing the custom meas task.
 */
static void CustomMeas_SendResults( CustomMeasTaskInfo_t* pCustomMeasTaskInfo );

/**
 * @fn static CRQ_PersistStatus_t CustomMeas_PersistState(void);
 *
 * @brief Custom meas persist state
 *
 * @return A CRQ_PersistStatus_t.
 */
static CRQ_PersistStatus_t CustomMeas_PersistState(void);

/**
 * @fn static CRQ_PersistStatus_t CustomMeas_ResetState(void);
 *
 * @brief Custom meas reset state
 *
 * @return A CRQ_PersistStatus_t.
 */
static CRQ_PersistStatus_t CustomMeas_ResetState( void );

/**
 * @fn static bool CustomMeas_RestoreState(CustomMeasTaskInfo_t* pCustomMeasTaskInfo);
 *
 * @brief Custom meas restore state
 *
 * @param [in,out] pCustomMeasTaskInfo If non-null, information describing the custom meas task.
 *
 * @return True if it succeeds, false if it fails.
 */
static bool CustomMeas_RestoreState(CustomMeasTaskInfo_t* pCustomMeasTaskInfo);

/**
 * @fn static void CustomMeas_LoadMeasFromCustomMeas(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, size_t measIndex);
 *
 * @brief Custom meas load meas from custom meas
 *
 * @param [in,out] pCustomMeasTaskInfo If non-null, information describing the custom meas task.
 * @param 		   measIndex		   Zero-based index of the meas.
 */
static void CustomMeas_LoadMeasFromCustomMeas(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, size_t measIndex);

// function definitions

void CustomMeas_Init( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{
    pCustomMeasTaskInfo->CustomMeasState = CustomMeasState_Idle;

    pCustomMeasTaskInfo->pMeasEngineSet->measCallback = CustomMeas_ProcessMeas;
    pCustomMeasTaskInfo->pMeasEngineSet->callbackContext = (void*)pCustomMeasTaskInfo;

    // propagate WFStart addresses from const table to current task info
    pCustomMeasTaskInfo->pWFandFilterData->Register_WF_Start =
    		(CustomMeas_WFStartAddressTable[0] << 0) |
			(CustomMeas_WFStartAddressTable[1] << 8) |
			(CustomMeas_WFStartAddressTable[2] << 16) |
			(CustomMeas_WFStartAddressTable[3] << 24);

    pCustomMeasTaskInfo->frameTimeStampActive = false;
}

void CustomMeas_Restore( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{
    bool restored = CustomMeas_RestoreState(pCustomMeasTaskInfo);

	if(restored)
		pCustomMeasTaskInfo->pCustomMeasConfig->Restore = CUSTOMMEAS_PERSIST_RESTORE_SUCCESS;
	else
		pCustomMeasTaskInfo->pCustomMeasConfig->Restore =  CUSTOMMEAS_PERSIST_RESTORE_FAIL;

    pCustomMeasTaskInfo->pCustomMeasConfig->Enable = pCustomMeasTaskInfo->pCustomMeasConfig->POR_Enable;

	for(uint32_t i = 0; i < CUSTOMMEAS_NUM_GROUP_INFO_SLOTS; ++i)
	{
		pCustomMeasTaskInfo->pGroupInfoArray[i].CalConfig &= (uint8_t)~GROUP_CALCONFIG_FORCECAL;
	}

	if(!restored)
	{
		// If there is no valid persisted state, take a fresh comp on startup.
		for(uint32_t i = 0; i < CUSTOMMEAS_NUM_GROUP_INFO_SLOTS; ++i)
		{
			pCustomMeasTaskInfo->pGroupInfoArray[i].CalConfig |= GROUP_CALCONFIG_FORCECAL;
		}
	}
}

void CustomMeas_TaskProcess( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{
	// if a frame is done
	if(CustomMeas_IsFrameComplete(pCustomMeasTaskInfo))
	{
		// power down adc
		AfePwrMgmt_SetPower_Olympus( NULL, AfePwrMgmtStatus_LowPower );

		// turn on pullups on our JTAG/electrode pins
		//GPIOs_JTAGElec_SetPullups(true);
		//GPIOs_GPIOElec_SetPullups(true);

		// process frame
		CustomMeas_ProcessFrame(pCustomMeasTaskInfo);
	}

	// if CustomMeas is in idle mode
	if(CustomMeas_IsIdle(pCustomMeasTaskInfo))
	{
		// check for persist reset operation
		if(pCustomMeasTaskInfo->pCustomMeasConfig->Persist == CUSTOMMEAS_PERSIST_RESET_CMD)
		{
			uint32_t interruptStatus = Platform_DisableInterrupts();
			switch(CustomMeas_ResetState())
			{
				case CRQ_PersistOK:
					pCustomMeasTaskInfo->pCustomMeasConfig->Persist = CUSTOMMEAS_PERSIST_RESTORE_SUCCESS;
					break;

				// otherwise error
				default:
					pCustomMeasTaskInfo->pCustomMeasConfig->Persist = CUSTOMMEAS_PERSIST_RESTORE_FAIL;
			}
			Platform_EnableInterrupts(interruptStatus);
		}
		// check for persist operation
		else if(pCustomMeasTaskInfo->pCustomMeasConfig->Persist == CUSTOMMEAS_PERSIST_CMD)
		{
			uint32_t interruptStatus = Platform_DisableInterrupts();

			pCustomMeasTaskInfo->pCustomMeasConfig->Persist = 0;
			pCustomMeasTaskInfo->pCustomMeasConfig->Restore = 0;

			// save off enabled state as we don't want to persist it.
			uint8_t savedEnable = pCustomMeasTaskInfo->pCustomMeasConfig->Enable;
			pCustomMeasTaskInfo->pCustomMeasConfig->Enable = 0;

			switch(CustomMeas_PersistState())
			{
				case CRQ_PersistOK:
					pCustomMeasTaskInfo->pCustomMeasConfig->Persist = CUSTOMMEAS_PERSIST_RESTORE_SUCCESS;
					break;

				// otherwise error
				default:
					pCustomMeasTaskInfo->pCustomMeasConfig->Persist = CUSTOMMEAS_PERSIST_RESTORE_FAIL;
			}

			// restore enabled state
			pCustomMeasTaskInfo->pCustomMeasConfig->Enable = savedEnable;

			Platform_EnableInterrupts(interruptStatus);
		}

		// check for restore operation
		if(pCustomMeasTaskInfo->pCustomMeasConfig->Restore == CUSTOMMEAS_RESTORE_CMD)
		{
			//pCustomMeasTaskInfo->pCustomMeasConfig->Persist = 0;
			//pCustomMeasTaskInfo->pCustomMeasConfig->Restore = 0;
			//pCustomMeasTaskInfo->pCustomMeasConfig->Enable = 0;

			// try restore operation, set result status
			if(CustomMeas_RestoreState(pCustomMeasTaskInfo))
			{
				pCustomMeasTaskInfo->pCustomMeasConfig->Restore = CUSTOMMEAS_PERSIST_RESTORE_SUCCESS;

			}
			else
			{
				pCustomMeasTaskInfo->pCustomMeasConfig->Restore =  CUSTOMMEAS_PERSIST_RESTORE_FAIL;
			}
		}

		// if task enabled
		if (pCustomMeasTaskInfo->pCustomMeasConfig->Enable != 0)
		{
			// if this is the first frame since being enabled
			if(!pCustomMeasTaskInfo->frameTimeStampActive)
			{
				PowerManager_CantSuspend();
				// capture the initial frameTimeStamp
				pCustomMeasTaskInfo->frameTimeStampActive = true;
				pCustomMeasTaskInfo->frameTimeStamp = Cirque_GetTimestampUs();
				CustomMeas_StartFrame(pCustomMeasTaskInfo);

				if(ExtAccess_CustomMeasGetWritten(ExtAccess_MeasInterface_CustomMeas_ProcessInfo.pInterfaceProcessorInfo))
				{
					UpsetRecovery_SetChecksum(UpsetRecovery_GenChecksum());
				}
			}
			else // >= 2nd frame since being enabled
			{
				// get target frame time in µs
				uint32_t usFrameTime = (uint32_t)pCustomMeasTaskInfo->pCustomMeasConfig->msFrameTime * 1000;

				// get current timestamp
				uint32_t timeStamp = Cirque_GetTimestampUs();
				uint32_t timeStampDiff;

				// calculate time stamp difference between current and last timestamp (handle rollover if necessary)
				if(timeStamp >= pCustomMeasTaskInfo->frameTimeStamp)
					timeStampDiff = timeStamp - pCustomMeasTaskInfo->frameTimeStamp;
				else
					timeStampDiff = UINT32_MAX - (pCustomMeasTaskInfo->frameTimeStamp - timeStamp);

				// if time stamp difference >= target frame time, start a frame
				if(timeStampDiff >= usFrameTime)
				{
					CustomMeas_StartFrame(pCustomMeasTaskInfo);
					PowerManager_CantSuspend();

					if(ExtAccess_CustomMeasGetWritten(ExtAccess_MeasInterface_CustomMeas_ProcessInfo.pInterfaceProcessorInfo))
					{
						UpsetRecovery_SetChecksum(UpsetRecovery_GenChecksum());
					}

					if(usFrameTime > 0)
					{
						while(timeStampDiff >= usFrameTime)
						{
							timeStampDiff -= usFrameTime;
						}
					}

					pCustomMeasTaskInfo->frameTimeStamp = timeStamp - timeStampDiff;
				}
				else // not time for new frame yet, sleep until target time
				{
					if(pCustomMeasTaskInfo->pCustomMeasConfig->LowPowerMode == 0
						|| Cirque_HostDataReadyApi->IsSet())
					{
						// if power manager trying to sleep do SleepUntil(0) to force idle sleep else
						// call CantSleep to force idle sleep
						if(PowerManager_GetState() == PowerState_ToSuspendLowPower)
							PowerManager_SuspendLowPowerUntil(0);
						else
							PowerManager_CantSuspend();

						//GPIO_DEBUG_PIN_TOGGLE(3, 8 * 2)
					}
					else
					{
						// only switch to low power timer if wait time is >= min time it takes to
						// clock switch, ect (defined as LOW_POWER_0_US_OFFSET)
						if(usFrameTime - timeStampDiff < LOW_POWER_0_US_OFFSET)
						{
							PowerManager_CantSuspend();

							//GPIO_DEBUG_PIN_TOGGLE(3, 3 * 2)
						}
						else
						{
							PowerManager_SuspendLowPowerUntil(usFrameTime - timeStampDiff - LOW_POWER_0_US_OFFSET + timeStamp);
						}
					}
				}
			}
		}
		else
		{
			// not enabled, powerdown if we haven't already
			if(pCustomMeasTaskInfo->frameTimeStampActive)
			{
				pCustomMeasTaskInfo->frameTimeStampActive = false;
				// power down adc
				AfePwrMgmt_SetPower_Olympus( NULL, AfePwrMgmtStatus_LowPower );
				// turn on pullups on our JTAG/electrode pins
				//GPIOs_JTAGElec_SetPullups(true);
				//GPIOs_GPIOElec_SetPullups(true);
				//PowerManager_SuspendLowPowerUntil(5000);
			}
		}
	}
	else
	{
		PowerManager_CantSuspend();
	}
}

bool CustomMeas_StartFrame( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{
    if(pCustomMeasTaskInfo->CustomMeasState != CustomMeasState_Idle)
    {
        return( false );
    }

    // find the first enabled measurement (if there is one)
    uint32_t measIndex;
	for(measIndex = 0; measIndex < CUSTOMMEAS_NUM_MEAS; ++measIndex)
	{
		if((pCustomMeasTaskInfo->pCustomMeasInfoArray[measIndex].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
			break;
	}

	// just bail if there are no enabled measurements
	if(measIndex >= CUSTOMMEAS_NUM_MEAS)
	{
		return( false );
	}

	// at least one measuerment, power up AFE now (lets the AFE powerup while we build the meas data)
    AfePwrMgmt_SetPower_Olympus( NULL, AfePwrMgmtStatus_Ready );
    // turn off pullups on our JTAG/electrode pins
    //GPIOs_JTAGElec_SetPullups(false);
    //GPIOs_GPIOElec_SetPullups(false);

    GPIO_DEBUG_PIN_HIGH(6)

    // setup the task info for the first measurement
    pCustomMeasTaskInfo->PatternIndex = measIndex;
    pCustomMeasTaskInfo->PatternNoiseMode = NOISEMODE_ORIGINAL_FREQ_INDEX;
    pCustomMeasTaskInfo->ResultIndex = measIndex;
    pCustomMeasTaskInfo->ResultNoiseMode = NOISEMODE_ORIGINAL_FREQ_INDEX;
    pCustomMeasTaskInfo->CustomMeasState = CustomMeasState_Active;

	// decode custom meas
	CustomMeas_LoadMeasFromCustomMeas(pCustomMeasTaskInfo, measIndex);

	// disable AFE interrupt
	AFE_INTERRUPT_DISABLE()

	MeasEngine_Olympus_SetupFilterAndWaveformConfig(pCustomMeasTaskInfo->pWFandFilterData);
	StartMeasSet_Olympus(pCustomMeasTaskInfo->pMeasEngine, pCustomMeasTaskInfo->pMeasEngineSet);

	// pipeline the same meas at it's alternate freq index is valid
	if(pCustomMeasTaskInfo->pNoiseConfigArray[measIndex].AltFreqIndex >= 0)
	{
		// set noise mode to alternate
		//pNoiseInfo->NoiseMode = NOISEMODE_ALTERNATE_FREQ_INDEX;
		pCustomMeasTaskInfo->PatternNoiseMode = NOISEMODE_ALTERNATE_FREQ_INDEX;
	}
	else
	{
		// find the next enabled measurement (if there is one)
		for(++measIndex; measIndex < CUSTOMMEAS_NUM_MEAS; ++measIndex)
		{
			if((pCustomMeasTaskInfo->pCustomMeasInfoArray[measIndex].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
				break;
		}
	}

	// if there is an alt measurement or another enabled measurement, load it in the pipline
	if(measIndex < CUSTOMMEAS_NUM_MEAS)
	{
		CustomMeas_LoadMeasFromCustomMeas(pCustomMeasTaskInfo, measIndex);
	}

	// update pattern index always (needed so next ProcessMeas call knows where we are)
	pCustomMeasTaskInfo->PatternIndex = measIndex;

	// enable AFE interrupt
	AFE_INTERRUPT_ENABLE()

	GPIO_DEBUG_PIN_LOW(6)

    return( true );
}

bool CustomMeas_IsFrameComplete( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{
    return( (pCustomMeasTaskInfo->CustomMeasState == CustomMeasState_FrameComplete) ? true : false );
}

bool CustomMeas_IsIdle( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{
    return( (pCustomMeasTaskInfo->CustomMeasState == CustomMeasState_Idle) ? true : false );
}

void CustomMeas_ProcessFrame( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{
	CustomMeas_ProcessTransientSuppression( pCustomMeasTaskInfo );

#ifdef ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA
	CustomMeas_TransientSuppressionPreProcessDebug( pCustomMeasTaskInfo );
#endif

	CustomMeas_ProcessNoiseGroup( pCustomMeasTaskInfo );
	CustomMeas_ProcessStandardGroups( pCustomMeasTaskInfo );
	CustomMeas_SendResults( pCustomMeasTaskInfo );

#ifdef ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA
	CustomMeas_TransientSuppressionPostProcessDebug( pCustomMeasTaskInfo );
#endif

	// call end of frame callback if set
	if(pCustomMeasTaskInfo->pEndOfFrameCallback != NULL)
	{
		pCustomMeasTaskInfo->pEndOfFrameCallback(pCustomMeasTaskInfo);
	}
}

static void CustomMeas_ProcessMeas(void* callbackContext,
	MeasEngineDescriptor_Olympus_t descriptor,
	Olympus_MeasurementResult_t *resultData,
	bool *repeatDescriptor)
{

	GPIO_DEBUG_PIN_HIGH(6)

	CustomMeasTaskInfo_t* pCustomMeasTaskInfo = (CustomMeasTaskInfo_t*)callbackContext;

	// save results in primary or alternate array based on noise mode
	if(pCustomMeasTaskInfo->ResultNoiseMode == NOISEMODE_ORIGINAL_FREQ_INDEX)
	{
		memcpy(pCustomMeasTaskInfo->pResultsArray[pCustomMeasTaskInfo->ResultIndex].result,
				resultData->result, pCustomMeasTaskInfo->NumResultsPerMeas * 2 );
	}
	else // NoiseMode == NOISEMODE_ALTERNATE_FREQ_INDEX
	{
		memcpy(pCustomMeasTaskInfo->pAltFreqResultsArray[pCustomMeasTaskInfo->ResultIndex].result,
					resultData->result, pCustomMeasTaskInfo->NumResultsPerMeas * 2 );
	}

	// if our state went idle
	if (pCustomMeasTaskInfo->CustomMeasState == CustomMeasState_Idle)
	{
		// power down adc
		AfePwrMgmt_SetPower_Olympus( NULL, AfePwrMgmtStatus_LowPower );
		// turn on pullups on our JTAG/electrode pins
		//GPIOs_JTAGElec_SetPullups(true);
		//GPIOs_GPIOElec_SetPullups(true);
		return;
	}

	// finish or start next enabled measurement (if there is one)
	if (pCustomMeasTaskInfo->PatternIndex >= CUSTOMMEAS_NUM_MEAS)
	{
		pCustomMeasTaskInfo->CustomMeasState = CustomMeasState_FrameComplete;
	}
	else
	{
		// update result index
		pCustomMeasTaskInfo->ResultIndex = pCustomMeasTaskInfo->PatternIndex;
		pCustomMeasTaskInfo->ResultNoiseMode = pCustomMeasTaskInfo->PatternNoiseMode;

		// setup and start next measurement
		MeasEngine_Olympus_SetupFilterAndWaveformConfig( pCustomMeasTaskInfo->pWFandFilterData );
		StartMeasSet_Olympus(pCustomMeasTaskInfo->pMeasEngine, pCustomMeasTaskInfo->pMeasEngineSet);

		// determine if we need to make an alt measurement on this meas index or look for a new meas index
		uint32_t measIndex = pCustomMeasTaskInfo->PatternIndex;

		if(pCustomMeasTaskInfo->PatternNoiseMode == NOISEMODE_ORIGINAL_FREQ_INDEX &&
		   pCustomMeasTaskInfo->pNoiseConfigArray[measIndex].AltFreqIndex >= 0)
		{
			// set noise mode to alternate
			pCustomMeasTaskInfo->PatternNoiseMode = NOISEMODE_ALTERNATE_FREQ_INDEX;
		}
		else
		{
			pCustomMeasTaskInfo->PatternNoiseMode = NOISEMODE_ORIGINAL_FREQ_INDEX;

			// find the next enabled measurement (if there is one)
			for(++measIndex; measIndex < CUSTOMMEAS_NUM_MEAS; ++measIndex)
			{
				if((pCustomMeasTaskInfo->pCustomMeasInfoArray[measIndex].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
					break;
			}
		}

		// update pattern index always (needed so next ProcessMeas call knows where we are)
		pCustomMeasTaskInfo->PatternIndex = measIndex;

		// if there is another enabled measurement, load it in the pipline
		if(measIndex < CUSTOMMEAS_NUM_MEAS)
		{
			CustomMeas_LoadMeasFromCustomMeas(pCustomMeasTaskInfo, measIndex);
		}

	}

	GPIO_DEBUG_PIN_LOW(6)
}

static void CustomMeas_ProcessNoiseGroup( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{
	// grab copies of group CalConfigs in case they are changed mid-processing
	uint8_t CalConfigCopies[CUSTOMMEAS_NUM_GROUP_INFO_SLOTS];

	for(uint32_t i = 0; i < CUSTOMMEAS_NUM_GROUP_INFO_SLOTS; ++i)
	{
		CalConfigCopies[i] = pCustomMeasTaskInfo->pGroupInfoArray[i].CalConfig;
	}

	// process snapshot comp
	for(uint32_t i = 0; i < CUSTOMMEAS_NUM_MEAS; ++i)
	{
		// if the measurement is enabled
		if((pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
		{
			// get the group id for the measurement
			uint8_t groupId = (pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_GROUPID_MASK) < CUSTOMMEAS_NUM_GROUP_INFO_SLOTS ?
					(pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_GROUPID_MASK) : CUSTOMMEAS_NUM_GROUP_INFO_SLOTS - 1;

			// only processing noise measurements (group CUSTOMMEAS_NOISE_MEAS_GROUP_ID)
			if(groupId == CUSTOMMEAS_NOISE_MEAS_GROUP_ID)
			{
				// if calibration enabled for the group
				if((CalConfigCopies[groupId] & GROUP_CALCONFIG_ENABLECAL) != 0)
				{
					// if calibration type is snapshot
					if((CalConfigCopies[groupId] & GROUP_CALCONFIG_TYPE_MASK) == GROUP_CALCONFIG_TYPE_SNAPSHOT)
					{
						// if capture comp flagged
						if((CalConfigCopies[groupId] & GROUP_CALCONFIG_FORCECAL) != 0)
						{
							// capture current results as new calibration
							for(uint32_t k = 0; k < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++k)
							{
								// dont process results on glitch detection channel
								if(k == pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel) continue;
			
								pCustomMeasTaskInfo->pCalibrationArray[i].result[k] =
									pCustomMeasTaskInfo->pResultsArray[i].result[k];
							}
						}

						// apply current calibration to results
						int32_t val;
						for(uint32_t k = 0; k < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++k)
						{
							// dont process results on glitch detection channel
							if(k == pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel) continue;
								
							val = (int32_t)pCustomMeasTaskInfo->pResultsArray[i].result[k] -
									(int32_t)pCustomMeasTaskInfo->pCalibrationArray[i].result[k];

							val = val > INT16_MIN ? val : INT16_MIN;
							val = val < INT16_MAX ? val : INT16_MAX;

							pCustomMeasTaskInfo->pResultsArray[i].result[k] = (int16_t)val;
						}
					}
				}
			}
		}
	}

	//process background comp
	uint32_t groupId = CUSTOMMEAS_NOISE_MEAS_GROUP_ID;

	// if calibration is enabled for the group
	if((CalConfigCopies[groupId] & GROUP_CALCONFIG_ENABLECAL) != 0)
	{
		// if calibration type is background
		if((CalConfigCopies[groupId] & GROUP_CALCONFIG_TYPE_MASK) == GROUP_CALCONFIG_TYPE_BACKGROUND)
		{
			// force calibration if flagged
			if((CalConfigCopies[groupId] & GROUP_CALCONFIG_FORCECAL) != 0)
			{
				Comp_ForceComp(pCustomMeasTaskInfo, groupId);
			}

			Comp_Process(pCustomMeasTaskInfo, groupId);
		}
	}

	// clear capture comp flag if it was set for group
	if((CalConfigCopies[groupId] & GROUP_CALCONFIG_FORCECAL) != 0)
	{
		pCustomMeasTaskInfo->pGroupInfoArray[groupId].CalConfig &= ~GROUP_CALCONFIG_FORCECAL;
	}

	// update the channel noise array
	for(uint32_t i = 0; i < CUSTOMMEAS_NUM_MEAS; ++i)
	{
		// if the measurement is enabled
		if((pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
		{
			// get the group id for the measurement
			uint8_t groupId = (pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_GROUPID_MASK) < CUSTOMMEAS_NUM_GROUP_INFO_SLOTS ?
					(pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_GROUPID_MASK) : CUSTOMMEAS_NUM_GROUP_INFO_SLOTS - 1;

			// if group ID is CUSTOMMEAS_NOISE_MEAS_GROUP_ID
			if(groupId == CUSTOMMEAS_NOISE_MEAS_GROUP_ID)
			{
				// update the channel noise array slot with the noise sum
				uint8_t noiseChannel = pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ToggleFrequency;

				// !!! bounds check noiseChannel as host can set value larger than array.  <--------------------------------------
				if(noiseChannel < CUSTOMMEAS_NUM_RESULT_SLOTS)
				{
					// sum the absolute of all the results
					uint32_t resultSum = 0;
					for(uint32_t k = 0; k < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++k)
					{
						// dont process results on glitch detection channel
						if(k == pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel) continue;

						resultSum += Abs32(pCustomMeasTaskInfo->pResultsArray[i].result[k]);
					}
					pCustomMeasTaskInfo->pChannelNoiseArray[noiseChannel] = resultSum;
				}
			}
		}
	}
}

static void CustomMeas_ProcessMeasNoise( CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint32_t measIndex)
{
	measIndex = (measIndex < CUSTOMMEAS_NUM_MEAS) ? measIndex : CUSTOMMEAS_NUM_MEAS - 1;
	CustomMeasInfo_t* pCustomMeasInfo = &pCustomMeasTaskInfo->pCustomMeasInfoArray[measIndex];
	CustomMeasNoiseConfig_t* pNoiseConfig = &pCustomMeasTaskInfo->pNoiseConfigArray[measIndex];
	CustomMeasNoiseData_t* pNoiseData = &pCustomMeasTaskInfo->pNoiseDataArray[measIndex];

    // determine the noise state
    if (pCustomMeasTaskInfo->pChannelNoiseArray[pCustomMeasInfo->ToggleFrequency] < pNoiseConfig->NoiseThreshold) //clean
    {
        if (pCustomMeasTaskInfo->pChannelNoiseArray[pNoiseConfig->AltFreqIndex] < pNoiseConfig->NoiseThreshold) //clean/clean
        {
            // deglitch by requiring multiple consecutive clean/clean frames
            // before state can transition to NoiseStates.Clean_Clean
        	pNoiseData->CleanCleanCount++;

        	if (pNoiseData->CleanCleanCount >= pNoiseConfig->CleanCleanCountThreshold)
            {
        		pNoiseData->CleanCleanCount = pNoiseConfig->CleanCleanCountThreshold;
        		pNoiseData->NoiseState = NOISESTATE_CLEAN_CLEAN;
            }
            else
            {
            	pNoiseData->NoiseState = pNoiseData->LastNoiseState;
            }
        }
        else // clean/noisy
        {
        	pNoiseData->CleanCleanCount = 0;
        	pNoiseData->NoiseState = NOISESTATE_CLEAN_NOISY;
        }
    }
    else // noisy
    {
    	pNoiseData->CleanCleanCount = 0;

    	if (pCustomMeasTaskInfo->pChannelNoiseArray[pNoiseConfig->AltFreqIndex] < pNoiseConfig->NoiseThreshold) // noisy/clean
        {
    		pNoiseData->NoiseState = NOISESTATE_NOISY_CLEAN;
        }
        else // noisy/noisy
        {
        	pNoiseData->NoiseState = NOISESTATE_NOISY_NOISY;
        }
    }

    // process based on noise state
    switch (pNoiseData->NoiseState)
    {
        case NOISESTATE_CLEAN_CLEAN:
            {
                // integrate raw offset at specified weighting
            	for(uint32_t k = 0; k < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++k)
				{
					// dont process results on glitch detection channel of this measurment
					if(k == pCustomMeasTaskInfo->pTransientSuppressionInfoArray[measIndex].ADCChannel) continue;
					
					// get a pointer to alternate frequency offset for result k of meas measIndex
            		int16_t* pCurrentAltOffset = &pCustomMeasTaskInfo->pAltFreqOffsetArray[measIndex].result[k];

            		// if it's 0, set it to the current difference
            		if(*pCurrentAltOffset == 0)
            			*pCurrentAltOffset = (pCustomMeasTaskInfo->pResultsArray[measIndex].result[k] - pCustomMeasTaskInfo->pAltFreqResultsArray[measIndex].result[k]);

            		// clamp filter weight from 1 to 255
            		uint8_t filterWeight = pNoiseConfig->AltAdjustmentFilterWeight == 0 ? 1 : pNoiseConfig->AltAdjustmentFilterWeight;

            		// calculate new offset as weighted average of one part current difference and filterWeight - 1 parts previous difference
            		int32_t newAltOffset = ((pCustomMeasTaskInfo->pResultsArray[measIndex].result[k] - pCustomMeasTaskInfo->pAltFreqResultsArray[measIndex].result[k]) +
						(*pCurrentAltOffset * (filterWeight - 1))) / filterWeight;

					// clip change to MaxAltOffsetChangePerFrame (in both directions)
					if (newAltOffset - *pCurrentAltOffset > pNoiseConfig->MaxAltAdjustmentPerFrame)
						*pCurrentAltOffset = (short)(*pCurrentAltOffset + pNoiseConfig->MaxAltAdjustmentPerFrame);
					else if (newAltOffset - *pCurrentAltOffset < -pNoiseConfig->MaxAltAdjustmentPerFrame)
						*pCurrentAltOffset = (short)(*pCurrentAltOffset - pNoiseConfig->MaxAltAdjustmentPerFrame);
					else
						*pCurrentAltOffset = newAltOffset;

					// calculate our output result as 50:50 average of frequency results (including alt frequency's offset)
					int32_t endResult = (pCustomMeasTaskInfo->pResultsArray[measIndex].result[k] +
										pCustomMeasTaskInfo->pAltFreqResultsArray[measIndex].result[k] +
										*pCurrentAltOffset) / 2;

					// put the result were going to use into the primary result array
					pCustomMeasTaskInfo->pResultsArray[measIndex].result[k] = endResult;
				}
				break;
			}

        case NOISESTATE_CLEAN_NOISY:
            {
                // don't integrate to AltOffset
                // use the primary results already in the primary result array
                break;
            }

        case NOISESTATE_NOISY_CLEAN:
            {
                // don't integrate to AltOffset
                // use the alt results + alt offsets, move them to primary result array
            	for(uint32_t k = 0; k < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++k)
            	{
					// dont process results on glitch detection channel
					if(k == pCustomMeasTaskInfo->pTransientSuppressionInfoArray[measIndex].ADCChannel) continue;
					
            		// calculate our output result as alt freq result plus it's offset
					int32_t endResult = pCustomMeasTaskInfo->pAltFreqResultsArray[measIndex].result[k] +
										pCustomMeasTaskInfo->pAltFreqOffsetArray[measIndex].result[k];

					// put the result were going to use into the primary result array
					pCustomMeasTaskInfo->pResultsArray[measIndex].result[k] = endResult;

            	}
                break;
            }

        case NOISESTATE_NOISY_NOISY:
            {
                // don't integrate to AltOffset
            	// calculate our output result as 50:50 average of frequency results (including alt frequency's offset)
				for(uint32_t k = 0; k < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++k)
				{
					// dont process results on glitch detection channel
					if(k == pCustomMeasTaskInfo->pTransientSuppressionInfoArray[measIndex].ADCChannel) continue;
								
					int32_t endResult = (pCustomMeasTaskInfo->pResultsArray[measIndex].result[k] +
										pCustomMeasTaskInfo->pAltFreqResultsArray[measIndex].result[k] +
										pCustomMeasTaskInfo->pAltFreqOffsetArray[measIndex].result[k]) / 2;

					// put the result were going to use into the primary result array
					pCustomMeasTaskInfo->pResultsArray[measIndex].result[k] = endResult;
            	}
                break;
            }

    }

    // save state
    pNoiseData->LastNoiseState = pNoiseData->NoiseState;

}

static void CustomMeas_ProcessStandardGroups( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{
	// grab copies of group CalConfigs in case they are changed mid-processing
	uint8_t CalConfigCopies[CUSTOMMEAS_NUM_GROUP_INFO_SLOTS];

	for(uint32_t i = 0; i < CUSTOMMEAS_NUM_GROUP_INFO_SLOTS; ++i)
	{
		CalConfigCopies[i] = pCustomMeasTaskInfo->pGroupInfoArray[i].CalConfig;
	}

	// reset noise data on Forcecomp events
	for(uint32_t i = 0; i < CUSTOMMEAS_NUM_MEAS; ++i)
	{
		// if the measurement is enabled
		if((pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
		{
			// get the group id for the measurement
			uint8_t groupId = (pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_GROUPID_MASK) < CUSTOMMEAS_NUM_GROUP_INFO_SLOTS ?
					(pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_GROUPID_MASK) : CUSTOMMEAS_NUM_GROUP_INFO_SLOTS - 1;

			// if capture comp flagged
			if((CalConfigCopies[groupId] & GROUP_CALCONFIG_FORCECAL) != 0)
			{
				for(uint32_t k = 0; k < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++k)
				{
					// dont process results on glitch detection channel
					if(k == pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel) continue;
	
					pCustomMeasTaskInfo->pAltFreqOffsetArray[i].result[k] = 0;
				}
			}
		}
	}

	// process measurements for noise and snapshot comp
	for(uint32_t i = 0; i < CUSTOMMEAS_NUM_MEAS; ++i)
	{
		// if the measurement is enabled
		if((pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
		{
			// get the group id for the measurement
			uint8_t groupId = (pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_GROUPID_MASK) < CUSTOMMEAS_NUM_GROUP_INFO_SLOTS ?
					(pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_GROUPID_MASK) : CUSTOMMEAS_NUM_GROUP_INFO_SLOTS - 1;

			// do processing on non-noise (group CUSTOMMEAS_NOISE_MEAS_GROUP_ID) measurements
			if(groupId != CUSTOMMEAS_NOISE_MEAS_GROUP_ID)
			{
				// do per meas noise avoidance processing (if enabled for this measurement)
				if(pCustomMeasTaskInfo->pNoiseConfigArray[i].AltFreqIndex >= 0)
				{
					CustomMeas_ProcessMeasNoise(pCustomMeasTaskInfo, i);
				}

				// if calibration enabled for the group
				if((CalConfigCopies[groupId] & GROUP_CALCONFIG_ENABLECAL) != 0)
				{
					// if calibration type is snapshot
					if((CalConfigCopies[groupId] & GROUP_CALCONFIG_TYPE_MASK) == GROUP_CALCONFIG_TYPE_SNAPSHOT)
					{
						// if capture comp flagged
						if((CalConfigCopies[groupId] & GROUP_CALCONFIG_FORCECAL) != 0)
						{
							// capture current results as new calibration
							for(uint32_t k = 0; k < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++k)
							{
								// dont process results on glitch detection channel
								if(k == pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel) continue;
								
								pCustomMeasTaskInfo->pCalibrationArray[i].result[k] =
									pCustomMeasTaskInfo->pResultsArray[i].result[k];
							}
						}

						// apply current calibration to results
						int32_t val;
						for(uint32_t k = 0; k < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++k)
						{
							// dont process results on glitch detection channel
							if(k == pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel) continue;
								
							val = (int32_t)pCustomMeasTaskInfo->pResultsArray[i].result[k] -
									(int32_t)pCustomMeasTaskInfo->pCalibrationArray[i].result[k];

							val = val > INT16_MIN ? val : INT16_MIN;
							val = val < INT16_MAX ? val : INT16_MAX;

							pCustomMeasTaskInfo->pResultsArray[i].result[k] = (int16_t)val;
						}
					}
				}
			}
		}
	}

	// loop through groups
	for(uint32_t groupId = 0; groupId < CUSTOMMEAS_NUM_GROUP_INFO_SLOTS; ++groupId)
	{
		// only do processing on non-noise (group CUSTOMMEAS_NOISE_MEAS_GROUP_ID) measurements
		if(groupId != CUSTOMMEAS_NOISE_MEAS_GROUP_ID)
		{
			// if calibration is enabled for the group
			if((CalConfigCopies[groupId] & GROUP_CALCONFIG_ENABLECAL) != 0)
			{
				// if calibration type is background
				if((CalConfigCopies[groupId] & GROUP_CALCONFIG_TYPE_MASK) == GROUP_CALCONFIG_TYPE_BACKGROUND)
				{
					// force calibration if flagged
					if((CalConfigCopies[groupId] & GROUP_CALCONFIG_FORCECAL) != 0)
					{
						Comp_ForceComp(pCustomMeasTaskInfo, groupId);
					}

					Comp_Process(pCustomMeasTaskInfo, groupId);
				}
			}
		}
	}

	// clear processed group one-shots
	for(uint32_t groupId = 0; groupId < CUSTOMMEAS_NUM_GROUP_INFO_SLOTS; ++groupId)
	{
		// only do processing on non-noise (group CUSTOMMEAS_NOISE_MEAS_GROUP_ID) measurements
		if(groupId != CUSTOMMEAS_NOISE_MEAS_GROUP_ID)
		{
			// clear capture comp flag if it was set for group
			if((CalConfigCopies[groupId] & GROUP_CALCONFIG_FORCECAL) != 0)
			{
				pCustomMeasTaskInfo->pGroupInfoArray[groupId].CalConfig &= ~GROUP_CALCONFIG_FORCECAL;
			}
		}
	}
}

static void CustomMeas_SendResults( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{

	GPIO_DEBUG_PIN_HIGH(6)
	GPIO_DEBUG_PIN_HIGH(2)

	pCustomMeasTaskInfo->CustomMeasState = CustomMeasState_Idle;

	// add I2CHID header
	// ResultSendBuffer[0] is not used
	ResultSendBuffer[1] = CUSTOMMEAS_I2C_INPUT_REPORT_LENGTH & 0xFF;
	ResultSendBuffer[2] = (CUSTOMMEAS_I2C_INPUT_REPORT_LENGTH >> 8) & 0xFF;
	ResultSendBuffer[3] = HID_Rep_ID_CustomMeas;

	// add results
	int16_t* pResultBuffer = (int16_t*)&ResultSendBuffer[6];
	uint16_t resultIndex = 0;

	for(uint32_t m = 0; m < CUSTOMMEAS_NUM_MEAS; ++m)
	{
		// if meas enabled
		if((pCustomMeasTaskInfo->pCustomMeasInfoArray[m].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
		{
			// add unmasked results to buffer
			for(uint32_t r = 0; r < pCustomMeasTaskInfo->NumResultsPerMeas; ++r)
			{
				if((pCustomMeasTaskInfo->pCustomMeasInfoArray[m].ADCChannelMask & (1 << r)) != 0)
				{
					pResultBuffer[resultIndex] = pCustomMeasTaskInfo->pResultsArray[m].result[r];
					resultIndex++;
				}
			}
		}
	}

	// add num valid bytes
	uint16_t numValidBytes = resultIndex * 2;
	ResultSendBuffer[4] = numValidBytes & 0xFF;
	ResultSendBuffer[5] = (numValidBytes >> 8) & 0xFF;

	Cirque_Hid.PendInputReport(pCustomMeasTaskInfo->hHID, 5 + (resultIndex * 2), &ResultSendBuffer[1]);

	// allow DR to assert now if I2C not busy
	if(!IsI2CBusy())
	{
		HostDataReady_ProcessDelay();
	}

	GPIO_DEBUG_PIN_LOW(6)
	GPIO_DEBUG_PIN_LOW(2)
}

static CRQ_PersistStatus_t CustomMeas_PersistState( void )
{
    return(Cirque_PersistentStorageApi->Set(CUSTOMMEAS_SIGNATURE, NULL, 0,
											(uint8_t*)IMAGE_BASE_ADDR,
											(uint32_t)IMAGE_LENGTH_ADDR));
}

static CRQ_PersistStatus_t CustomMeas_ResetState( void )
{
    return(Cirque_PersistentStorageApi->Set(CUSTOMMEAS_SIGNATURE, NULL, 0, NULL, 0));
}

static bool CustomMeas_RestoreState(CustomMeasTaskInfo_t* pCustomMeasTaskInfo)
{
    uint8_t* pPersistedCustomMeasInfo = (uint8_t*)Cirque_PersistentStorageApi->Get(CUSTOMMEAS_SIGNATURE);
    if( pPersistedCustomMeasInfo == NULL )
    {
        return(false);
    }

    // only restore configs if key and version match
    CustomMeasPersistKey_t* pCustomMeasPersistKey = &((CustomMeasPersistData_t*)pPersistedCustomMeasInfo)->CustomMeasPersistKey;

    if( pCustomMeasPersistKey->header != CUSTOMMEAS_PERSIST_KEY_HEADER ||
    	pCustomMeasPersistKey->version != PROJECT_ID )
    {
		return(false);
	}

    memcpy((uint8_t*)IMAGE_BASE_ADDR, pPersistedCustomMeasInfo, (uint32_t)IMAGE_LENGTH_ADDR);

    return(true);
}
#if (ELECTRODE_LED_ENABLED == 1)
void ElectrodeLED_LoadLedStateToElectrodes(uint8_t* pElectrodeStates)
{
	for(size_t i = 0; i < ElectrodeLEDConfigsSize; ++i)
	{
		uint8_t pinIndex = ElectrodeLEDConfigs[i].pinIndex;
		bool isOn = (ElectrodeLED_CurrentState & (1 << i)) != 0;
		// set the electrode state based on isOn
		uint8_t arrayIndex = pinIndex / 2;
		bool isEven = (pinIndex % 2) == 0;
		uint8_t mask = isEven ? 0x01 : 0x10;
		pElectrodeStates[arrayIndex] &= ~mask; // clear the bits corresponding to this electrode
		pElectrodeStates[arrayIndex] |= isOn ? 0 : mask; // set the bits if the led if off
	}
}
#endif // ELECTRODE_LED_ENABLED

static void CustomMeas_LoadMeasFromCustomMeas(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, size_t measIndex)
{
	measIndex = (measIndex < CUSTOMMEAS_NUM_MEAS) ? measIndex : CUSTOMMEAS_NUM_MEAS - 1;
	CustomMeasInfo_t* pCustomMeasInfo = &pCustomMeasTaskInfo->pCustomMeasInfoArray[measIndex];
	CustomMeasNoiseConfig_t* pNoiseConfig = &pCustomMeasTaskInfo->pNoiseConfigArray[measIndex];

	MeasEngineSet_Olympus_t* pMeasEngineSet = pCustomMeasTaskInfo->pMeasEngineSet;
	Olympus_WFandDecimationData_t* pWFandFilterData = pCustomMeasTaskInfo->pWFandFilterData;

	// create bounded values for those that don't use all possibilities
	uint8_t gainIndex = pCustomMeasInfo->Gain < CustomMeas_GainCfgTableSize ? pCustomMeasInfo->Gain : CustomMeas_GainCfgTableSize - 1;
	uint8_t globalOffsetIndex = pCustomMeasInfo->GlobalOffset & GLOBAL_OFFSET_INDEX_MASK;
	globalOffsetIndex = globalOffsetIndex < CustomMeas_GlobalOffsetTableSize ? globalOffsetIndex : CustomMeas_GlobalOffsetTableSize - 1;
	uint8_t globalOffsetPolarity = pCustomMeasInfo->GlobalOffset & GLOBAL_OFFSET_POLARITY;
	uint8_t chanOffsetMultIndex = pCustomMeasInfo->ChannelOffsetMultiplier < CustomMeas_ChannelOffsetMultTableSize ? pCustomMeasInfo->ChannelOffsetMultiplier : CustomMeas_ChannelOffsetMultTableSize - 1;

	// get toggle frequency index
	int32_t efIndex = (pCustomMeasTaskInfo->PatternNoiseMode == NOISEMODE_ALTERNATE_FREQ_INDEX) ? pNoiseConfig->AltFreqIndex : pCustomMeasInfo->ToggleFrequency;

	// constrain frequency index
	efIndex = efIndex >= 0 ? efIndex : 0;
	efIndex = efIndex < CustomMeas_ToggleFreqTableSize ? efIndex : CustomMeas_ToggleFreqTableSize - 1u;
	uint8_t toggleFreqIndex = (uint8_t)efIndex;

	uint8_t apertureLenIndex = pCustomMeasInfo->ApertureLength < CustomMeas_ApertureLengthTableSize ? pCustomMeasInfo->ApertureLength : CustomMeas_ApertureLengthTableSize - 1;
	uint8_t groupId = (pCustomMeasInfo->ControlInfo & CONTROLINFO_GROUPID_MASK) < CUSTOMMEAS_NUM_GROUP_INFO_SLOTS ? (pCustomMeasInfo->ControlInfo & CONTROLINFO_GROUPID_MASK) : CUSTOMMEAS_NUM_GROUP_INFO_SLOTS - 1;
	uint8_t groupMode = pCustomMeasTaskInfo->pGroupInfoArray[groupId].Mode < CustomMeas_MutualSelfCapModeTableSize ? pCustomMeasTaskInfo->pGroupInfoArray[groupId].Mode : CustomMeas_MutualSelfCapModeTableSize - 1;
	uint8_t waveformIndex = pCustomMeasInfo->Waveform < CustomMeas_NumWFStartAddressIndices ? pCustomMeasInfo->Waveform : CustomMeas_NumWFStartAddressIndices - 1;

	// working pointers
	Olympus_PatternVector_t* pPatternVect = (Olympus_PatternVector_t*)pMeasEngineSet->patternBaseAddr;
	Olympus_ElectrodeVector_t* pElectrodeVect = (Olympus_ElectrodeVector_t*)pMeasEngineSet->electrodeBaseAddr;
	Olympus_OffsetVector_t* pOffsetVect = (Olympus_OffsetVector_t*)pMeasEngineSet->offsetBaseAddr;
	Olympus_Offset2Vector_t* pOffset2Vect = (Olympus_Offset2Vector_t*)pMeasEngineSet->offset2BaseAddr;
	Olympus_MiscVector_t* pMiscVect = (Olympus_MiscVector_t*)pMeasEngineSet->miscBaseAddr;

	// working copies of ADCMeasConfig and wfConfig in temp bit unions init to current config
	ADCMeasConfig_u adcMeasCfg = {.uint32val = pWFandFilterData->Register_ADC_MEAS_CONFIG};
	WFConfig_u wfConfig = {.uint32val = pWFandFilterData->Register_WF_Config};

	// modify measurement config elements

	// aperture
	pPatternVect->AWC = CustomMeas_ApertureLengthTable[apertureLenIndex].awc;
	pPatternVect->AWM = CustomMeas_ApertureLengthTable[apertureLenIndex].awm;
	// toggle freq
	pPatternVect->EEC = CustomMeas_ToggleFreqTable[toggleFreqIndex].eec;
	pPatternVect->EEM = CustomMeas_ToggleFreqTable[toggleFreqIndex].eem;
	// global offset
	pPatternVect->G_OS_P = globalOffsetPolarity != 0 ? 1 : 0;
	pPatternVect->G_OS_TD = CustomMeas_GlobalOffsetTable[globalOffsetIndex].g_os_td;
	pElectrodeVect->G_OS_TX_2X = CustomMeas_GlobalOffsetTable[globalOffsetIndex].g_os_td_2x;
	pElectrodeVect->OS_2X_G = CustomMeas_GlobalOffsetTable[globalOffsetIndex].os_2x_g;
	pOffset2Vect->G_OS_CM_IDX0 = CustomMeas_GlobalOffsetTable[globalOffsetIndex].g_os_cm;
	// electrode patterns
#if (ELECTRODE_LED_ENABLED == 1)
	ElectrodeLED_LoadLedStateToElectrodes(pCustomMeasInfo->ElectrodeStates);
#endif // ELECTRODE_LED_ENABLED
	CustomMeas_ElectrodeStatesToESELs(pMeasEngineSet, pCustomMeasInfo->ElectrodeStates, &pCustomMeasTaskInfo->pTransientSuppressionInfoArray[measIndex]);
	// gain
	pElectrodeVect->CC2_GR_MULT = CustomMeas_GainCfgTable[gainIndex].cc2_gr_mult;
	pElectrodeVect->CC2_GR_DIV = CustomMeas_GainCfgTable[gainIndex].cc2_gr_div;
	pElectrodeVect->CSx_SEL_G =	CustomMeas_GainCfgTable[gainIndex].csx_sel_g;
	pElectrodeVect->SDM_RANGE = CustomMeas_GainCfgTable[gainIndex].sdm_range;
	// channel offset multiplier
	pElectrodeVect->CH_OS_TX_2X = CustomMeas_ChannelOffsetMultTable[chanOffsetMultIndex].ch_os_td_2x;
	pOffset2Vect->CH_OS_CM_IDX0 = CustomMeas_ChannelOffsetMultTable[chanOffsetMultIndex].ch_os_cm;
	// MutualSelfCap group mode related settings
	pElectrodeVect->CC2_VCOM_SEL = CustomMeas_MutualSelfCapModeTable[groupMode].cc2_vcom_sel;
	pElectrodeVect->DS_MODE_SEL = CustomMeas_MutualSelfCapModeTable[groupMode].ds_mode_sel;
	adcMeasCfg.bits.cc2_vref_high_sel = CustomMeas_MutualSelfCapModeTable[groupMode].cc2_vref_high_sel;
	adcMeasCfg.bits.cc2_vref_mid_sel = CustomMeas_MutualSelfCapModeTable[groupMode].cc2_vref_mid_sel;
	adcMeasCfg.bits.cc2_vref_low_sel = CustomMeas_MutualSelfCapModeTable[groupMode].cc2_vref_low_sel;
	wfConfig.bits.cc2_vref_ramp_cnt = CustomMeas_MutualSelfCapModeTable[groupMode].cc2_vref_ramp_cnt;

	// CHx_MAP are statically allocated in init.
	//pCustomMeasTaskInfo->pMeasEngineSet->electrodeBaseAddr->CH0_MAP = 0; ...
	//pCustomMeasTaskInfo->pMeasEngineSet->electrodeBaseAddr->CH15_MAP = 15;

	// channel offsets
	pOffsetVect->CH_OS_P0 = (pCustomMeasInfo->ChannelOffsets[0] & 0x08) != 0;
	pOffsetVect->CH_OS_TD0 = pCustomMeasInfo->ChannelOffsets[0] & 0x07;
	pOffsetVect->CH_OS_P1 = ((pCustomMeasInfo->ChannelOffsets[0] >> 4) & 0x08) != 0;
	pOffsetVect->CH_OS_TD1 = (pCustomMeasInfo->ChannelOffsets[0] >> 4) & 0x07;
	pOffsetVect->CH_OS_P2 = (pCustomMeasInfo->ChannelOffsets[1] & 0x08) != 0;
	pOffsetVect->CH_OS_TD2 = pCustomMeasInfo->ChannelOffsets[1] & 0x07;
	pOffsetVect->CH_OS_P3 = ((pCustomMeasInfo->ChannelOffsets[1] >> 4) & 0x08) != 0;
	pOffsetVect->CH_OS_TD3 = (pCustomMeasInfo->ChannelOffsets[1] >> 4) & 0x07;
	pOffsetVect->CH_OS_P4 = (pCustomMeasInfo->ChannelOffsets[2] & 0x08) != 0;
	pOffsetVect->CH_OS_TD4 = pCustomMeasInfo->ChannelOffsets[2] & 0x07;
	pOffsetVect->CH_OS_P5 = ((pCustomMeasInfo->ChannelOffsets[2] >> 4) & 0x08) != 0;
	pOffsetVect->CH_OS_TD5 = (pCustomMeasInfo->ChannelOffsets[2] >> 4) & 0x07;
	pOffsetVect->CH_OS_P6 = (pCustomMeasInfo->ChannelOffsets[3] & 0x08) != 0;
	pOffsetVect->CH_OS_TD6 = pCustomMeasInfo->ChannelOffsets[3] & 0x07;
	pOffsetVect->CH_OS_P7 = ((pCustomMeasInfo->ChannelOffsets[3] >> 4) & 0x08) != 0;
	pOffsetVect->CH_OS_TD7 = (pCustomMeasInfo->ChannelOffsets[3] >> 4) & 0x07;
	pOffsetVect->CH_OS_P8 = (pCustomMeasInfo->ChannelOffsets[4] & 0x08) != 0;
	pOffsetVect->CH_OS_TD8 = pCustomMeasInfo->ChannelOffsets[4] & 0x07;
	pOffsetVect->CH_OS_P9 = ((pCustomMeasInfo->ChannelOffsets[4] >> 4) & 0x08) != 0;
	pOffsetVect->CH_OS_TD9 = (pCustomMeasInfo->ChannelOffsets[4] >> 4) & 0x07;
	pOffsetVect->CH_OS_P10 = (pCustomMeasInfo->ChannelOffsets[5] & 0x08) != 0;
	pOffsetVect->CH_OS_TD10 = pCustomMeasInfo->ChannelOffsets[5] & 0x07;
	pOffsetVect->CH_OS_P11 = ((pCustomMeasInfo->ChannelOffsets[5] >> 4) & 0x08) != 0;
	pOffsetVect->CH_OS_TD11 = (pCustomMeasInfo->ChannelOffsets[5] >> 4) & 0x07;
	pOffsetVect->CH_OS_P12 = (pCustomMeasInfo->ChannelOffsets[6] & 0x08) != 0;
	pOffsetVect->CH_OS_TD12 = pCustomMeasInfo->ChannelOffsets[6] & 0x07;
	pOffsetVect->CH_OS_P13 = ((pCustomMeasInfo->ChannelOffsets[6] >> 4) & 0x08) != 0;
	pOffsetVect->CH_OS_TD13 = (pCustomMeasInfo->ChannelOffsets[6] >> 4) & 0x07;
	pOffsetVect->CH_OS_P14 = (pCustomMeasInfo->ChannelOffsets[7] & 0x08) != 0;
	pOffsetVect->CH_OS_TD14 = pCustomMeasInfo->ChannelOffsets[7] & 0x07;
	pOffsetVect->CH_OS_P15 = ((pCustomMeasInfo->ChannelOffsets[7] >> 4) & 0x08) != 0;
	pOffsetVect->CH_OS_TD15 = (pCustomMeasInfo->ChannelOffsets[7] >> 4) & 0x07;

	// waveform selection
	pMiscVect->WFStart = waveformIndex;

	// decimation filter
	//pWFandFilterData->Register_DEC_FILT_CFG = (0x1 << 31) | (0x1 << 30) | (0x1FFu << 20) | 0x0001;
	//pWFandFilterData->Register_FILT_ACC_START = (0x0 << 22) | (0x2u << 20) | 0xC0006;

//  unmapped elements
//	pOffset2Vect->CH_OS_CM_IDX1 = NOT_DONE_YET;
//	pOffset2Vect->CH_OS_CM_IDX2 = NOT_DONE_YET;
//	pOffset2Vect->CH_OS_CM_IDX3 = NOT_DONE_YET;
//	pOffset2Vect->G_OS_CM_IDX1 = NOT_DONE_YET;
//	pOffset2Vect->G_OS_CM_IDX2 = NOT_DONE_YET;
//	pOffset2Vect->G_OS_CM_IDX3 = NOT_DONE_YET;

//	pMiscVect->BUFSEL_G = NOT_DONE_YET;
//	pMiscVect->FrameTogExt_EN = NOT_DONE_YET;
//	pMiscVect->MaxTogsPerMeas = NOT_DONE_YET;
//	pMiscVect->PhiB4Dec = NOT_DONE_YET;
//	pMiscVect->QuantEnB4Phi = NOT_DONE_YET;
//	pMiscVect->Repeat_Num = NOT_DONE_YET;
//	pMiscVect->Reserved = NOT_DONE_YET;
//	pMiscVect->Reserved2 = NOT_DONE_YET;
//	pMiscVect->Reserved3 = NOT_DONE_YET;
//	pMiscVect->Reserved4 = NOT_DONE_YET;
//	pMiscVect->STRONG_HOLD_EN = NOT_DONE_YET;
//	pMiscVect->MaxPhiPerQuantEn = 1;
//	pMiscVect->QuantUSR = 1;

//	pWFandFilterData->MeasWFStartAddresses[0] = NOT_DONE_YET;
//	pWFandFilterData->MeasWFStartAddresses[1] = NOT_DONE_YET;
//	pWFandFilterData->MeasWFStartAddresses[2] = NOT_DONE_YET;
//	pWFandFilterData->WFConfig = NOT_DONE_YET;
//	pWFandFilterData->decimationData = NOT_DONE_YET;
//	pWFandFilterData->decimationElements = NOT_DONE_YET;
//	pWFandFilterData->waveformData = NOT_DONE_YET;
//	pWFandFilterData->waveformElements = NOT_DONE_YET;


	// force all results bit on all measurements
	adcMeasCfg.bits.all_results = 1;

	// assign temp bit unions back to current config
	pWFandFilterData->Register_ADC_MEAS_CONFIG = adcMeasCfg.uint32val;
	pWFandFilterData->Register_WF_Config = wfConfig.uint32val;

#if (OLY_PROTECT_JTAG_PINS == 1)
	// Work-around for Olympus JTAG debugging. Force last 3 electrodes to inputs
	pElectrodeVect->E_SEL3_47_32 &= ~0xE000;
	pElectrodeVect->E_SEL2_47_16 &= ~0xE0000000;
	pElectrodeVect->E_SEL1_47_32 &= ~0xE000;
	pPatternVect->E_SEL0_47_32 	 |=  0xE000;
#endif // OLY_PROTECT_JTAG_PINS

}

void CustomMeas_ElectrodeStatesToESELs(MeasEngineSet_Olympus_t* pMeasEngineSet, uint8_t* pElectrodeStates, TransientSuppressionInfo_t* pTransientSuppressionInfo)
{
	//GPIO_DEBUG_PIN_HIGH(2)

	Olympus_PatternVector_t* pPatternVect = (Olympus_PatternVector_t*)pMeasEngineSet->patternBaseAddr;
	Olympus_ElectrodeVector_t* pElectrodeVect = (Olympus_ElectrodeVector_t*)pMeasEngineSet->electrodeBaseAddr;

	pPatternVect->E_SEL0_31_0 = 0;
	pElectrodeVect->E_SEL1_31_0 = 0;
	pElectrodeVect->E_SEL3_31_0 = 0;

	pElectrodeVect->E_SEL2_15_0 = 0;
	pElectrodeVect->E_SEL2_47_16 = 0;

	for(uint32_t i = 0; i < 16; ++i)
	{
		uint8_t rawVal = pElectrodeStates[i];
		uint8_t val = CustomMeas_ElectrodeStatesTable[rawVal & 0x0F];
		val |= CustomMeas_ElectrodeStatesTable[(rawVal >> 4) & 0x0F] << 4;

		pPatternVect->E_SEL0_31_0 |= ((val & 0x01) != 0 ? 1 : 0) << (i * 2);
		pPatternVect->E_SEL0_31_0 |= ((val & 0x10) != 0 ? 1 : 0) << ((i * 2) + 1);

		pElectrodeVect->E_SEL1_31_0 |= ((val & 0x02) != 0 ? 1 : 0) << (i * 2);
		pElectrodeVect->E_SEL1_31_0 |= ((val & 0x20) != 0 ? 1 : 0) << ((i * 2) + 1);

		pElectrodeVect->E_SEL3_31_0 |= ((val & 0x08) != 0 ? 1 : 0) << (i * 2);
		pElectrodeVect->E_SEL3_31_0 |= ((val & 0x80) != 0 ? 1 : 0) << ((i * 2) + 1);

		if(i < 8)
		{
			pElectrodeVect->E_SEL2_15_0 |= ((val & 0x04) != 0 ? 1 : 0) << (i * 2);
			pElectrodeVect->E_SEL2_15_0 |= ((val & 0x40) != 0 ? 1 : 0) << ((i * 2) + 1);
		}
		else
		{
			pElectrodeVect->E_SEL2_47_16 |= ((uint32_t)(((val & 0x04) != 0 ? 1 : 0) << (i * 2))) >> 16;
			pElectrodeVect->E_SEL2_47_16 |= ((uint32_t)(((val & 0x40) != 0 ? 1 : 0) << ((i * 2) + 1))) >> 16;
		}
	}

	//---

	pPatternVect->E_SEL0_47_32 = 0;
	pElectrodeVect->E_SEL1_47_32 = 0;
	pElectrodeVect->E_SEL3_47_32 = 0;

	for(uint32_t i = 0; i < 8; ++i)
	{
		uint8_t rawVal = pElectrodeStates[i + 16];
		uint8_t val = CustomMeas_ElectrodeStatesTable[rawVal & 0x0F];
		val |= CustomMeas_ElectrodeStatesTable[(rawVal >> 4) & 0x0F] << 4;

		pPatternVect->E_SEL0_47_32 |= ((val & 0x01) != 0 ? 1 : 0) << (i * 2);
		pPatternVect->E_SEL0_47_32 |= ((val & 0x10) != 0 ? 1 : 0) << ((i * 2) + 1);

		pElectrodeVect->E_SEL1_47_32 |= ((val & 0x02) != 0 ? 1 : 0) << (i * 2);
		pElectrodeVect->E_SEL1_47_32 |= ((val & 0x20) != 0 ? 1 : 0) << ((i * 2) + 1);

		pElectrodeVect->E_SEL3_47_32 |= ((val & 0x08) != 0 ? 1 : 0) << (i * 2);
		pElectrodeVect->E_SEL3_47_32 |= ((val & 0x80) != 0 ? 1 : 0) << ((i * 2) + 1);

		pElectrodeVect->E_SEL2_47_16 |= ((val & 0x04) != 0 ? 0x10000 : 0) << (i * 2);
		pElectrodeVect->E_SEL2_47_16 |= ((val & 0x40) != 0 ? 0x10000 : 0) << ((i * 2) + 1);
	}

	// lock out all possible RX assignments on the transient suppression ADC channel (if valid channel)
	if(pTransientSuppressionInfo->ADCChannel < CUSTOMMEAS_NUM_RESULTS_PER_MEAS)
	{
		uint16_t RXLockout16BitValue = 1 << pTransientSuppressionInfo->ADCChannel;
		uint32_t RXLockout32BitValue = 1 << (16 + pTransientSuppressionInfo->ADCChannel);

		//  selected channel cannot be an RX in ES32-ES47, if configured as RX force to ground.
		if((pElectrodeVect->E_SEL3_47_32 & RXLockout16BitValue) != 0)
		{
			pElectrodeVect->E_SEL3_47_32 &= ~RXLockout16BitValue;
			pElectrodeVect->E_SEL2_47_16 &= ~RXLockout32BitValue;
			pElectrodeVect->E_SEL1_47_32 &= ~RXLockout16BitValue;
			pPatternVect->E_SEL0_47_32 &= ~RXLockout16BitValue;
		}
		//  selected channel cannot be an RX in ES16-ES31, if configured as RX force to ground.
		if((pElectrodeVect->E_SEL3_31_0 & RXLockout32BitValue) != 0)
		{
			pElectrodeVect->E_SEL3_31_0 &= ~RXLockout32BitValue;
			pElectrodeVect->E_SEL2_47_16 &= ~RXLockout16BitValue;
			pElectrodeVect->E_SEL1_31_0 &= ~RXLockout32BitValue;
			pPatternVect->E_SEL0_31_0 &= ~RXLockout32BitValue;
		}
		//  selected channel cannot be an RX in ES0-ES15, if configured as RX force to ground.
		if((pElectrodeVect->E_SEL3_31_0 & RXLockout16BitValue) != 0)
		{
			pElectrodeVect->E_SEL3_31_0 &= ~RXLockout16BitValue;
			pElectrodeVect->E_SEL2_15_0 &= ~RXLockout16BitValue;
			pElectrodeVect->E_SEL1_31_0 &= ~RXLockout16BitValue;
			pPatternVect->E_SEL0_31_0 &= ~RXLockout16BitValue;
		}
	}
	//GPIO_DEBUG_PIN_LOW(2)
}

/**
 * @}
 */

