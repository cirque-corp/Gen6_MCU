
#include "ProjectConfig.h"
#include "GuisePipe.h"

#if (GUISEPIPE == 1)

bool GuisePipe_Process(GuisePipeInfo_t* pGuisePipeInfo, uint8_t* pSrcReport, uint16_t srcSize, uint8_t* pDestReport)
{
	// bail if key calc fails. there are no active intercepts, or key is 0
	if(pGuisePipeInfo->pConfigRW->InterceptEnableKey + pGuisePipeInfo->pConfigRW->NumActiveIntercepts != GUISEPIPE_KEY_SUM ||
		pGuisePipeInfo->pConfigRW->NumActiveIntercepts == 0 || pGuisePipeInfo->pConfigRW->InterceptEnableKey == 0)
	{
		return false;
	}

	// don't allow OOB value for number of active intercepts
	uint8_t numActiveIntercepts = pGuisePipeInfo->pConfigRW->NumActiveIntercepts;
	numActiveIntercepts = numActiveIntercepts < MAX_GUISEPIPE_INTERCEPTS ? numActiveIntercepts : MAX_GUISEPIPE_INTERCEPTS;

	// loop through enabled intercepts
	for(size_t i = 0; i < numActiveIntercepts; ++i)
	{
		// if we match an enabled intercept, build and return GuisePipe packet
		if(pSrcReport[GUISEPIPE_HID_REPORT_ID_INDEX] == pGuisePipeInfo->pConfigRW->InterceptIdArray[i])
		{
			// on oversize, clip or don't guise? currently clipping
			//if(size > GUISEPIPE_PACKET_PAYLOAD_SIZE) return false;
			srcSize = srcSize <= GUISEPIPE_PACKET_PAYLOAD_SIZE ? srcSize : GUISEPIPE_PACKET_PAYLOAD_SIZE;

			memmove(&pDestReport[3], &pSrcReport[0], srcSize);
			pDestReport[0] = GUISEPIPE_PACKET_SIZE;
			pDestReport[1] = 0;
			pDestReport[2] = GUISEPIPE_HID_REPORT_ID;  //13

			return true;
		}
	}

	return false;
}

#endif // GUISEPIPE

