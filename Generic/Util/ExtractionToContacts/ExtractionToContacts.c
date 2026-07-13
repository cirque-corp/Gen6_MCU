
#include <stdint.h>
#include <string.h>

#include "LegacyXYF.h"
#include "../Generic/Plugins/LegacyXYF/xyf-GENERIC.h"
#include "ContactAndGestureData.h"
#include "ExtractionToContacts.h"

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

#if !defined(XYF_MIN_FTRACK_TO_REPORT)
#define XYF_MIN_FTRACK_TO_REPORT (1)
#endif

void LegacyXYFToContacts(LegacyXYF_t* xyfData, Contacts_t* contactData)
{
	size_t i;
	uint16_t detectFingerSeed = (uint16_t)xyfData->configRW->detectFingerSeed;

	contactData->contactValidMask = 0;
	contactData->largeContactMask = 0;
    contactData->smallContactMask = 0;
    contactData->matureContactMask = 0;
#if ((DEBUG_TRACING == 1) || defined(ENABLE_TRACING)) && (DEBUG_PALM_TYPE == 1)
    contactData->palmTypeContactMask = 0;
#endif
	memset(&contactData->contacts, 0, sizeof(contactData->contacts));
	memset(&contactData->z, 0, sizeof(contactData->z));

	for (i = 0; (i < xyfData->NumF) && (i < NUM_OF_TRACKABLE_CONTACTS); ++i)
	{
		size_t zCalculation;

		if ((xyfData->FTrack[i] >= XYF_MIN_FTRACK_TO_REPORT) && ((xyfData->FTrack[i] > xyfData->LastTrack[i]) || (xyfData->FTrack[i] == INT8_MAX))
            && ((xyfData->DontReportContactMask & (1 << i)) == 0)
            )
		{
			contactData->contactValidMask |= 1 << i;
		}
		else
		{
			continue;
		}

        if (xyfData->FPalm[i] >= PALM_REJECT)
		{
			contactData->largeContactMask |= 1 << i;
		}
#if ((DEBUG_TRACING == 1) || defined(ENABLE_TRACING)) && (DEBUG_PALM_TYPE == 1)
        if (i < 4) {
            switch (xyfData->FPalm[i]) {
                case PALM_SETTLE:
                    contactData->palmTypeContactMask |= P_SETTLE  << i * 4;
                    break;
                case PALM_NORMAL:
                    contactData->palmTypeContactMask |= P_NORMAL  << i * 4;
                    break;
                case PALM_PALM:
                    contactData->palmTypeContactMask |= P_PALM    << i * 4;
                    break;
                case PALM_MERGED:
                    contactData->palmTypeContactMask |= P_MERGED  << i * 4;
                    break;
                case PALM_EDGE:
                    contactData->palmTypeContactMask |= P_EDGE    << i * 4;
                    break;
                case PALM_CORNER:
                    contactData->palmTypeContactMask |= P_CORNER  << i * 4;
                    break;
                case PALM_CURTAIN:
                    contactData->palmTypeContactMask |= P_CURTAIN << i * 4;
                    break;
                case PALM_INIT:
                    contactData->palmTypeContactMask |= P_INIT    << i * 4;
                    break;
                default:
                    contactData->palmTypeContactMask |= P_UNKNOWN << i * 4;
            }
        }
#endif

        if (xyfData->FPalm[i] > PALM_SETTLE)
        {
            contactData->matureContactMask |= 1 << i;
        }
		contactData->contacts[i].x = xyfData->FX[i];
		contactData->contacts[i].y = xyfData->FY[i];
		zCalculation = (size_t)xyfData->ImageData[xyfData->FIndexX[i] + (xyfData->FIndexY[i] * xyfData->NUM_X_I)] * 0x80 / detectFingerSeed;
		contactData->z[i] = (zCalculation > 0xFF) ? 0xFF : (uint8_t)zCalculation;   // Report Z as Q7-formatted percentage of detectFingerSeed
        contactData->contactArea[i] = xyfData->ContactSize_Q3[i];
#if (CONTACTS_USE_DIMENSIONS == 1)
        contactData->dimensions[i].width = (xyfData->ContactWidth_Q3[i] * NUM_CNTS_PER_I ) >> 3;
        contactData->dimensions[i].height = (xyfData->ContactHeight_Q3[i] * NUM_CNTS_PER_I ) >> 3;
#endif // (CONTACTS_USE_DIMENSIONS == 1)
	}
}
