
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "ObjectDetect.h"
#include "RadiCal.h"
#include "Utils.h"

#include "DebugGPIO.h"

// Local functions

/**
 * Loop for processing each cell
 *
 * @param [in,out] pRadiCalData   Information describing the RadiCal data
 * @param [in]     pRWData        Information describing RadiCal's read-write data
 * @param [in,out] pRWNPData      Information describing RadiCal's non-persistent data
 * @param [in,out] pImageData     Information describing the image.
 * @param [in]     nfcWasDetected True if the NFC detect pin was asserted during the previous measurement
 */
void PerCellProcessing(RadiCalData_t* pRadiCalData, const RadiCalRWData_t* pRWData, RadiCalNonPersistData_t* pRWNPData, int16_t* pImageData
#if (NFC_DETECT == 1) && (RADICAL_NFC_PIN_PREVENTS_SIGNAL_INTEGRATION == 1)
    ,
    bool nfcWasDetected
#endif
    );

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

void RadiCal_Init(RadiCalData_t* pRadiCalData)
{
	GPIO_DEBUG_PIN_OUTPUT_ENABLE(RADICAL_DEBUG_GPIO)
	GPIO_DEBUG_PIN_LOW(RADICAL_DEBUG_GPIO)

	GPIO_DEBUG_PIN_TOGGLE(RADICAL_DEBUG_GPIO,3)

	memset(pRadiCalData->pNP, 0, sizeof(RadiCalNonPersistData_t));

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
	memset(pRadiCalData->pNP, 0, sizeof(RadiCalNonPersistData_t));

	// set references to current image values
	for (size_t y = 0; y < RADICAL_IMAGE_SIZE_Y; ++y)
	{
		for (size_t x = 0; x < RADICAL_IMAGE_SIZE_X; ++x)
		{
			pRadiCalData->pNP->references[x][y] = *pCurrentElement;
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

	// clear last cell diffs if there's a global offset issue
	if((pRadiCalData->pNP->frameEventFlags & RADICAL_EVENTS__GLOBAL_OFFSET_ISSUE_DETECTED) != 0)
	{
		memset(pRadiCalData->pNP->lastCellDiffs, 0, sizeof(Image2D_i16));
		pRadiCalData->pNP->frameEventFlags &= (uint8_t)~RADICAL_EVENTS__GLOBAL_OFFSET_ISSUE_DETECTED;
	}

	// compute average offset
	int32_t avgOffset = 0;
	int16_t* pCurrentElement = pImageData;

	// compute average offset
	for (size_t y = 0; y < RADICAL_IMAGE_SIZE_Y; ++y)
	{
		for (size_t x = 0; x < RADICAL_IMAGE_SIZE_X; ++x)
		{
			avgOffset += *pCurrentElement - (pRadiCalData->pNP->references[x][y] + pRadiCalData->pNP->lastCellDiffs[x][y]);
			pCurrentElement++;
		}
	}

	avgOffset /= RADICAL_IMAGE_SIZE_X * RADICAL_IMAGE_SIZE_Y;

	// limit global offset allowed per frame
	int32_t offsetLimit = pRadiCalData->pRW->globalOffsetLimit;
	if(avgOffset > offsetLimit) avgOffset = offsetLimit;
	if(avgOffset < -offsetLimit) avgOffset = -offsetLimit;

	// apply average offset
	for (size_t y = 0; y < RADICAL_IMAGE_SIZE_Y; ++y)
	{
		for (size_t x = 0; x < RADICAL_IMAGE_SIZE_X; ++x)
		{
			pRadiCalData->pNP->references[x][y] += (int16_t)avgOffset;
		}
	}

#if (OBJECT_DETECT_FEATURE == 1)
	// update object detect global offsets
	int16_t* pObjectDetectDataX = pImageData + OBJECTDETECT_RESULT_OFFSET_X;
	int16_t* pObjectDetectDataY = pImageData + OBJECTDETECT_RESULT_OFFSET_Y;
	ObjectDetect_GlobalOffsetAdjust(&pRadiCalData->pRW->ObjectDetectData, pObjectDetectDataX, pObjectDetectDataY);
#endif

	//save off last applied EF offset
	pRadiCalData->pNP->efOffset = (int16_t)avgOffset;

	GPIO_DEBUG_PIN_LOW(RADICAL_DEBUG_GPIO);
}

bool RadiCal_Process(RadiCalData_t* pRadiCalData, int16_t* pImageData
#if (NFC_DETECT == 1) && (RADICAL_NFC_PIN_PREVENTS_SIGNAL_INTEGRATION == 1)
    ,
    bool nfcWasDetected
#endif
    )
{
	RadiCalRWData_t* pRWData = pRadiCalData->pRW;
	RadiCalNonPersistData_t* pRWNPData = pRadiCalData->pNP;
	bool retVal = true;

	// handle global offset issues before processing.
	if((pRWNPData->frameEventFlags & RADICAL_EVENTS__GLOBAL_OFFSET_ISSUE_DETECTED) != 0)
	{
		RadiCal_GlobalOffsetAdjust(pRadiCalData, pImageData);
	}

#if (OBJECT_DETECT_FEATURE == 1)
	// apply object detect cal to results
	int16_t* pObjectDetectDataX = pImageData + OBJECTDETECT_RESULT_OFFSET_X;
	int16_t* pObjectDetectDataY = pImageData + OBJECTDETECT_RESULT_OFFSET_Y;
	ObjectDetect_ApplyCalibration(&pRadiCalData->pRW->ObjectDetectData, pObjectDetectDataX, pObjectDetectDataY);
#endif

	GPIO_DEBUG_PIN_TOGGLE(RADICAL_DEBUG_GPIO,7)

	pRWNPData->numPosTrackCells = 0;
	pRWNPData->numNegTrackCells = 0;

	pRWNPData->numPosSignalCells = 0;
	pRWNPData->numNegSignalCells = 0;

	pRWNPData->globalCountBankBalance = 0;

	pRWNPData->frameEventFlags = 0;
	pRWNPData->oobCellCount = 0;

	pRWNPData->absCellDiffSum = 0;
	pRWNPData->absCellBankSum = 0;

	CreateNeighborMap(pRadiCalData, (int16_t*)pRadiCalData->pNP->lastCellDiffs);

	if((pRWData->controlFlags & RADICAL_CTRL__MAP_NONSENSE) != 0)
	{
		MapNonsense(pRadiCalData);
	}

	PerCellProcessing(pRadiCalData, pRWData, pRWNPData, pImageData
#if (NFC_DETECT == 1) && (RADICAL_NFC_PIN_PREVENTS_SIGNAL_INTEGRATION == 1)
        ,
        nfcWasDetected
#endif
    );

	GPIO_DEBUG_PIN_TOGGLE(RADICAL_DEBUG_GPIO,2)

	// calculate NeighborMapStillCount
	if(pRWNPData->neighborMapChecksum == pRWNPData->lastNeighborMapChecksum && pRWNPData->neighborMapTrackableY != 0)
	{
		pRWNPData->neighborMapStillCount++;
	}
	else
	{
		pRWNPData->neighborMapStillCount = 0;
	}

	// process OOB frame count reset
	if((pRWData->controlFlags & RADICAL_CTRL__OOB_FRAME_COUNT_RESET) != 0)
	{
		if(pRWNPData->oobCellCount == 0)
		{
			pRWNPData->oobFrameCount = 0;
		}
		else // OOB cells
		{
			// moving and no negative signal
			if( pRWNPData->neighborMapStillCount == 0 &&
					pRWNPData->numNegSignalCells == 0 )
			{
				pRWNPData->oobFrameCount++;
			}
			else // still or neg signal
			{
				pRWNPData->oobFrameCount = 0;
			}
		}

		// if too many OOB frames
		if(pRWNPData->oobFrameCount > pRWData->oobFrameCountMax)
		{
			pRWNPData->oobFrameCount = 0;
			pRWNPData->frameEventFlags |= RADICAL_EVENTS__OOB_FRAME_COUNT_RESET;
			//retVal = false; // indicate that we want fresh references (cal)

			// clip oob cells
			for (size_t y = 0; y < RADICAL_IMAGE_SIZE_Y; ++y)
			{
				for (size_t x = 0; x < RADICAL_IMAGE_SIZE_X; ++x)
				{
					//if(abs(pRWNPData->lastCellDiffs[x][y]) > pRWData->contactRange)
					if(pRWNPData->lastCellDiffs[x][y] > pRWData->contactRange)
					{
						// shift references on OOB cells
						pRWNPData->references[x][y] += (int16_t)(pRWNPData->lastCellDiffs[x][y] - pRWData->contactRange);
						// update bank when references updated
						//pRWNPData->countBankValues[x][y] -= pRWData->contactRange - pRWNPData->lastCellDiffs[x][y];
					}
				}
			}

		}
	}

	// if block OOB cells enabled
	if((pRWData->controlFlags & RADICAL_CTRL__BLOCK_OOB_CELLS) != 0)
	{
		int16_t* pCurrentElement = pImageData;

		for (size_t y = 0; y < RADICAL_IMAGE_SIZE_Y; ++y)
		{
			for (size_t x = 0; x < RADICAL_IMAGE_SIZE_X; ++x)
			{
				if(pRWNPData->lastCellDiffs[x][y] > pRWData->contactRange)
				{
					*pCurrentElement = (int16_t)pRWData->contactRange;
				}

				pCurrentElement++;
			}
		}
	}

	// process bank vs cell diff sums
	if((pRWData->controlFlags & RADICAL_CTRL__BANK_SUM_EXCEEDS_DIFF_SUM_RESET) != 0)
	{
		if((int32_t)pRWNPData->absCellBankSum - (int32_t)pRWNPData->absCellDiffSum > 0)
		{
			if(pRWNPData->neighborMapChecksum == pRWNPData->lastNeighborMapChecksum)
			{
				pRWNPData->largerBankSumCount++;

				if(pRWNPData->largerBankSumCount > pRWData->largerBankSumCountMax)
				{
					pRWNPData->largerBankSumCount = 0;

					pRWNPData->frameEventFlags |= RADICAL_EVENTS__BANK_SUM_EXCEEDS_DIFF_SUM_RESET;
					retVal = false; // indicate that we want fresh references (cal)
				}
			}
			else
			{
				pRWNPData->largerBankSumCount = 0;
			}
		}
		else
		{
			pRWNPData->largerBankSumCount = 0;
		}
	}

	// process per cell pos/neg symmetry correct
	if((pRWData->controlFlags & RADICAL_CTRL__CELL_POS_NEG_SYMMETRY_CORRECT) != 0)
	{
		bool bUpdated = false;

		// for all cells above signal threshold
		for (size_t y = 0; y < RADICAL_IMAGE_SIZE_Y; ++y)
		{
			for (size_t x = 0; x < RADICAL_IMAGE_SIZE_X; ++x)
			{
				if(abs(pRWNPData->lastCellDiffs[x][y]) > pRWData->signalThreshold)
				{
					// if the sum of negative cell bank value and last cell value is smaller than threshold (basically they're exact opposites)
					if(pRWNPData->countBankValues[x][y] < 0)
					{
						if(abs(pRWNPData->lastCellDiffs[x][y] + pRWNPData->countBankValues[x][y]) < pRWData->sameSignalThreshold)
						{
							// likely small ungrounded data captured in references (water, NFC card)
							// assume so and push the cell's bank value back on to the reference and zero out the cell's bank value
							pRWNPData->references[x][y] -= pRWNPData->countBankValues[x][y];
							pRWNPData->countBankValues[x][y] = 0;
							bUpdated = true;
						}
					}
				}
			}
		}

		if(bUpdated)
		{
			pRWNPData->frameEventFlags |= RADICAL_EVENTS__CELL_POS_NEG_SYMMETRY_CORRECT;
		}
	}

	// process Count Banking
	if((pRWData->controlFlags & RADICAL_CTRL__COUNT_BANK_ENABLE) != 0)
	{
		if((pRWNPData->globalCountBankBalance >> 8) < pRWData->negBankErrorThreshold)
		{
			if(pRWNPData->neighborMapChecksum == pRWNPData->lastNeighborMapChecksum)
			{
				pRWNPData->trackWithNegBalanceCount++;
			}
			else
			{
				pRWNPData->trackWithNegBalanceCount = 0;
			}

			if(pRWNPData->trackWithNegBalanceCount > pRWData->negBankTrackLimit)
			{
				pRWNPData->trackWithNegBalanceCount = 0;

				pRWNPData->frameEventFlags |= RADICAL_EVENTS__TRACK_NEG_BALANCE_TIMEOUT;
				retVal = false; // indicate that we want fresh references (cal)
			}
		}
		else
		{
			pRWNPData->trackWithNegBalanceCount = 0;
		}
	}

	pRWNPData->lastNeighborMapChecksum = pRWNPData->neighborMapChecksum;

	GPIO_DEBUG_PIN_TOGGLE(RADICAL_DEBUG_GPIO,2)

	// process Pos/Neg Track Bank Reset
	if((pRWData->controlFlags & RADICAL_CTRL__POS_NEG_TRACK_BANK_RESET) != 0)
	{
		if(pRWNPData->numPosTrackCells > 0 &&
			pRWNPData->numNegTrackCells >= pRWNPData->numPosTrackCells)
		{
			pRWNPData->frameEventFlags |= RADICAL_EVENTS__POS_NEG_TRACK_BANK_RESET;

			// push abs of neg cell value to bank expecting it will soon cancel out with the neg cell value
			for (size_t y = 0; y < RADICAL_IMAGE_SIZE_Y; ++y)
			{
				for (size_t x = 0; x < RADICAL_IMAGE_SIZE_X; ++x)
				{
					if(pRWNPData->lastCellDiffs[x][y] < -pRWData->signalThreshold &&
						pRWNPData->countBankValues[x][y] < -pRWNPData->lastCellDiffs[x][y])
					{
						pRWNPData->countBankValues[x][y] = -pRWNPData->lastCellDiffs[x][y];
					}
				}
			}
		}
	}

	// process map still timeout reset
	if(pRWNPData->neighborMapStillCount >= pRWData->neighborMapStillCountMax )
	{
		pRWNPData->neighborMapStillCount = 0;
		if((pRWData->controlFlags & RADICAL_CTRL__MAP_STILL_TIMEOUT_RESET) != 0)
		{
			pRWNPData->frameEventFlags |= RADICAL_EVENTS__MAP_STILL_TIMEOUT_RESET;
			retVal = false; // indicate that we want fresh references (cal)
		}
	}

	// check for global offset issues
	if((pRWData->controlFlags & RADICAL_CTRL__GLOBAL_OFFSET_SELF_CORRECT) != 0)
	{
		uint32_t requiredCells = RADICAL_IMAGE_SIZE_X * RADICAL_IMAGE_SIZE_Y - RADICAL_GLOBAL_OFFSET_CELL_ALLOWANCE;

		if(pRWNPData->numPosSignalCells >= requiredCells ||
		   pRWNPData->numNegSignalCells >= requiredCells)
		{
			pRWNPData->frameEventFlags |= RADICAL_EVENTS__GLOBAL_OFFSET_ISSUE_DETECTED;
		}
	}

	// process minimum frames between calibrations
	pRWNPData->framesSinceLastCal++;

	if(pRWNPData->framesSinceLastCal > pRWData->minFramesPerCal)
		pRWNPData->framesSinceLastCal = pRWData->minFramesPerCal;

	if(retVal == false)
	{
		if(pRWNPData->framesSinceLastCal >= pRWData->minFramesPerCal)
		{
			pRWNPData->framesSinceLastCal = 0;
		}
		else
		{
			pRWNPData->frameEventFlags |= RADICAL_EVENTS__CAL_BLOCKED;
			retVal = true; // don't allow calibration
		}
	}

#if (OBJECT_DETECT_FEATURE == 1)
	// process object detect references
	ObjectDetect_UpdateCalibration(&pRadiCalData->pRW->ObjectDetectData,
			pObjectDetectDataX,	pObjectDetectDataY,
			pRWNPData->neighborMapSignalX, pRWNPData->neighborMapSignalY);
#endif
	GPIO_DEBUG_PIN_LOW(RADICAL_DEBUG_GPIO);

	return retVal;
}


void PerCellProcessing(RadiCalData_t* pRadiCalData, const RadiCalRWData_t* pRWData, RadiCalNonPersistData_t* pRWNPData, int16_t* pImageData
#if (NFC_DETECT == 1) && (RADICAL_NFC_PIN_PREVENTS_SIGNAL_INTEGRATION == 1)
    ,
    bool nfcWasDetected
#endif
    )
{
#if (OBJECT_DETECT_FEATURE == 1)
    int16_t* pObjectDetectDataX = pImageData + OBJECTDETECT_RESULT_OFFSET_X;
    int16_t* pObjectDetectDataY = pImageData + OBJECTDETECT_RESULT_OFFSET_Y;
#endif

    int16_t* pCurrentElement = pImageData;
    for (uint8_t y = 0; y < RADICAL_IMAGE_SIZE_Y; ++y)
    {
        for (uint8_t x = 0; x < RADICAL_IMAGE_SIZE_X; ++x)
        {
            int32_t cellDiff = *pCurrentElement - pRWNPData->references[x][y];
            int32_t absCellDiff = abs(cellDiff);

            // note and count OOB cell
            if(absCellDiff > pRWData->contactRange)
            {
                pRWNPData->oobCellCount++;
            }

            if (absCellDiff < pRWData->signalThreshold)
            {
#if (NFC_DETECT == 1) && (RADICAL_NFC_PIN_PREVENTS_SIGNAL_INTEGRATION == 1)
                // Skip small signal integration while NFC is active
                if (!nfcWasDetected)
                {
                    if (!DoIHaveTrackableNeighbor(pRadiCalData, x, y))
                    {
                        // no signal, low noise, increase confidence
                        if (pRWNPData->confidenceLevels[x][y] < pRWData->confidenceLimit)
                            pRWNPData->confidenceLevels[x][y]++;

                        // integrate low signal into references with sign specific scalers
                        int32_t adjustment = cellDiff < 0 ? pRWData->negAdjScaler : pRWData->posAdjScaler;
                        adjustment *= cellDiff;
                        adjustment >>= 8;
                        pRWNPData->references[x][y] += (short)adjustment;

                        // update bank when references updated
                        pRWNPData->countBankValues[x][y] += (short)adjustment;
                    }
                }
#else
                if (!DoIHaveTrackableNeighbor(pRadiCalData, x, y))
                {
                    // no signal, low noise, increase confidence
                    if (pRWNPData->confidenceLevels[x][y] < pRWData->confidenceLimit)
                        pRWNPData->confidenceLevels[x][y]++;

                    // integrate low signal into references with sign specific scalers
                    int32_t adjustment = cellDiff < 0 ? pRWData->negAdjScaler : pRWData->posAdjScaler;
                    adjustment *= cellDiff;
                    adjustment >>= 8;
                    pRWNPData->references[x][y] += (short)adjustment;

                    // update bank when references updated
                    pRWNPData->countBankValues[x][y] += (short)adjustment;
                }
#endif //RADICAL_NFC_PIN_PREVENTS_SIGNAL_INTEGRATION
            }
            else // we have a usable signal
            {
                if(cellDiff > 0)
                {
                    pRWNPData->numPosSignalCells++;
                }
                else
                {
                    pRWNPData->numNegSignalCells++;
                }

                // note column and row in signal map
                pRadiCalData->pNP->neighborMapSignalX |= 1 << (RADICAL_IMAGE_SIZE_X - 1 - x);
                pRadiCalData->pNP->neighborMapSignalY |= 1 << y;

                // process cells for pos/neg track state
                if(cellDiff > pRWData->minTrackThreshold)
                {
                    pRWNPData->numPosTrackCells++;
                    pRWNPData->PosTrackCellSum += (uint16_t)cellDiff;
                }
                else if(cellDiff < -(int16_t)pRWData->minTrackThreshold)
                {
                    pRWNPData->numNegTrackCells++;
                    pRWNPData->negTrackCellSum += AbsWithBoundsClippingU16(cellDiff);
                }

                // if no confidence
                if (pRWNPData->confidenceLevels[x][y] == 0)
                {
                    if (absCellDiff <= pRWData->contactRange)
                    {
                        // good contact range, increase confidence
                        if (pRWNPData->confidenceLevels[x][y] < pRWData->confidenceLimit)
                            pRWNPData->confidenceLevels[x][y]++;

#if (NFC_DETECT == 1) && (RADICAL_NFC_PIN_PREVENTS_SIGNAL_INTEGRATION == 1)
                        // Skip large negative signal integration while NFC is active
                        if (!nfcWasDetected)
                        {
                            // if we're negative, adjust References
                            if (cellDiff < 0)
                            {
                                int32_t scaledCellDiff = (int32_t)cellDiff * pRWData->negSignalAdjScaler >> 8;

#if (OBJECT_DETECT_FEATURE == 1)
                                //if (ObjectDetect_IsObjectDetected(pRWData->pObjectDetectData, &pObjectDetectDataX[x], &pObjectDetectDataY[y]))
                                if (ObjectDetect_IsObjectDetected(&pRadiCalData->pRW->ObjectDetectData, &pObjectDetectDataX[x], &pObjectDetectDataY[y]))
                                {
                                    scaledCellDiff = 0;
                                }
#endif

                                // update bank when references updated
                                pRWNPData->countBankValues[x][y] += (int16_t)scaledCellDiff;

                                //pRWNPData->references[x][y] = *pCurrentElement;
                                pRWNPData->references[x][y] += (int16_t)scaledCellDiff;
                            }
                        }
#else
                        // if we're negative, adjust References
                        if (cellDiff < 0)
                        {
                            int32_t scaledCellDiff = (int32_t)cellDiff * pRWData->negSignalAdjScaler >> 8;

#if (OBJECT_DETECT_FEATURE == 1)
                            //if (ObjectDetect_IsObjectDetected(pRWData->pObjectDetectData, &pObjectDetectDataX[x], &pObjectDetectDataY[y]))
                            if (ObjectDetect_IsObjectDetected(&pRadiCalData->pRW->ObjectDetectData, &pObjectDetectDataX[x], &pObjectDetectDataY[y]))
                            {
                                scaledCellDiff = 0;
                            }
#endif

                            // update bank when references updated
                            pRWNPData->countBankValues[x][y] += (int16_t)scaledCellDiff;

                            //pRWNPData->references[x][y] = *pCurrentElement;
                            pRWNPData->references[x][y] += (int16_t)scaledCellDiff;
                        }
#endif //RADICAL_NFC_PIN_PREVENTS_SIGNAL_INTEGRATION
                    }
                    else // too big to be a contact
                    {
                        // decrease confidence
                        if (pRWNPData->confidenceLevels[x][y] > 1)
                            pRWNPData->confidenceLevels[x][y]--;
                    }
                }
                // if we have previous frames with confidence
                else if (pRWNPData->confidenceLevels[x][y] > 0)
                {
                    // if this frame has in range data
                    if (abs(cellDiff) <= pRWData->contactRange)
                    {
                        if (cellDiff < 0)
                        {
                            // we don't like negative cellDiff, contacts are positive
                            // decrease confidence, stable negative data will get removed at confidence <= 0
                            if (pRWNPData->confidenceLevels[x][y] > -pRWData->confidenceLimit)
                                pRWNPData->confidenceLevels[x][y]--;
                        }
                        else
                        {
                            if (cellDiff < pRWData->minTrackThreshold)
                            {
                                // too low to track
                                if (!DoIHaveTrackableNeighbor(pRadiCalData, x, y))
                                {

#if (OBJECT_DETECT_FEATURE == 1)
                                    if (!ObjectDetect_IsObjectDetected(&pRadiCalData->pRW->ObjectDetectData, &pObjectDetectDataX[x], &pObjectDetectDataY[y]))
                                    {
                                        // if no neighbor found and no object detected, assume rogue and adjust References
                                        pRWNPData->references[x][y] += (short)pRWData->rogueAdjustment;
                                    }
#else
                                    // if no neighbor found, assume rogue and adjust References
                                    pRWNPData->references[x][y] += (short)pRWData->rogueAdjustment;
#endif // OBJECT_DETECT_FEATURE

                                    // update bank when references updated
                                    pRWNPData->countBankValues[x][y] += (int16_t)pRWData->rogueAdjustment;

                                    // decrease confidence
                                    if (pRWNPData->confidenceLevels[x][y] > -pRWData->confidenceLimit)
                                        pRWNPData->confidenceLevels[x][y]--;
                                }
                            }
                            else // good contact signal
                            {
                                // increase confidence
                                if (pRWNPData->confidenceLevels[x][y] < pRWData->confidenceLimit)
                                    pRWNPData->confidenceLevels[x][y]++;
                            }
                        }
                    }
                    else // cellDiff > ContactRange
                    {
                        // bad contact range, decrease confidence
                        if (pRWNPData->confidenceLevels[x][y] > 1)
                            pRWNPData->confidenceLevels[x][y]--;
                    }
                }
                else // negative confidence, we've had successive frames with out of range data
                {
                    // if this frame is also out of range
                    if (absCellDiff > pRWData->contactRange)
                    {
                        // update bank when references updated
                        pRWNPData->countBankValues[x][y] += (int16_t)(*pCurrentElement - pRWNPData->references[x][y]);

                        // noise or way out of range, keep re-setting References
                        pRWNPData->references[x][y] = *pCurrentElement;

                        // noise per cell will lose out to confidence from more frequent in-range cell captures
                    }
                    else
                    {
                        // good contact range, increase confidence
                        if (pRWNPData->confidenceLevels[x][y] < pRWData->confidenceLimit)
                            pRWNPData->confidenceLevels[x][y]++;
                    }
                }
            }

            // assign processed value back to orignal result array
            *pCurrentElement = (short)cellDiff;

            // save off cell diff
            pRWNPData->lastCellDiffs[x][y] = (short)cellDiff;

            // accumulate abs diffs above threshold into cell and bank sums
            if(absCellDiff >= pRWData->sumInclusionThreshold)
                pRWNPData->absCellDiffSum += (uint32_t)absCellDiff;

            if(abs(pRWNPData->countBankValues[x][y]) >= pRWData->sumInclusionThreshold)
                pRWNPData->absCellBankSum += (uint32_t)abs(pRWNPData->countBankValues[x][y]);

            // add this cells bank to the global bank balance
            pRWNPData->globalCountBankBalance += pRWNPData->countBankValues[x][y];

            // next element
            pCurrentElement++;
        }
    }
}

//----------------------------------------------------------------------------
// neighbor map functions
//----------------------------------------------------------------------------

bool DoIHaveTrackableNeighbor(RadiCalData_t* pRadiCalData, uint8_t xIndex, uint8_t yIndex)
{
	return (pRadiCalData->pNP->neighborMap[xIndex] & (1 << yIndex)) != 0;
}

void ClearNeighborMap(RadiCalData_t* pRadiCalData)
{
	// clear map
	for (size_t i = 0; i < RADICAL_IMAGE_SIZE_X; ++i)
	{
		pRadiCalData->pNP->neighborMap[i] = 0;
	}
}

void MapNonsense(RadiCalData_t* pRadiCalData)
{
	// mark cells above signal threshold on rows with tracking signal
	for (int32_t y = 0; y < RADICAL_IMAGE_SIZE_Y; y++)
	{
		//if(((1 << y) & pRadiCalData->pNP->neighborMapTrackableY) != 0)
		if(((1 << y) & pRadiCalData->pNP->neighborMapMaskY) != 0)
		{
			for (int32_t x = 0; x < RADICAL_IMAGE_SIZE_X; x++)
			{
				//if(pRadiCalData->pNP->lastCellDiffs[x][y] > pRadiCalData->pRW->SignalThreshold)
				if(abs(pRadiCalData->pNP->lastCellDiffs[x][y]) > pRadiCalData->pRW->signalThreshold)
				{
					pRadiCalData->pNP->neighborMap[x] |= 1 << y;
				}
			}
		}
	}
}

void CreateNeighborMap(RadiCalData_t* pRadiCalData, const int16_t* pImageData)
{
	ClearNeighborMap(pRadiCalData);

	const int16_t* pCurrentElement = pImageData;

	uint32_t maskY = (1u << (pRadiCalData->pRW->neighborSizeY * 2u + 1u)) - 1u;

	pRadiCalData->pNP->neighborMapChecksum = 0;
	pRadiCalData->pNP->neighborMapTrackableY = 0;
	pRadiCalData->pNP->neighborMapTrackableX = 0;
	pRadiCalData->pNP->neighborMapSignalX = 0;
	pRadiCalData->pNP->neighborMapSignalY = 0;
	pRadiCalData->pNP->neighborMapMaskX = 0;
	pRadiCalData->pNP->neighborMapMaskY = 0;

	// add elements to neighbor map
	for (int32_t x = 0; x < RADICAL_IMAGE_SIZE_X; x++)
	{
		pRadiCalData->pNP->neighborMapTrackableX <<= 1;

		for (int32_t y = 0; y < RADICAL_IMAGE_SIZE_Y; y++)
		{
			if(*pCurrentElement >= pRadiCalData->pRW->minTrackThreshold)
			{
				uint32_t postOffsetMask = y >= pRadiCalData->pRW->neighborSizeY ?
						maskY << (y - pRadiCalData->pRW->neighborSizeY) :
						maskY >> (pRadiCalData->pRW->neighborSizeY - y);

				for(int32_t q = -(int32_t)pRadiCalData->pRW->neighborSizeX; q <= (int32_t)pRadiCalData->pRW->neighborSizeX; ++q)
				{
					if((x + q >= 0) && (x + q < RADICAL_IMAGE_SIZE_X))
					{
						pRadiCalData->pNP->neighborMap[x + q] |= (uint32_t)postOffsetMask;

						pRadiCalData->pNP->neighborMapTrackableX |= 1;
					}
				}

				pRadiCalData->pNP->neighborMapTrackableY |= 1 << y;
			}

			pCurrentElement++;
		}

		// update checksum
		pRadiCalData->pNP->neighborMapChecksum += pRadiCalData->pNP->neighborMap[x];

		// update neighbor map 1d Y mask data
		pRadiCalData->pNP->neighborMapMaskY |= pRadiCalData->pNP->neighborMap[x];
	}

	// update neighbor map 1d X mask data
	for (int32_t x = 0; x < RADICAL_IMAGE_SIZE_X; x++)
	{
		if (pRadiCalData->pNP->neighborMap[x] != 0)
		{
			pRadiCalData->pNP->neighborMapMaskX |= 1 << (RADICAL_IMAGE_SIZE_X - 1 - x);
		}
	}


	GPIO_DEBUG_PIN_TOGGLE(RADICAL_DEBUG_GPIO,2)
}

