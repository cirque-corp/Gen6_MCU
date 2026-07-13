// example compensation algorithm
#include <stdint.h>
#include <stdbool.h>

#include "CustomMeas.h"
#include "CustomMeas_Olympus.h"

#include "CustomMeas_TransientSuppression.h"
#include "CustomMeas_BckgndComp.h"

static bool isAdjustmentNeeded(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint8_t groupId);
static void adjustComp(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint8_t groupId);
static void applyComp(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint8_t groupId);

//void Comp_Init(compParameters_t* pCompParmIn, uint16_t framesBetweenComps, int16_t compNegativityThreshold,
//			   int16_t compSpeedThreshold, int16_t activityThreshold, uint16_t activityFrameCount)
//void Comp_Init(compState_t* pCompState)
//{
////	pCompParm = pCompParmIn;
////
////	// capture the parameters for this comp algorithm
////	pCompParm->framesBetweenComps = framesBetweenComps;
////	pCompParm->compNegativityThreshold = compNegativityThreshold;
////	pCompParm->compSpeedThreshold = compSpeedThreshold;
////	pCompParm->activityThreshold = activityThreshold;
////	pCompParm->activityTimeout = activityFrameCount;
//
//	pCompState->firstComp = true;
//	pCompState->compNow = true;
//	pCompState->compCount = 0;
//
//	//compData.PacketTypeID = 88;  // for debug - give it a comp packet ID
//	//processedData.PacketTypeID = 11; // for debug
//}

bool Comp_Process(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint8_t groupId)
{
	bool retVal = false;
	
	if (isAdjustmentNeeded(pCustomMeasTaskInfo, groupId))
	{
		adjustComp(pCustomMeasTaskInfo, groupId);
		retVal = true;
	}
	
	applyComp(pCustomMeasTaskInfo, groupId);
	return retVal;
}

void Comp_ForceComp(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint8_t groupId)
{
	pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].compNow = true;
	pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].firstComp = true;
}

// ----------------

static bool isAdjustmentNeeded(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint8_t groupId)
{
	return pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].compNow;
}

//static void adjustComp(compState_t* pCompState, compParameters_t* pCompParm, qmvPacket_t* packet)
static void adjustComp(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint8_t groupId)
{
	int32_t processedValue, newCompValue;
	int32_t weight_comp;  // weight used in weighted average filter
	int32_t rotate;       // divisor (rotate) used in weighted average filter

	pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].compNow = false;
	pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].compCount++;
	pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].frameCounter = pCustomMeasTaskInfo->pGroupInfoArray[groupId].BckGndCalParams.framesBetweenComps;
  
	if (pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].firstComp)
	{
		// First time through, copy measurements over to get it started.

		// loop through measurements
		for(size_t measIndex = 0; measIndex < CUSTOMMEAS_NUM_MEAS; ++measIndex)
		{
			// if the measurement is in our group
			if((pCustomMeasTaskInfo->pCustomMeasInfoArray[measIndex].ControlInfo & CONTROLINFO_GROUPID_MASK) == groupId)
			{
				// if the measurement is enabled
				if((pCustomMeasTaskInfo->pCustomMeasInfoArray[measIndex].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
				{
					// loop through results
					for(size_t resultIndex = 0; resultIndex < pCustomMeasTaskInfo->NumResultsPerMeas; resultIndex++)
					{
						// dont process results on transient detection channel
						if(resultIndex == pCustomMeasTaskInfo->pTransientSuppressionInfoArray[measIndex].ADCChannel) continue;

						pCustomMeasTaskInfo->pCalibrationArray[measIndex].result[resultIndex] =
								pCustomMeasTaskInfo->pResultsArray[measIndex].result[resultIndex];
					}
				}
			}
		}
		
		pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].firstComp = false;

		return;	// All done here.
	}

	// adjust the compData based on hand activity and signal negativity
	// note: as a hand approaches the reading will go higher (toward +32K)
	// if the signal is properly compensated it will always be greater than or equal to zero
	
	// default: adjust compData very, very slowly
	weight_comp = 127;  // weight used in weighted average filter
	rotate = 7;         // divisor (rotate) used in weighted average filter

	// loop through measurements
	for(size_t measIndex = 0; measIndex < CUSTOMMEAS_NUM_MEAS; ++measIndex)
	{
		// if the measurement is in our group
		if((pCustomMeasTaskInfo->pCustomMeasInfoArray[measIndex].ControlInfo & CONTROLINFO_GROUPID_MASK) == groupId)
		{
			// if the measurement is enabled
			if((pCustomMeasTaskInfo->pCustomMeasInfoArray[measIndex].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
			{
				// loop through results
				for(size_t resultIndex = 0; resultIndex < pCustomMeasTaskInfo->NumResultsPerMeas; resultIndex++)
				{
					// dont process results on transient detection channel
					if(resultIndex == pCustomMeasTaskInfo->pTransientSuppressionInfoArray[measIndex].ADCChannel) continue;

					// with self cap the reading goes up when hand approaches
					processedValue = pCustomMeasTaskInfo->pResultsArray[measIndex].result[resultIndex] -
							pCustomMeasTaskInfo->pCalibrationArray[measIndex].result[resultIndex];

					if(processedValue < pCustomMeasTaskInfo->pGroupInfoArray[groupId].BckGndCalParams.compNegativityThreshold)
					{
						// When the process signal is less than zero the compData value must be too low and the hand
						// must have moved far away - adjust the signal fast
						// (this will cause compData value = new_measurement)
						weight_comp = 0;
						rotate = 0;
					}
					else if (processedValue < pCustomMeasTaskInfo->pGroupInfoArray[groupId].BckGndCalParams.compSpeedThreshold)
					{
						// the signal is slightly above zero, it might be an approaching hand
						// so adjust really slowly
						if (pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].activityCounter == 0)
						{
							// no hand is known to be nearby so speed up the adjustment a bit
							weight_comp = 7;
							rotate = 3;
						}
						else
						{
							// use default comp weight and rotate
						}
					}
					else
					{
						// the signal is really big, it is likely from a hand
						// adjust really slowly
						if (pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].activityCounter == 0)
						{
							// no hand is known to be nearby so speed up the adjustment
							weight_comp = 31;
							rotate = 5;
						}
						else
						{
							// the hand is there - go really slowly

							weight_comp = 511;
							rotate = 9;
						}
					}

					// "filter" the raw value into the compData
					newCompValue = ((int32_t)pCustomMeasTaskInfo->pResultsArray[measIndex].result[resultIndex]
						+ (weight_comp * (int32_t)pCustomMeasTaskInfo->pCalibrationArray[measIndex].result[resultIndex])) >> rotate;
					if (newCompValue > 32767) newCompValue = 32767;  // if this clips you need to adjust the offset (it's an error)
					if (newCompValue < -32768) newCompValue = 32768; // if this clips you need to adjust the offset (it's an error)
					pCustomMeasTaskInfo->pCalibrationArray[measIndex].result[resultIndex] = (int16_t)newCompValue;
				}
			}
		}
	}
}

//static void applyComp(compState_t* pCompState, compParameters_t* pCompParm, qmvPacket_t* packet, qmvPacket_t* processedData)
static void applyComp(CustomMeasTaskInfo_t* pCustomMeasTaskInfo, uint8_t groupId)
{
	int32_t processedValue;

	pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].handActive = false;
	
	// loop through measurements
	for(size_t measIndex = 0; measIndex < CUSTOMMEAS_NUM_MEAS; ++measIndex)
	{
		// if the measurement is in our group
		if((pCustomMeasTaskInfo->pCustomMeasInfoArray[measIndex].ControlInfo & CONTROLINFO_GROUPID_MASK) == groupId)
		{
			// if the measurement is enabled
			if((pCustomMeasTaskInfo->pCustomMeasInfoArray[measIndex].ControlInfo & CONTROLINFO_MEAS_ENABLED) != 0)
			{
				// loop through results
				for(size_t resultIndex = 0; resultIndex < pCustomMeasTaskInfo->NumResultsPerMeas; resultIndex++)
				{
					// dont process results on transient detection channel
					if(resultIndex == pCustomMeasTaskInfo->pTransientSuppressionInfoArray[measIndex].ADCChannel) continue;

					processedValue = pCustomMeasTaskInfo->pResultsArray[measIndex].result[resultIndex] -
										pCustomMeasTaskInfo->pCalibrationArray[measIndex].result[resultIndex];

					// let the compensation algorithm know if there appears to be hand activity near the sensor
					if (processedValue > pCustomMeasTaskInfo->pGroupInfoArray[groupId].BckGndCalParams.activityThreshold)
					{
						pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].activityCounter = pCustomMeasTaskInfo->pGroupInfoArray[groupId].BckGndCalParams.activityTimeout;  // reset count down timer
						pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].handActive = true;
					}

					if (processedValue > 32767) processedValue = 32767;  // use clipping math here to avoid wrap around of the results
					if (processedValue < -32768) processedValue = 32768;

					pCustomMeasTaskInfo->pResultsArray[measIndex].result[resultIndex] = (int16_t)processedValue;
				}
			}
		}
	}
	
	// once the hand activity stops then count down the activity counter
	if ((!pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].handActive) && (pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].activityCounter > 0))
	{
		pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].activityCounter--;
	}
	
	// update the comp timer
	pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].frameCounter--;
	if (pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].frameCounter == 0)
	{
		pCustomMeasTaskInfo->pBckGndCompStateArray[groupId].compNow = true;
	}
	
}
