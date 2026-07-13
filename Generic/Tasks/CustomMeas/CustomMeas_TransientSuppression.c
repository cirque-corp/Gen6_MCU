/**
 ******************************************************************************
 * @file    CustomMeas_TransientSuppression.c
 * @brief   This file contains the implementation of the CustomMeas transient
 * 			suppression
 *
 * @date    2021-12-20
 * @copyright (C) 2021 by Cirque Corporation
 *			  Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

/** @addtogroup CustomMeasTransientSuppressionGeneric CustomMeas Measurement Task (Generic)
 * @brief CustomMeas Transient Suppression (Generic)
 * @{
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "ProjectConfig.h"

#include "CustomMeas.h"
#include "CustomMeas_Olympus.h"
#include "CustomMeas_TransientSuppression.h"

#include "Utils.h"

#if (DEBUG_TRACING == 1)
#include "QuickMeasView.h"
#endif

int32_t TransientCalArray[CUSTOMMEAS_NUM_MEAS] = {0};   /**< The transient calibration array[ custommeas number meas] */
int32_t TransientCalArrayAlt[CUSTOMMEAS_NUM_MEAS] = {0};    /**< The transient calibration array alt[ custommeas number meas] */

// Debug data / functions for transient suppression
#ifdef ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA
static int16_t TransientSuppressionDebugArray[CUSTOMMEAS_NUM_MEAS] = {0};				/**< Debug array for transient suppression data */
static int16_t TransientSuppressionDebugArrayAlt[CUSTOMMEAS_NUM_MEAS] = {0};			/**< Debug array for transient suppression data */
static int16_t TransientSuppressionCorrectionDebugArray[CUSTOMMEAS_NUM_MEAS] = {0};		/**< Debug array for transient suppression correctiopn data */
static int16_t TransientSuppressionCorrectionDebugArrayAlt[CUSTOMMEAS_NUM_MEAS] = {0};	/**< Debug array for transient suppression correctiopn data */
#endif //ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA

//-----------------------------------------------------------------------------
// local function definitions

/**
 * Sets transient calibration
 *
 * @param          ResultValue       The result value.
 * @param [in,out] pCalibrationValue If non-null, the target calibration value.
 */
static inline void SetTransientCalibration(int16_t ResultValue, int32_t* pCalibrationValue)
{
	*pCalibrationValue = ResultValue << 8;
}

/**
 * Updates the transient calibration
 *
 * @param          ResultValue       The result value.
 * @param [in,out] pCalibrationValue If non-null, the target calibration value.
 * @param          weight            The weight.
 */
static void UpdateTransientCalibration(int16_t ResultValue, int32_t* pCalibrationValue, uint8_t weight)
{
	// zero is invalid, just assign value to cal
	if(weight == 0)
	{
		*pCalibrationValue = ResultValue << 8;
		return;
	}

	// fixed point 1/256 (8 bit). can't roll either way, -32768 * 256 << 8 = 0x80000000, 32767 * 256 << 8 = 0x7fff0000
	*pCalibrationValue = (*pCalibrationValue * weight + (ResultValue << 8)) / ((int32_t)weight + 1);
}

/**
 * Gets transient calibration
 *
 * @param [in,out] pCalibrationValue If non-null, the target calibration value.
 *
 * @returns The transient calibration.
 */
static inline int16_t GetTransientCalibration(int32_t* pCalibrationValue)
{
	return (int16_t)(*pCalibrationValue >> 8);
}

//-----------------------------------------------------------------------------
// function definitions
// 
void CustomMeas_ProcessTransientSuppression( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{
	// loop through all measurements
	for(uint32_t i = 0; i < CUSTOMMEAS_NUM_MEAS; ++i)
	{
		// if the measurement is enabled
		if((pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
		{
			if(pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel < CUSTOMMEAS_NUM_RESULTS_PER_MEAS)
			{
				// PROCESS ORIGINAL EF CHANNEL RESULTS

				// get transient channel difference from calibration value
				int32_t diff = pCustomMeasTaskInfo->pResultsArray[i].result[pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel] -
								GetTransientCalibration(&TransientCalArray[i]);

	#ifdef ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA
				TransientSuppressionDebugArray[i] = diff;
				TransientSuppressionCorrectionDebugArray[i] = 0;
	#endif //ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA

				// not a glitch if abs diff < min threhold
				if(Abs32(diff) < pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].MinThreshold)
				{
					// add element to cal
					UpdateTransientCalibration(pCustomMeasTaskInfo->pResultsArray[i].result[pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel],
							&TransientCalArray[i], pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].CalibrationWeight);

					// reset consecutive transient count
					pCustomMeasTaskInfo->pTransientSuppressionChannelData[i] = 0;

					// no need to modify results
				}
				// not a glitch if abs diff > max thrshold
				else if(Abs32(diff) > pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].MaxThreshold)
				{
					// reset cal to our current value
					SetTransientCalibration(pCustomMeasTaskInfo->pResultsArray[i].result[pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel],
												&TransientCalArray[i]);

					// reset consecutive transient count
					pCustomMeasTaskInfo->pTransientSuppressionChannelData[i] = 0;

					// no need to modify results
				}
				else // this is a glitch
				{
					// don't update cal

					// increment consecutive transient count
					pCustomMeasTaskInfo->pTransientSuppressionChannelData[i]++;

					// if too many consecutive transient frames
					if(pCustomMeasTaskInfo->pTransientSuppressionChannelData[i] > pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].MaxConsecutive)
					{
						// reset cal to our current value
						SetTransientCalibration(pCustomMeasTaskInfo->pResultsArray[i].result[pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel],
													&TransientCalArray[i]);

						// reset consecutive transient count
						pCustomMeasTaskInfo->pTransientSuppressionChannelData[i] = 0;

						// no need to modify results
					}
					else // need to deal with transient
					{
						// suppress transient by setting all current results to last cal values
						for(uint32_t k = 0; k < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++k)
						{
							if(i != pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel)
							{
								pCustomMeasTaskInfo->pResultsArray[i].result[k] -= diff;
							}
						}

	#ifdef ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA
						TransientSuppressionCorrectionDebugArray[i] = diff;
	#endif //ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA

					}
				}

				// report transient difference if weighting applied
				if(pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].CalibrationWeight > 0)
					pCustomMeasTaskInfo->pResultsArray[i].result[pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel] = diff;

				//--------------------------------------------------------------------------------
				// PROCESS ALTERNATE CHANNEL RESULTS IF ALT FREQ ENABLED

				if(pCustomMeasTaskInfo->pNoiseConfigArray[i].AltFreqIndex >= 0)
				{
					int32_t diffAlt = pCustomMeasTaskInfo->pAltFreqResultsArray[i].result[pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel] -
										GetTransientCalibration(&TransientCalArrayAlt[i]);

#ifdef ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA
					TransientSuppressionDebugArrayAlt[i] = diffAlt;
					TransientSuppressionCorrectionDebugArrayAlt[i] = 0;
#endif //ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA

					// not a glitch if abs diff < min threhold
					if(Abs32(diffAlt) < pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].MinThreshold)
					{
						// add element to cal
						UpdateTransientCalibration(pCustomMeasTaskInfo->pAltFreqResultsArray[i].result[pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel],
								&TransientCalArrayAlt[i], pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].CalibrationWeight);

						// reset consecutive transient count
						pCustomMeasTaskInfo->pTransientSuppressionChannelAltData[i] = 0;

						// don't modify results
					}
					// not a glitch if abs diff > max thrshold
					else if(Abs32(diffAlt) > pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].MaxThreshold)
					{
						// reset cal to our current value
						SetTransientCalibration(pCustomMeasTaskInfo->pAltFreqResultsArray[i].result[pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel],
													&TransientCalArrayAlt[i]);

						// reset consecutive transient count
						pCustomMeasTaskInfo->pTransientSuppressionChannelAltData[i] = 0;

						// don't modify results
					}
					else // this is a glitch
					{
						// don't update cal

						// increment consecutive transient count
						pCustomMeasTaskInfo->pTransientSuppressionChannelAltData[i]++;

						// if too many consecutive transient events
						if(pCustomMeasTaskInfo->pTransientSuppressionChannelAltData[i] > pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].MaxConsecutive)
						{
							// reset cal to our current value
							SetTransientCalibration(pCustomMeasTaskInfo->pAltFreqResultsArray[i].result[pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel],
														&TransientCalArrayAlt[i]);

							// reset consecutive transient count
							pCustomMeasTaskInfo->pTransientSuppressionChannelAltData[i] = 0;

							// no need to modify results
						}
						else // need to deal with transient
						{
							// suppress transient by setting all current results to last cal values
							for(uint32_t k = 0; k < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++k)
							{
								if(i != pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel)
								{
									pCustomMeasTaskInfo->pAltFreqResultsArray[i].result[k] -= diffAlt;
								}
							}

#ifdef ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA
							TransientSuppressionCorrectionDebugArrayAlt[i] = diffAlt;
#endif //ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA

						}
					}

					// report transient difference if weighting applied
					if(pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].CalibrationWeight > 0)
						pCustomMeasTaskInfo->pAltFreqResultsArray[i].result[pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].ADCChannel] = diffAlt;
				}
			}
		}
	}
}


#ifdef ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA
void CustomMeas_TransientSuppressionPreProcessDebug( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{
#if (DEBUG_TRACING == 1)
    if ( QMV_IS_ENABLED( QMV_ProjectSpecific ) )
    {
    	int16_t tempArray[2][CUSTOMMEAS_NUM_RESULTS_PER_MEAS];

    	for(size_t i = 0; i < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++i)
		{
			tempArray[0][i] = pCustomMeasTaskInfo->pResultsArray[0].result[i];
			tempArray[1][i] = pCustomMeasTaskInfo->pAltFreqResultsArray[0].result[i];
		}

    	QuickMeasView_SendMeasPacket( QMV_ProjectSpecific, 9998, CUSTOMMEAS_NUM_RESULTS_PER_MEAS, 2, &tempArray[0][0] );

    	int16_t tempArray2[pCustomMeasTaskInfo->CustomMeasInfoArraySize * 7];

    	size_t index = 0;
    	for(size_t i = 0; i < pCustomMeasTaskInfo->CustomMeasInfoArraySize; ++i)
		{
    		if((pCustomMeasTaskInfo->pCustomMeasInfoArray[i].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
			{
				tempArray2[index++] = TransientSuppressionCorrectionDebugArray[i];
				tempArray2[index++] = TransientSuppressionDebugArray[i];
				tempArray2[index++] = TransientSuppressionCorrectionDebugArrayAlt[i];
				tempArray2[index++] = TransientSuppressionDebugArrayAlt[i];
				tempArray2[index++] = (int16_t)pCustomMeasTaskInfo->pTransientSuppressionInfoArray[i].CalibrationWeight;
				tempArray2[index++] = -32768;
			}
		}

    	QuickMeasView_SendMeasPacket( QMV_ProjectSpecific, 9997, index, 1, tempArray2 );

    	//-------------------
    	int16_t tempArray3[pCustomMeasTaskInfo->CustomMeasInfoArraySize * 2];
    	index = 0;

    	for(size_t i = 0; i < CUSTOMMEAS_NUM_MEAS; ++i)
		{
    		tempArray3[index++] = GetTransientCalibration(&TransientCalArray[i]);
    		tempArray3[index++] = GetTransientCalibration(&TransientCalArrayAlt[i]);
		}

    	QuickMeasView_SendMeasPacket( QMV_ProjectSpecific, 9995, index, 1, tempArray3 );

    	// dump out consecutive transient event counters
		for(size_t i = 0; i < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++i)
		{
			tempArray[0][i] = (int16_t)pCustomMeasTaskInfo->pTransientSuppressionChannelData[i];
			tempArray[1][i] = (int16_t)pCustomMeasTaskInfo->pTransientSuppressionChannelAltData[i];
		}

		QuickMeasView_SendMeasPacket( QMV_ProjectSpecific, 9993, CUSTOMMEAS_NUM_RESULTS_PER_MEAS, 2, &tempArray[0][0] );

    }
#endif // DEBUG_TRACING
}

void CustomMeas_TransientSuppressionPostProcessDebug( CustomMeasTaskInfo_t* pCustomMeasTaskInfo )
{
#if (DEBUG_TRACING == 1)
    if ( QMV_IS_ENABLED( QMV_ProjectSpecific ) )
    {
    	int16_t tempArray[CUSTOMMEAS_NUM_RESULTS_PER_MEAS];

    	for(size_t i = 0; i < CUSTOMMEAS_NUM_RESULTS_PER_MEAS; ++i)
		{
			tempArray[i] = pCustomMeasTaskInfo->pResultsArray[0].result[i];
		}

    	QuickMeasView_SendMeasPacket( QMV_ProjectSpecific, 9996, CUSTOMMEAS_NUM_RESULTS_PER_MEAS, 1, tempArray );
    }
#endif
}
#endif //ENABLE_CUSTOM_MEAS_TRANSIENT_SUPPRESSION_DEBUG_DATA


/**
 * @}
 */

