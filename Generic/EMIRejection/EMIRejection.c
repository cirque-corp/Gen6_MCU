/*--------------------------------------------------------------------------*\

    Filename       : EMIRejection.c
    Description    : implementation of EMIRejection module
  ------------------
    Date           : 2020-06-22
    Copyright	   : (C) 2020 by Cirque Corporation
                     Restrictions apply. www.cirque.com/sw-license

\*--------------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "ContactAndGestureData.h"
#include "Config_QuickMeasView.h"
#include "QuickMeasView.h"
#include "EMIRejection.h"

int EMIRejection_Init(EMIRejectionInfo_t* pEMIRejectInfo)
{
    // zero init working ram
    memset(pEMIRejectInfo->pEMIRejectData, 0, sizeof(EMIRejectionData_t));
    pEMIRejectInfo->pEMIRejectData->UnusualNoContactEngaged = false;
    
    return 0;
}

int EMIRejection_Process(EMIRejectionInfo_t* pEMIRejectInfo, uint32_t currentCongruence,  Contacts_t* pContactData)
{
	EMIRejectionConfig_t* pConfig = pEMIRejectInfo->pEMIRejectConfig;
	EMIRejectionData_t* pData = pEMIRejectInfo->pEMIRejectData;

    if (pConfig->EMIRejectionEnabled)
    {
        uint32_t workingCongruenceLockoutThreshold = pConfig->CongruenceLockoutThreshold;

        // count contacts
        uint8_t contactCount = 0;
        for (size_t i = 0; i < 6; ++i)
        {
            if (((pContactData->contactValidMask & (1 << i)) != 0))
                contactCount++;
        }

        if (contactCount == 0)
        {
            // update congruence typical for no contacts
            if (pData->NoContactCongruenceTypical == 0)
            {
            	pData->NoContactCongruenceTypical = currentCongruence;
            }
            else
            {
                // if no contacts and congruence is bigger that typical by threshold
                if (currentCongruence > pData->NoContactCongruenceTypical &&
                    currentCongruence - pData->NoContactCongruenceTypical > pConfig->NoContactCongruenceLockoutThreshold)
                {
                    // increment unusual count
                    if (pData->UnusualNoContactCongruenceCount < pConfig->UnusualNoContactCongruenceCountThreshold)
                    	pData->UnusualNoContactCongruenceCount++;

                    // reload lockout count if in lockout
                    if (pData->CongruenceLockoutCount > 0)
                    {
                    	pData->CongruenceLockoutCount = pConfig->CongruenceLockoutCountReload;
                    	pData->UnusualNoContactCongruenceCount = pConfig->UnusualNoContactCongruenceCountThreshold;
                    }
                }
                else // no contacts, typical congruence
                {
                    // decrement unusual count
                    if (pData->UnusualNoContactCongruenceCount > 0)
                    	pData->UnusualNoContactCongruenceCount--;

                    // if not in lockout, average in to typical
                    if (pData->CongruenceLockoutCount == 0)
                    {
                        // 1 to 63 weighted running avg
                        uint64_t accum = pData->NoContactCongruenceTypical * 63;
                        accum += currentCongruence;
                        pData->NoContactCongruenceTypical = (uint32_t)(accum / 64);
                    }
                    else // in lockout, force last typical
                    {
                    	pData->NoContactCongruenceTypical = pData->LastNoContactCongruenceTypical;
                    }
                }
            }

            if (!pData->UnusualNoContactEngaged)
            {
                if (pData->UnusualNoContactCongruenceCount >= pConfig->UnusualNoContactCongruenceCountThreshold)
                	pData->UnusualNoContactEngaged = true;
            }
            else // unusual engaged, disengage if count back at 0
            {
                if (pData->UnusualNoContactCongruenceCount == 0)
                	pData->UnusualNoContactEngaged = false;
            }

            // for debug output consistency
            if (pData->UnusualNoContactEngaged || pData->CongruenceLockoutCount > 0)
                workingCongruenceLockoutThreshold = pConfig->UnusualNoContactCongruenceLockoutThreshold;

            pData->ContactConsistencyCount = 0;
        }
        else // contact count > 0
        {
        	if(pContactData->contactValidMask == pData->LastContactValidMask)
        	{
        		if(pData->ContactConsistencyCount < pConfig->ContactConsistencyCountThreshold)
        		{
					pData->ContactConsistencyCount++;
				}
        		// real fingers have been are being tracked so reset the unusual contact counters
        		else if(pData->ContactConsistencyCount == pConfig->ContactConsistencyCountThreshold &&
        				pData->UnusualNoContactCongruenceCount != 0)
        		{
    				pData->UnusualNoContactEngaged = false;
                    pData->UnusualNoContactCongruenceCount = 0;
        		}
        	}
        	else
        	{
        		pData->ContactConsistencyCount = 0;
        	}

            // currentCongruence with contacts < no contact typical congruence not valid
            if (currentCongruence < pData->NoContactCongruenceTypical)
            {
                currentCongruence = pData->NoContactCongruenceTypical;
            }

            // if not unusual engaged, engage it if count gets to threshold
            if (!pData->UnusualNoContactEngaged)
            {
                if (pData->UnusualNoContactCongruenceCount >= pConfig->UnusualNoContactCongruenceCountThreshold)
                	pData->UnusualNoContactEngaged = true;
            }
            else // unusual engaged, disengage if count back at 0
            {
                if (pData->UnusualNoContactCongruenceCount == 0)
                	pData->UnusualNoContactEngaged = false;
            }

            // if unusual no contact engaged, use unusual threshold
            if (pData->UnusualNoContactEngaged || pData->CongruenceLockoutCount > 0)
                workingCongruenceLockoutThreshold = pConfig->UnusualNoContactCongruenceLockoutThreshold;

            // congruence lockout
            if (currentCongruence - pData->NoContactCongruenceTypical > workingCongruenceLockoutThreshold)
            {
            	if(pData->ContactConsistencyCount < pConfig->ContactConsistencyCountThreshold)
				{
            		pData->CongruenceLockoutCount = pConfig->CongruenceLockoutCountReload;
            		pData->NoContactCongruenceTypical = pData->LastNoContactCongruenceTypical;
				}
				else
				{
					pData->NoContactCongruenceTypical = currentCongruence;
				}
            }
        }

        pData->LastNoContactCongruenceTypical = pData->NoContactCongruenceTypical;
        pData->LastContactValidMask = pContactData->contactValidMask;

        if (pData->CongruenceLockoutCount > 0)
        {
        	pData->CongruenceLockoutCount--;

            if (pData->CongruenceLockoutCount > pConfig->CongruenceLockoutInvalidateContactCount)
            {
#if (EMI_REJECTION_MUTE_LOCKOUT_REPORT == 1)
            	// remove contact and contact data from HID report
            	pContactData->contactValidMask = 0;
            	pContactData->smallContactMask = 0;
            	pContactData->largeContactMask = 0;
#else
                // clear confidence(by set as large contact) - no confidence HID report
                for (size_t c = 0; c < NUM_OF_TRACKABLE_CONTACTS; ++c)
                {
                    if ((pContactData->contactValidMask & (1 << c)) != 0)
                        pContactData->largeContactMask |= 1 << c;
                }
#endif
            }
            else
            {
                // last packets invalidates contacts
                pContactData->contactValidMask = 0;
            }
        }

        #if (DEBUG_TRACING == 1)
        if (QMV_IS_ENABLED(QMV_EMIRejection))
        {
            int16_t qmvBuf[] = {
            	(int16_t)contactCount * 100,
				(int16_t)pData->ContactConsistencyCount * 100,
				(int16_t)-100,
				(int16_t)(currentCongruence / 100),
				(int16_t)(pData->NoContactCongruenceTypical / 100),
				(int16_t)((int32_t)(currentCongruence - pData->NoContactCongruenceTypical) / 100),
				(int16_t)-100,
				(int16_t)(pConfig->NoContactCongruenceLockoutThreshold / 100),
				(int16_t)-100,
                (int16_t)(workingCongruenceLockoutThreshold / 100),
				(int16_t)(pConfig->UnusualNoContactCongruenceLockoutThreshold / 100),
				(int16_t)(pConfig->CongruenceLockoutThreshold / 100),
				(int16_t)-100,
				(int16_t)pData->UnusualNoContactEngaged * 100,
                (int16_t)pData->UnusualNoContactCongruenceCount * 100,
				(int16_t)-100,
                (int16_t)pData->CongruenceLockoutCount * 100,
            };

            QuickMeasView_SendMeasPacket(QMV_EMIRejection, QmvId_EMIRejection_Tuning, sizeof(qmvBuf) / sizeof(qmvBuf[0]), 1, qmvBuf);
        }
        #endif // DEBUG_TRACING
    }


    return 0;
}

#ifdef __cplusplus
}
#endif
