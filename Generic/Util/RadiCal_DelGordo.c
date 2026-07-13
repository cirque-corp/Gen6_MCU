
#ifdef RADICAL_DEL_GORDO

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "ObjectDetect.h"
#include "RadiCal_DelGordo.h"

#include "DebugGPIO.h"

#if (OBJECT_DETECT_FEATURE == 1)
#warning OBJECT_DETECT deactivated in this module as it is not compatible with this code implmentation
#undef OBJECT_DETECT_FEATURE
#define OBJECT_DETECT_FEATURE 0
#endif

// Local functions

//----------------------------------------------------------------------------
// neighbor map functions
//----------------------------------------------------------------------------

/**
 * Clears the neighbor map
 *
 * @param [in,out] pRadiCalData If non-null, information describing the RadiCal data.
 */
void ClearNeighborMap(RadiCalData_t* pRadiCalData);

/**
 * Creates neighbor map
 *
 * @param [in,out] pRadiCalData If non-null, information describing the RadiCal data.
 * @param 		   pImageData   Information describing the image.
 */
void CreateNeighborMap(RadiCalData_t* pRadiCalData, const int16_t* pImageData);

/**
 * Maps nonsense
 *
 * @param [in,out] pRadiCalData If non-null, information describing the RadiCal data.
 */
void MapNonsense(RadiCalData_t* pRadiCalData);

/**
 * Do I have trackable neighbor operation
 *
 * @param [in,out] pRadiCalData If non-null, information describing the RadiCal data.
 * @param 		   xIndex	    Zero-based index of the.
 * @param 		   yIndex	    Zero-based index of the.
 *
 * @returns True if it succeeds, false if it fails.
 */
bool DoIHaveTrackableNeighbor(RadiCalData_t* pRadiCalData, uint8_t xIndex, uint8_t yIndex);

//----------------------------------------------------------------------------
// module function definitions
//----------------------------------------------------------------------------

static void RadiCal_ResetState(RadiCalData_t* pRadiCalData)
{
	//No Still Bank Reset state
	pRadiCalData->pNP->FrameEventFlags = 0;

	//Neighbor state
	pRadiCalData->pNP->NeighborMapStillCount = 0;
	pRadiCalData->pNP->NeighborMapChecksum = 0;
	pRadiCalData->pNP->LastNeighborMapChecksum = 0;
	pRadiCalData->pNP->NeighborMapTrackableX = 0;
	pRadiCalData->pNP->NeighborMapTrackableY = 0;
	pRadiCalData->pNP->NeighborMapSignalX = 0;
	pRadiCalData->pNP->NeighborMapSignalY = 0;
	pRadiCalData->pNP->NeighborMapMaskX = 0;
	pRadiCalData->pNP->NeighborMapMaskY = 0;


	// pos/neg track state
	pRadiCalData->pNP->NumPosTrackCells = 0;
	pRadiCalData->pNP->NumNegTrackCells = 0;
	pRadiCalData->pNP->PosTrackCellSum = 0;
	pRadiCalData->pNP->NegTrackCellSum = 0;

	// pos/neg signal state
	pRadiCalData->pNP->NumPosSignalCells = 0;
	pRadiCalData->pNP->NumNegSignalCells = 0;

	// Count Banking state
	pRadiCalData->pNP->TrackWithNegBalanceCount = 0;
	pRadiCalData->pNP->GlobalCountBankBalance = 0;
	pRadiCalData->pNP->LargerBankSumCount = 0;
	pRadiCalData->pNP->AbsCellDiffSum = 0;
	pRadiCalData->pNP->AbsCellBankSum = 0;

	// EF management
	pRadiCalData->pNP->EFOffset = 0;

    // OOB
	pRadiCalData->pNP->OOBCellCount = 0;
    pRadiCalData->pNP->OOBFrameCount = 0;

    // cal frequency management
    pRadiCalData->pNP->FramesSinceLastCal = 0;

    // neighbor map
    memset(pRadiCalData->pNP->pNeighborMap, 0, pRadiCalData->pRO->ImageSizeX * pRadiCalData->pRO->ImageSizeY * sizeof(uint8_t));
    memset(pRadiCalData->pNP->pReferences, 0, pRadiCalData->pRO->ImageSizeX * pRadiCalData->pRO->ImageSizeY * sizeof(int16_t));
    memset(pRadiCalData->pNP->pLastCellDiffs, 0, pRadiCalData->pRO->ImageSizeX * pRadiCalData->pRO->ImageSizeY * sizeof(int16_t));
    memset(pRadiCalData->pNP->pConfidenceLevels, 0, pRadiCalData->pRO->ImageSizeX * pRadiCalData->pRO->ImageSizeY * sizeof(int8_t));
    memset(pRadiCalData->pNP->pCountBankValues, 0, pRadiCalData->pRO->ImageSizeX * pRadiCalData->pRO->ImageSizeY * sizeof(int16_t));
}

void RadiCal_Init(RadiCalData_t* pRadiCalData)
{
	GPIO_DEBUG_PIN_OUTPUT_ENABLE(RADICAL_DEBUG_GPIO)
	GPIO_DEBUG_PIN_LOW(RADICAL_DEBUG_GPIO)

	GPIO_DEBUG_PIN_TOGGLE(RADICAL_DEBUG_GPIO,3)

	RadiCal_ResetState(pRadiCalData);

	GPIO_DEBUG_PIN_LOW(RADICAL_DEBUG_GPIO);

#if (OBJECT_DETECT_FEATURE == 1)
	ObjectDetect_Init(&pRadiCalData->pRW->ObjectDetectData);
#endif

}

void RadiCal_Reset(RadiCalData_t* pRadiCalData, int16_t* pImageData)
{
	GPIO_DEBUG_PIN_TOGGLE(RADICAL_DEBUG_GPIO,5)

	int16_t* pCurrentElement = pImageData;

	// clear all elements
	RadiCal_ResetState(pRadiCalData);

	// set references to current image values
	for (size_t y = 0; y < pRadiCalData->pRO->ImageSizeY; ++y)
	{
		for (size_t x = 0; x < pRadiCalData->pRO->ImageSizeX; ++x)
		{
			IMAGE2D((int16_t*)pRadiCalData->pNP->pReferences, pRadiCalData->pRO->ImageSizeY, y, x) = *pCurrentElement;
			pCurrentElement++;

		}
	}

#if (OBJECT_DETECT_FEATURE == 1)
	// update object detect references
	int16_t* pObjectDetectDataX = pImageData + OBJECTDETECT_RESULT_OFFSET_X;
	int16_t* pObjectDetectDataY = pImageData + OBJECTDETECT_RESULT_OFFSET_Y;
	ObjectDetect_Reset(&pRadiCalData->pRW->ObjectDetectData, pObjectDetectDataX, pObjectDetectDataY);
#endif

	GPIO_DEBUG_PIN_LOW(RADICAL_DEBUG_GPIO);
}

void RadiCal_GlobalOffsetAdjust(RadiCalData_t* pRadiCalData, int16_t* pImageData)
{
	GPIO_DEBUG_PIN_TOGGLE(RADICAL_DEBUG_GPIO,11)

	int32_t avgOffset = 0;
	int16_t* pCurrentElement = pImageData;

	// compute average offset
	for (size_t y = 0; y < pRadiCalData->pRO->ImageSizeY; ++y)
	{
		for (size_t x = 0; x < pRadiCalData->pRO->ImageSizeX; ++x)
		{
			avgOffset += *pCurrentElement - (IMAGE2D((int16_t*)pRadiCalData->pNP->pReferences, pRadiCalData->pRO->ImageSizeY, y, x) +
							IMAGE2D((int16_t*)pRadiCalData->pNP->pLastCellDiffs, pRadiCalData->pRO->ImageSizeY, y, x));
			pCurrentElement++;
		}
	}

	avgOffset /= pRadiCalData->pRO->ImageSizeX * pRadiCalData->pRO->ImageSizeY;

	// apply average offset
	for (size_t y = 0; y < pRadiCalData->pRO->ImageSizeY; ++y)
	{
		for (size_t x = 0; x < pRadiCalData->pRO->ImageSizeX; ++x)
		{
			IMAGE2D((int16_t*)pRadiCalData->pNP->pReferences, pRadiCalData->pRO->ImageSizeY, y, x) += avgOffset;
		}
	}

#if (OBJECT_DETECT_FEATURE == 1)
	// update object detect global offsets
	int16_t* pObjectDetectDataX = pImageData + OBJECTDETECT_RESULT_OFFSET_X;
	int16_t* pObjectDetectDataY = pImageData + OBJECTDETECT_RESULT_OFFSET_Y;
	ObjectDetect_GlobalOffsetAdjust(&pRadiCalData->pRW->ObjectDetectData, pObjectDetectDataX, pObjectDetectDataY);
#endif

	//save off last applied EF offset
	pRadiCalData->pNP->EFOffset = avgOffset;

	GPIO_DEBUG_PIN_LOW(RADICAL_DEBUG_GPIO);
}

bool RadiCal_Process(RadiCalData_t* pRadiCalData, int16_t* pImageData)
{
	RadiCalRWData_t* pRWData = pRadiCalData->pRW;
	RadiCalNonPersistData_t* pRWNPData = pRadiCalData->pNP;
	bool retVal = true;

#if (OBJECT_DETECT_FEATURE == 1)
	// apply object detect cal to results
	int16_t* pObjectDetectDataX = pImageData + OBJECTDETECT_RESULT_OFFSET_X;
	int16_t* pObjectDetectDataY = pImageData + OBJECTDETECT_RESULT_OFFSET_Y;
	ObjectDetect_ApplyCalibration(&pRadiCalData->pRW->ObjectDetectData, pObjectDetectDataX, pObjectDetectDataY);
#endif

	GPIO_DEBUG_PIN_TOGGLE(RADICAL_DEBUG_GPIO,7)

	pRWNPData->NumPosTrackCells = 0;
	pRWNPData->NumNegTrackCells = 0;

	pRWNPData->NumPosSignalCells = 0;
	pRWNPData->NumNegSignalCells = 0;

	pRWNPData->GlobalCountBankBalance = 0;

	pRWNPData->FrameEventFlags = 0;
	pRWNPData->OOBCellCount = 0;

	pRWNPData->AbsCellDiffSum = 0;
	pRWNPData->AbsCellBankSum = 0;

	CreateNeighborMap(pRadiCalData, (int16_t*)pRadiCalData->pNP->pLastCellDiffs);

	if((pRWData->ControlFlags & RADICAL_CTRL__MAP_NONSENSE) != 0)
	{
		MapNonsense(pRadiCalData);
	}

	// per cell processing
	int16_t* pCurrentElement = pImageData;

	for (size_t y = 0; y < pRadiCalData->pRO->ImageSizeY; ++y)
	{
		for (size_t x = 0; x < pRadiCalData->pRO->ImageSizeX; ++x)
		{
			int32_t cellDiff = *pCurrentElement - IMAGE2D((int16_t*)pRWNPData->pReferences, pRadiCalData->pRO->ImageSizeY, y, x);

			uint32_t absCellDiff = Abs32(cellDiff);

			// note and count OOB cell
			if(absCellDiff > pRWData->ContactRange)
			{
				pRWNPData->OOBCellCount++;
			}

			if (absCellDiff < pRWData->SignalThreshold)
			{
				if (!DoIHaveTrackableNeighbor(pRadiCalData, x, y))
				{
					// no signal, low noise, increase confidence
					if (IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x) < pRWData->ConfidenceLimit)
						IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x)++;

					// integrate low signal into references with sign specific scalers
					int32_t adjustment = cellDiff < 0 ? pRWData->NegAdjScaler : pRWData->PosAdjScaler;
					adjustment *= cellDiff;
					adjustment >>= 8;
					IMAGE2D((int16_t*)pRWNPData->pReferences, pRadiCalData->pRO->ImageSizeY, y, x) += (short)adjustment;

					// update bank when references updated
					IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x) += (short)adjustment;
				}
			}
			else // we have a usable signal
			{
				// note column and row in signal map
				pRadiCalData->pNP->NeighborMapSignalX |= 1 << (pRadiCalData->pRO->ImageSizeX - 1 - x);
				pRadiCalData->pNP->NeighborMapSignalY |= 1 << y;

				// process cells for pos/neg track state
				if(cellDiff > pRWData->MinTrackThreshold)
				{
					pRWNPData->NumPosTrackCells++;
					pRWNPData->PosTrackCellSum += cellDiff;
				}
				else if(cellDiff < -(int16_t)pRWData->MinTrackThreshold)
				{
					pRWNPData->NumNegTrackCells++;
					pRWNPData->NegTrackCellSum += Abs32(cellDiff);
				}

				// if no confidence
				if (IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x) == 0)
				{
					if (absCellDiff <= pRWData->ContactRange)
					{
						// good contact range, increase confidence
						if (IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x) < pRWData->ConfidenceLimit)
							IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x)++;

						// if we're negative, adjust References
						if (cellDiff < 0)
						{
							int32_t scaledCellDiff = (int32_t)cellDiff * pRWData->NegSignalAdjScaler >> 8;

#if (OBJECT_DETECT_FEATURE == 1)
							//if (ObjectDetect_IsObjectDetected(pRWData->pObjectDetectData, &pObjectDetectDataX[x], &pObjectDetectDataY[y]))
							if (ObjectDetect_IsObjectDetected(&pRadiCalData->pRW->ObjectDetectData, &pObjectDetectDataX[x], &pObjectDetectDataY[y]))
							{
								scaledCellDiff = 0;
							}
#endif

							// update bank when references updated
							IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x) += scaledCellDiff;

							IMAGE2D((int16_t*)pRWNPData->pReferences, pRadiCalData->pRO->ImageSizeY, y, x) += scaledCellDiff;
						}
					}
					else // too big to be a contact
					{
						// decrease confidence
						if (IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x) > 1)
							IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x)--;
					}
				}
				// if we have previous frames with confidence
				else if (IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x) > 0)
				{
					// if this frame has in range data
					if (Abs32(cellDiff) <= pRWData->ContactRange)
					{
						if (cellDiff < 0)
						{
							// we don't like negative cellDiff, contacts are positive
							// decrease confidence, stable negative data will get removed at confidence <= 0
							if (IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x) > -pRWData->ConfidenceLimit)
								IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x)--;
						}
						else
						{
							if (cellDiff < pRWData->MinTrackThreshold)
							{
								// too low to track
								if (!DoIHaveTrackableNeighbor(pRadiCalData, x, y))
								{
									// if no neighbor found, assume rogue and adjust References
									IMAGE2D((int16_t*)pRWNPData->pReferences, pRadiCalData->pRO->ImageSizeY, y, x) += (short)pRWData->RogueAdjustment;

									// update bank when references updated
									IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x) += pRWData->RogueAdjustment;

									// decrease confidence
									if (IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x) > -pRWData->ConfidenceLimit)
										IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x)--;
								}
							}
							else // good contact signal
							{
								// increase confidence
								if (IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x) < pRWData->ConfidenceLimit)
									IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x)++;
							}
						}
					}
					else // cellDiff > ContactRange
					{
						// bad contact range, decrease confidence
						if (IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x) > 1)
							IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x)--;
					}
				}
				else // negative confidence, we've had successive frames with out of range data
				{
					// if this frame is also out of range
					if (absCellDiff > pRWData->ContactRange)
					{
						// update bank when references updated
						IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x) += *pCurrentElement - IMAGE2D((int16_t*)pRWNPData->pReferences, pRadiCalData->pRO->ImageSizeY, y, x);


						// noise or way out of range, keep re-setting References
						IMAGE2D((int16_t*)pRWNPData->pReferences, pRadiCalData->pRO->ImageSizeY, y, x) = *pCurrentElement;

						// noise per cell will lose out to confidence from more frequent in-range cell captures
					}
					else
					{
						// good contact range, increase confidence
						if (IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x) < pRWData->ConfidenceLimit)
							IMAGE2D((int8_t*)pRWNPData->pConfidenceLevels, pRadiCalData->pRO->ImageSizeY, y, x)++;
					}
				}
			}

			// assign processed value back to orignal result array
			*pCurrentElement = (short)cellDiff;

			// save off cell diff
			IMAGE2D((int16_t*)pRWNPData->pLastCellDiffs, pRadiCalData->pRO->ImageSizeY, y, x) = (short)cellDiff;

			// accumulate abs diffs above threshold into cell and bank sums
			if(absCellDiff >= pRWData->SumInclusionThreshold)
				pRWNPData->AbsCellDiffSum += absCellDiff;

			if(Abs32(IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x)) >= pRWData->SumInclusionThreshold)
				pRWNPData->AbsCellBankSum += Abs32(IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x));

			// add this cells bank to the global bank balance
			pRWNPData->GlobalCountBankBalance += IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x);

			// next elemnent
			pCurrentElement++;
		}
	}

	GPIO_DEBUG_PIN_TOGGLE(RADICAL_DEBUG_GPIO,2)

	// calculate NeighborMapStillCount
	if(pRWNPData->NeighborMapChecksum == pRWNPData->LastNeighborMapChecksum && pRWNPData->NeighborMapTrackableY != 0)
	{
		pRWNPData->NeighborMapStillCount++;
	}
	else
	{
		pRWNPData->NeighborMapStillCount = 0;
	}

	// process OOB frame count reset
	if((pRWData->ControlFlags & RADICAL_CTRL__OOB_FRAME_COUNT_RESET) != 0)
	{
		if(pRWNPData->OOBCellCount == 0)
		{
			pRWNPData->OOBFrameCount = 0;
		}
		else // OOB cells
		{
			// moving and no negative signal
			if( pRWNPData->NeighborMapStillCount == 0 &&
					pRWNPData->NumNegSignalCells == 0 )
			{
				pRWNPData->OOBFrameCount++;
			}
			else // still or neg signal
			{
				pRWNPData->OOBFrameCount = 0;
			}
		}

		// if too many OOB frames
		if(pRWNPData->OOBFrameCount > pRWData->OOBFrameCountMax)
		{
			pRWNPData->OOBFrameCount = 0;
			pRWNPData->FrameEventFlags |= RADICAL_EVENTS__OOB_FRAME_COUNT_RESET;
			//retVal = false; // indicate that we want fresh references (cal)

			// clip oob cells
			for (size_t y = 0; y < pRadiCalData->pRO->ImageSizeY; ++y)
			{
				for (size_t x = 0; x < pRadiCalData->pRO->ImageSizeX; ++x)
				{

					if(IMAGE2D((int16_t*)pRWNPData->pLastCellDiffs, pRadiCalData->pRO->ImageSizeY, y, x) > pRWData->ContactRange)
					{
						// shift references on OOB cells
						IMAGE2D((int16_t*)pRWNPData->pReferences, pRadiCalData->pRO->ImageSizeY, y, x) +=
								IMAGE2D((int16_t*)pRWNPData->pLastCellDiffs, pRadiCalData->pRO->ImageSizeY, y, x) - pRWData->ContactRange;
					}
				}
			}

		}
	}

	// if block OOB cells enabled
	if((pRWData->ControlFlags & RADICAL_CTRL__BLOCK_OOB_CELLS) != 0)
	{
		pCurrentElement = pImageData;

		for (size_t y = 0; y < pRadiCalData->pRO->ImageSizeY; ++y)
		{
			for (size_t x = 0; x < pRadiCalData->pRO->ImageSizeX; ++x)
			{
				if(IMAGE2D((int16_t*)pRWNPData->pLastCellDiffs, pRadiCalData->pRO->ImageSizeY, y, x) > pRWData->ContactRange)
				{
					*pCurrentElement = pRWData->ContactRange;
				}

				pCurrentElement++;
			}
		}
	}

	// process bank vs cell diff sums
	if((pRWData->ControlFlags & RADICAL_CTRL__BANK_SUM_EXCEEDS_DIFF_SUM_RESET) != 0)
	{
		if((int32_t)pRWNPData->AbsCellBankSum - (int32_t)pRWNPData->AbsCellDiffSum > 0)
		{
			if(pRWNPData->NeighborMapChecksum == pRWNPData->LastNeighborMapChecksum)
			{
				pRWNPData->LargerBankSumCount++;

				if(pRWNPData->LargerBankSumCount > pRWData->LargerBankSumCountMax)
				{
					pRWNPData->LargerBankSumCount = 0;

					pRWNPData->FrameEventFlags |= RADICAL_EVENTS__BANK_SUM_EXCEEDS_DIFF_SUM_RESET;
					retVal = false; // indicate that we want fresh references (cal)
				}
			}
			else
			{
				pRWNPData->LargerBankSumCount = 0;
			}
		}
		else
		{
			pRWNPData->LargerBankSumCount = 0;
		}
	}

	// process per cell pos/neg symmetry correct
	if((pRWData->ControlFlags & RADICAL_CTRL__CELL_POS_NEG_SYMMETRY_CORRECT) != 0)
	{
		bool bUpdated = false;

		// for all cells above signal threshold
		for (size_t y = 0; y < pRadiCalData->pRO->ImageSizeY; ++y)
		{
			for (size_t x = 0; x < pRadiCalData->pRO->ImageSizeX; ++x)
			{
				if(Abs32(IMAGE2D((int16_t*)pRWNPData->pLastCellDiffs, pRadiCalData->pRO->ImageSizeY, y, x)) > pRWData->SignalThreshold)
				{
					// if the sum of negative cell bank value and last cell value is smaller than threshold (basically they're exact opposites)
					if(IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x) < 0)
					{
						if(Abs32(IMAGE2D((int16_t*)pRWNPData->pLastCellDiffs, pRadiCalData->pRO->ImageSizeY, y, x)
								+ IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x)) < pRWData->SameSignalThreshold)
						{
							// likely small ungrounded data captured in references (water, NFC card)
							// assume so and push the cell's bank value back on to the reference and zero out the cell's bank value
							IMAGE2D((int16_t*)pRWNPData->pReferences, pRadiCalData->pRO->ImageSizeY, y, x) -= IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x);
							IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x) = 0;
							bUpdated = true;
						}
					}
				}
			}
		}

		if(bUpdated)
		{
			pRWNPData->FrameEventFlags |= RADICAL_EVENTS__CELL_POS_NEG_SYMMETRY_CORRECT;
		}
	}

	// process Count Banking
	if((pRWData->ControlFlags & RADICAL_CTRL__COUNT_BANK_ENABLE) != 0)
	{
		if((pRWNPData->GlobalCountBankBalance >> 8) < pRWData->NegBankErrorThreshold)
		{
			if(pRWNPData->NeighborMapChecksum == pRWNPData->LastNeighborMapChecksum)
			{
				pRWNPData->TrackWithNegBalanceCount++;
			}
			else
			{
				pRWNPData->TrackWithNegBalanceCount = 0;
			}

			if(pRWNPData->TrackWithNegBalanceCount > pRWData->NegBankTrackLimit)
			{
				pRWNPData->TrackWithNegBalanceCount = 0;

				pRWNPData->FrameEventFlags |= RADICAL_EVENTS__TRACK_NEG_BALANCE_TIMEOUT;
				retVal = false; // indicate that we want fresh references (cal)
			}
		}
		else
		{
			pRWNPData->TrackWithNegBalanceCount = 0;
		}
	}

	pRWNPData->LastNeighborMapChecksum = pRWNPData->NeighborMapChecksum;

	GPIO_DEBUG_PIN_TOGGLE(RADICAL_DEBUG_GPIO,2)

	// process Pos/Neg Track Bank Reset
	if((pRWData->ControlFlags & RADICAL_CTRL__POS_NEG_TRACK_BANK_RESET) != 0)
	{
		if(pRWNPData->NumPosTrackCells > 0 &&
			pRWNPData->NumNegTrackCells >= pRWNPData->NumPosTrackCells)
		{
			pRWNPData->FrameEventFlags |= RADICAL_EVENTS__POS_NEG_TRACK_BANK_RESET;

			// push abs of neg cell value to bank expecting it will soon cancel out with the neg cell value
			for (size_t y = 0; y < pRadiCalData->pRO->ImageSizeY; ++y)
			{
				for (size_t x = 0; x < pRadiCalData->pRO->ImageSizeX; ++x)
				{
					if(IMAGE2D((int16_t*)pRWNPData->pLastCellDiffs, pRadiCalData->pRO->ImageSizeY, y, x) < -pRWData->SignalThreshold &&
					   IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x) <
					   	   -IMAGE2D((int16_t*)pRWNPData->pLastCellDiffs, pRadiCalData->pRO->ImageSizeY, y, x))
					{
						IMAGE2D((int16_t*)pRWNPData->pCountBankValues, pRadiCalData->pRO->ImageSizeY, y, x) =
								-IMAGE2D((int16_t*)pRWNPData->pLastCellDiffs, pRadiCalData->pRO->ImageSizeY, y, x);
					}
				}
			}
		}
	}

	// process map still timeout reset
	if(pRWNPData->NeighborMapStillCount >= pRWData->NeighborMapStillCountMax )
	{
		pRWNPData->NeighborMapStillCount = 0;
		if((pRWData->ControlFlags & RADICAL_CTRL__MAP_STILL_TIMEOUT_RESET) != 0)
		{
			pRWNPData->FrameEventFlags |= RADICAL_EVENTS__MAP_STILL_TIMEOUT_RESET;
			retVal = false; // indicate that we want fresh references (cal)
		}
	}

	// process minimum frames between calibrations
	pRWNPData->FramesSinceLastCal++;

	if(pRWNPData->FramesSinceLastCal > pRWData->MinFramesPerCal)
		pRWNPData->FramesSinceLastCal = pRWData->MinFramesPerCal;

	if(retVal == false)
	{
		if(pRWNPData->FramesSinceLastCal >= pRWData->MinFramesPerCal)
		{
			pRWNPData->FramesSinceLastCal = 0;
		}
		else
		{
			pRWNPData->FrameEventFlags |= RADICAL_EVENTS__CAL_BLOCKED;
			retVal = true; // don't allow calibration
		}
	}

#if (OBJECT_DETECT_FEATURE == 1)
	// process object detect references
	ObjectDetect_UpdateCalibration(&pRadiCalData->pRW->ObjectDetectData,
			pObjectDetectDataX,	pObjectDetectDataY,
			pRWNPData->NeighborMapSignalX, pRWNPData->NeighborMapSignalY);
#endif
	GPIO_DEBUG_PIN_LOW(RADICAL_DEBUG_GPIO);

	return retVal;
}

//----------------------------------------------------------------------------
// neighbor map functions
//----------------------------------------------------------------------------

bool DoIHaveTrackableNeighbor(RadiCalData_t* pRadiCalData, uint8_t xIndex, uint8_t yIndex)
{
	return IMAGE2D((uint8_t*)pRadiCalData->pNP->pNeighborMap, pRadiCalData->pRO->ImageSizeY, yIndex, xIndex);
}

void ClearNeighborMap(RadiCalData_t* pRadiCalData)
{
	// clear map
	memset(pRadiCalData->pNP->pNeighborMap, 0, pRadiCalData->pRO->ImageSizeX * pRadiCalData->pRO->ImageSizeY * sizeof(uint8_t));
}

void MapNonsense(RadiCalData_t* pRadiCalData)
{
	// mark cells above signal threshold on rows with tracking signal
	for (int32_t y = 0; y < pRadiCalData->pRO->ImageSizeY; y++)
	{
		for (int32_t x = 0; x < pRadiCalData->pRO->ImageSizeX; x++)
		{
			if(IMAGE2D((uint8_t*)pRadiCalData->pNP->pNeighborMap, pRadiCalData->pRO->ImageSizeY, y, x) != 0)
			{
				for (int32_t x = 0; x < pRadiCalData->pRO->ImageSizeX; x++)
				{
					if(Abs32(IMAGE2D((int16_t*)pRadiCalData->pNP->pLastCellDiffs, pRadiCalData->pRO->ImageSizeY, y, x)) > pRadiCalData->pRW->SignalThreshold)
					{
						IMAGE2D((uint8_t*)pRadiCalData->pNP->pNeighborMap, pRadiCalData->pRO->ImageSizeY, y, x) = 1;
					}
				}
				break; // marked whole row, no need to continue looking in it
			}
		}
	}
}

void CreateNeighborMap(RadiCalData_t* pRadiCalData, const int16_t* pImageData)
{
	ClearNeighborMap(pRadiCalData);

	pRadiCalData->pNP->NeighborMapChecksum = 0;
	pRadiCalData->pNP->NeighborMapTrackableY = 0;
	pRadiCalData->pNP->NeighborMapTrackableX = 0;
	pRadiCalData->pNP->NeighborMapSignalX = 0;
	pRadiCalData->pNP->NeighborMapSignalY = 0;
	pRadiCalData->pNP->NeighborMapMaskX = 0;
	pRadiCalData->pNP->NeighborMapMaskY = 0;

	// add elements to neighbor map
	for (int32_t x = 0; x < pRadiCalData->pRO->ImageSizeX; x++)
	{
		for (int32_t y = 0; y < pRadiCalData->pRO->ImageSizeY; y++)
		{
			if(IMAGE2D((int16_t*)pImageData, pRadiCalData->pRO->ImageSizeY, y, x) >= pRadiCalData->pRW->MinTrackThreshold)
			{
				for(int32_t xi = -(int32_t)pRadiCalData->pRW->NeighborSizeX; xi <= (int32_t)pRadiCalData->pRW->NeighborSizeX; ++xi)
				{
					for(int32_t yi = -(int32_t)pRadiCalData->pRW->NeighborSizeY; yi <= (int32_t)pRadiCalData->pRW->NeighborSizeY; ++yi)
					{
						if((x + xi >= 0) && (x + xi < pRadiCalData->pRO->ImageSizeX) &&
						   (y + yi >= 0) && (y + yi < pRadiCalData->pRO->ImageSizeY))
						{
							IMAGE2D((uint8_t*)pRadiCalData->pNP->pNeighborMap, pRadiCalData->pRO->ImageSizeY, y + yi, x + xi) = 1;
						}
					}
				}

				// update checksum
				pRadiCalData->pNP->NeighborMapChecksum += x + y + 1;

				// update trackable
				pRadiCalData->pNP->NeighborMapTrackableY++;
				pRadiCalData->pNP->NeighborMapTrackableX++;
			}
		}
	}

	GPIO_DEBUG_PIN_TOGGLE(RADICAL_DEBUG_GPIO,2)
}

#endif // RADICAL_DEL_GORDO
