
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "QuickMeasView.h"
#include "QuickMeasViewDataControl.h"

#include "AxisSwap.h"

void AxisSwap_ProcessMeas(AxisSwapInfo_t* pInfo, int16_t* pCombBal0Results, int16_t* pCombBal1Results, bool bIsComp)
{
	// combine measurements into sets
	BalancedCombiner_CombineMeas((BalancedCombinerInfo_t*)&pInfo->pRW->balancedCombinerInfo, pCombBal0Results, pCombBal0Results);
	BalancedCombiner_CombineMeas((BalancedCombinerInfo_t*)&pInfo->pRW->balancedCombinerInfo, pCombBal1Results, pCombBal1Results);

	// comp measurements
	{
		if(bIsComp)
		{
			// Simple copy of data to act as comps for pattern 0 and pattern 1
			memcpy(&pInfo->pRWNP->axisSwapComp[0 * DIMENSION_IMAGE_X], pCombBal0Results, DIMENSION_IMAGE_X * sizeof(pInfo->pRWNP->axisSwapComp[0]));
			memcpy(&pInfo->pRWNP->axisSwapComp[1 * DIMENSION_IMAGE_X], pCombBal1Results, DIMENSION_IMAGE_X * sizeof(pInfo->pRWNP->axisSwapComp[0]));
		}

		// Subtract comp image from each pattern's live data
		for(int xIdx = 0; xIdx < DIMENSION_IMAGE_X; ++xIdx)
		{
			pCombBal0Results[xIdx] -= pInfo->pRWNP->axisSwapComp[xIdx];
			pCombBal1Results[xIdx] -= pInfo->pRWNP->axisSwapComp[DIMENSION_IMAGE_X + xIdx];
		}
	}

	// generate 1C extraction set from combined measurement sets
	BalancedCombiner_Gen1CSet((BalancedCombinerInfo_t*)&pInfo->pRW->balancedCombinerInfo, pCombBal0Results, pCombBal1Results, pCombBal0Results);

	// Extract single-axis contact
	pInfo->pRW->extraction1CInfo.SourceInfo.pMeasData = pCombBal0Results;
	Extraction_1C_RC(&pInfo->pRW->extraction1CInfo.SourceInfo, &pInfo->pRW->extraction1CInfo.ResultInfo);
}

int8_t AxisSwap_ProcessContacts(AxisSwapInfo_t* pInfo, Contacts_t* pContacts)
{
	// get num had contacts and index of last valid one
    int8_t idx = -1;
	int16_t cnt = 0;
	for(int8_t i = 0; i < NUM_OF_TRACKABLE_CONTACTS; ++i)
	{
		if((pContacts->contactValidMask & (1 << i)) != 0)
		{
			idx = i;
			cnt++;
		}
	}

	// determine if we will use 1C X

	// can't use 1C X if not exactly 1 had contact
	if(cnt != 1)
	{
		pInfo->pRWNP->engage1CCount = 0;
		return -1;
	}

	// had has exactly 1 contact, if 1C X in range, use it
	if(Abs32(pContacts->contacts[idx].x - pInfo->pRW->extraction1CInfo.ResultInfo.ContactInfoArray[0].X) < pInfo->pRW->hadXto1CxSwitchThreshold )
	{
		pInfo->pRWNP->engage1CCount = 0;
		return idx;
	}

	// 1C X not in range, if not in range less than 'disengage1CThreshold' consecutive times, increment counter and keep engaged
	if(pInfo->pRWNP->engage1CCount < pInfo->pRW->disengage1CThreshold)
	{
		pInfo->pRWNP->engage1CCount++;
		return idx;
	}

	// 1C X not in range 'disengage1CThreshold' consecutive times, disengage
	pInfo->pRWNP->engage1CCount = 0;
	return -1;
}
