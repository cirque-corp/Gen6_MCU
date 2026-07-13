
#include <stddef.h>
#include <stdint.h>

#include "Utils.h"
#include "BalancedCombiner.h"

void BalancedCombiner_CombineMeas(BalancedCombinerInfo_t *pInfo, int16_t *pSource, int16_t *pResults)
{
    BalancedCombiner_PlaceSegments(pInfo, pSource);
    BalancedCombiner_AveragePairs(pInfo, pResults);
}

void BalancedCombiner_PlaceSegments(BalancedCombinerInfo_t *pInfo, int16_t *pSource)
{
    for (uint16_t i = 0; i < pInfo->numSegmentInfos; ++i)
    {
        for (uint16_t j = 0; j < pInfo->pSegmentInfos[i].size; ++j)
        {
            pInfo->pBalancedPairs[(pInfo->pSegmentInfos[i].targetSet * pInfo->numResultsPerSet) +
								  pInfo->pSegmentInfos[i].targetIndex + j] =
            		pSource[pInfo->pSegmentInfos[i].startIndex + j];
        }
    }
}

void BalancedCombiner_AveragePairs(BalancedCombinerInfo_t *pInfo, int16_t *pResults)
{
    for (size_t i = 0; i < pInfo->numResultsPerSet; ++i)
    {
        pResults[i] = (int16_t)((pInfo->pBalancedPairs[i] + pInfo->pBalancedPairs[pInfo->numResultsPerSet + i]) >> 1);
    }
}

void BalancedCombiner_Gen1CSet(BalancedCombinerInfo_t *pInfo, int16_t *pSet1, int16_t *pSet2, int16_t *pResultSet)
{
	// figure out which set to use
	int16_t balancedDataPeakVal = 0;
	int16_t balancedDataPeakSide = 0;

	int16_t *pSets[] = { pSet1, pSet2 };
	for (int16_t side = 0; side < 2; ++side)
	{
		for (size_t x = 0; x < pInfo->numResultsPerSet; ++x)
		{
			if (Abs32(pSets[side][x]) > (uint32_t)balancedDataPeakVal)
			{
				balancedDataPeakVal = AbsWithBoundsClippingI16(pSets[side][x]);
				balancedDataPeakSide = side;
			}
		}
	}

	// use data only from peak side
	for (int x = 0; x < pInfo->numResultsPerSet; ++x)
	{
		pResultSet[x] = AbsWithBoundsClippingI16(pSets[balancedDataPeakSide][x]);
	}

	// normalize balanced data
	if(pInfo->normalizationTarget > 0)
	{
		for (int x = 0; x < pInfo->numResultsPerSet; ++x)
		{
			pResultSet[x] = (int16_t)((balancedDataPeakVal < pInfo->minimumPeakForNormalization) ?
				0 : (int32_t)pResultSet[x] * pInfo->normalizationTarget / balancedDataPeakVal);
		}
	}
}

