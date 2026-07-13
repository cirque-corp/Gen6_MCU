#include "HidHandler_PTP.h"
#include "Config_FeedControl.h"
#include "Utils.h"
#include "CRQ_ButtonApi.h"
#include "FeedControl.h"
#include <string.h>
#include <stdbool.h>
#include "ProjectConfig.h"
#include "ContactAndGestureData.h"
#include "HidHandler_AdaptiveTouchMode.h"

#if (HAPTIC_FEATURE == 1)
#include "HapticService.h"
#endif

#if (UPSET_RECOVERY_SUPPORT == 1)
#include "UpsetRecovery.h"
#endif
#if (DEBUG_TRACING == 1) || defined(ENABLE_TRACING)
#include "QuickMeasView.h"
#endif
#if (HOST_PROFILER == 1)
    #include "HostProfiler.h"
#endif

#define CONFIDENCE_BIT_MASK 0x1
#define TIP_BIT_MASK 0x2

#define CONTACTS_PER_PACKET (PTP_INPUT_REPORT__CONTACTS_PER_REPORT)

typedef struct {
    uint8_t enableContactReport : 1;    /**< According to PTP spec, this setting should not persist across power cycles. Don't add to non-volatile config. */
    uint8_t enableButtonReport : 1;     /**< According to PTP spec, this setting should not persist across power cycles. Don't add to non-volatile config. */
} PTP_StateFlags_t;

static PTP_StateFlags_t StateFlags;

#if ((DEBUG_TRACING == 1) || defined(ENABLE_TRACING)) && (DEBUG_PALM_TYPE == 1)
static void OutputPalmToQMV(Contacts_t  *contactData, uint8_t c, uint16_t scantime);
#endif

osStatus HidPTP_Init( HidReports_PTP_Ctx_t *projectAllocatedPTPContext, Hid_Input_ContextFormatterPair_t *formatterPair, uint16_t cellSize_mm )
{
    if (projectAllocatedPTPContext == NULL)
    {
        return osErrorParameter;
    }

    memset(projectAllocatedPTPContext, 0, sizeof(*projectAllocatedPTPContext));
    projectAllocatedPTPContext->cellSize_mm = cellSize_mm;
    formatterPair->context = projectAllocatedPTPContext;
    formatterPair->handler = &HidReports_PTP;

    HidPTP_Reset(projectAllocatedPTPContext);

    return osOK;
}

void HidPTP_Reset( HidReports_PTP_Ctx_t *projectAllocatedPTPContext )
{
	uint16_t cellSize_mm = projectAllocatedPTPContext->cellSize_mm;

    //FeedControl__SetFeedTypeRelative_ActiveInterface(); // Relative Mode


    memset(projectAllocatedPTPContext, 0, sizeof(*projectAllocatedPTPContext));
    projectAllocatedPTPContext->cellSize_mm = cellSize_mm;

    StateFlags.enableContactReport = true;
    StateFlags.enableButtonReport = true;
}

static osStatus FeatureReportHandler_DeviceCapabilities (
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData
    )
{
    osStatus status = osErrorParameter;
    (void)handle;
    (void)sensor;

    if ((requestType == HID_Req_GetReport) &&
        (hidData != NULL))
    {
        hidData->validCount = 1;
        hidData->data[0] = (uint8_t*)HidPTP_DeviceCapabilities_Data;
        hidData->lengths[0] = HidPTP_DeviceCapabilities_Size;
        status = osOK;
    }

    return status;
}

const HidHandler_IdHandlerPair_t HidHandler_PTP_DeviceCapabilities = {
    .id = HID_Rep_ID_DeviceCapabilities,
    .Handler = FeatureReportHandler_DeviceCapabilities,
};





static osStatus FeatureReportHandler_CertificationStatus(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData
    )
{
    osStatus status = osErrorParameter;
    (void)handle;
    (void)sensor;

    if ((requestType == HID_Req_GetReport) &&
        (hidData != NULL))
    {
        hidData->validCount = 1;
        hidData->data[0] = (uint8_t*)HidPTP_CertificationStatus_Data;
        hidData->lengths[0] = sizeof(HidPTP_CertificationStatus_Data);
        status = osOK;
    }

    return status;
}

const HidHandler_IdHandlerPair_t HidHandler_PTP_CertificationStatus = {
    .id = HID_Rep_ID_PTP_HQA,
    .Handler = FeatureReportHandler_CertificationStatus,
};





static osStatus FeatureReportHandler_InputMode(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData
    )
{
    osStatus status = osErrorParameter;
    (void)handle;
    (void)sensor;

    if ((requestType == HID_Req_SetReport) &&
        (hidData != NULL) &&
        (hidData->validCount > 0) &&
        (hidData->data[0] != NULL) && (hidData->lengths[0] == 4)  )
    {
        Config_FeedControl_RO_t *configRO = (Config_FeedControl_RO_t*) Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_FeedControl, 0));

        if ((configRO != NULL) & (configRO->configDataHeader.rwData != NULL))
        {
            if ((hidData->data[0])[3] == 3)
            {
                FeedControl__SetFeedTypeAbsolute_ActiveInterface();
            }
            else
            {
                FeedControl__SetFeedTypeRelative_ActiveInterface();
            }

            hidData->validCount = 0;
            hidData->data[0] = NULL;
            hidData->lengths[0] = 0;
            
            status = osOK;
        }

#if (UPSET_RECOVERY_SUPPORT == 1)
		UpsetRecovery_SetChecksum(UpsetRecovery_GenChecksum());
#endif
    }

    return status;
}

const HidHandler_IdHandlerPair_t HidHandler_PTP_InputMode = {
    .id = HID_Rep_ID_InputMode,
    .Handler = FeatureReportHandler_InputMode,
};





static osStatus FeatureReportHandler_SelectiveReporting(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData
    )
{
    osStatus status = osErrorParameter;
    (void)handle;
    (void)sensor;

    if ((requestType == HID_Req_SetReport) &&
        (hidData != NULL) &&
        (hidData->validCount > 0) &&
        (hidData->data[0] != NULL) && (hidData->lengths[0] == 4))
    {
        uint8_t reportSelect = (hidData->data[0])[3];

        if (reportSelect & 0x01)
        {
            StateFlags.enableContactReport = true;
        }
        else
        {
            StateFlags.enableContactReport = false;
        }

        if (reportSelect & 0x02)
        {
            StateFlags.enableButtonReport = true;
        }
        else
        {
            StateFlags.enableButtonReport = false;
        }

        hidData->validCount = 0;
        hidData->data[0] = NULL;
        hidData->lengths[0] = 0;
        status = osOK;
    }

    return status;
}

const HidHandler_IdHandlerPair_t HidHandler_PTP_SelectiveReporting = {
    .id = HID_Rep_ID_ReportSelect,
    .Handler = FeatureReportHandler_SelectiveReporting,
};




#define MAX_CONTACTS_BIT_MASK ( ~( (~(0U) ) << NUM_OF_TRACKABLE_CONTACTS )  )

enum PTPFieldIndex
{
	PTPIdx_ReportSize      =  0,  //2 bytes
	PTPIdx_ReportID        =  2,
	PTPIdx_ConfidenceTipID =  3,
	PTPIdx_X               =  4,  //2 bytes
	PTPIdx_Y               =  6,  //2 bytes

#if (HAPTIC_PTP_DISPLAY_PTP_FORCE == 1)
	PTPIdx_Force           = 8,  //2 bytes,
	PTP_contact_data_size = 1 + 2 + 2 + 2, // PTP_contactID_tip_confidence + PTP_x + PTP_y + PTPIdx_Force
#else
	PTP_contact_data_size = 1 + 2 + 2, // PTP_contactID_tip_confidence + PTP_x + PTP_y
#endif

#if (PTP_INPUT_REPORT__CONTACTS_PER_REPORT > 0)
    PTPIdx_Timestamp       = PTPIdx_ConfidenceTipID + PTP_contact_data_size * PTP_INPUT_REPORT__CONTACTS_PER_REPORT,  //2 bytes
    PTPIdx_TotalContacts   = PTPIdx_Timestamp + 2,
    PTPIdx_ButtonMask      = PTPIdx_TotalContacts + 1,
#endif  //PTP_INPUT_REPORT__CONTACTS_PER_REPORT
};

static uint8_t * InsertContactInReportStream(uint8_t *reportBuffer, HidReports_PTP_Ctx_t *ctx, Contacts_t *contactData, bool isActive, uint16_t largeContactMask, uint8_t id)
{
	uint8_t confidenceTipID = (id << 2);
	ContactData_t contactXY;

	if (isActive)
	{
		confidenceTipID |= TIP_BIT_MASK;
		contactXY = contactData->contacts[id];
	}
	else
	{
		contactXY = ctx->previousContacts.contacts[id];
	}

	if ((largeContactMask & (1 << id)) == 0)
	{
		confidenceTipID |= CONFIDENCE_BIT_MASK;
	}

	*(reportBuffer++) = confidenceTipID;
	reportBuffer = LE_set_u16(reportBuffer, contactXY.x);
	reportBuffer = LE_set_u16(reportBuffer, contactXY.y);

#if (HAPTIC_PTP_DISPLAY_PTP_FORCE == 1)
	reportBuffer = LE_set_u16(reportBuffer, (uint16_t)HapticService_GetForce());
#endif

	return reportBuffer;
}

static osStatus HidReport_FormatReport(
    void        **hFormatterContext,
    CRQ_HidHw_t hidHwContext,
    Contacts_t  *contactData,
    uint8_t     *outputBuffer,
    uint16_t    *bufferLength
    )
{
    osStatus status = osErrorParameter;
    HidReports_PTP_Ctx_t *ctx;
    uint16_t buttons;
    uint8_t current_contactValidMask;



    if ((hFormatterContext == NULL) ||
        ((ctx = (HidReports_PTP_Ctx_t*)*hFormatterContext) == NULL) ||
        (contactData == NULL) ||
        (outputBuffer == NULL) ||
        (bufferLength == NULL))
    {
        return osErrorParameter;
    }

#if (HAPTIC_FEATURE == 1)
    #if (HAPTIC_VENDOR_ID == HAPTIC_VENDOR_NDT)
        Contacts_t HBModifiedContactData = *contactData;

	    Contacts_t *ptrHBModifiedContactData =&HBModifiedContactData;
        ChangePTPBehaviorBasedOnHapticButton(contactData, ptrHBModifiedContactData);

        *contactData = *ptrHBModifiedContactData;
    #elif (HAPTIC_VENDOR_ID == HAPTIC_VENDOR_BOREAS)
        ChangePTPBehaviorBasedOnTestMode(contactData);
    #endif
#endif
        current_contactValidMask = (StateFlags.enableContactReport) ? contactData->contactValidMask : 0;
        buttons = (StateFlags.enableButtonReport) ? contactData->buttons & (CRQ_ButtonX | CRQ_ButtonLeft | CRQ_ButtonRight
        																	//| CRQ_ButtonLeft_StickPointer | CRQ_ButtonRight_StickPointer
        																	) : 0;


        if (*bufferLength < PTP_INPUT_REPORT_SIZE)
    {
        status = osErrorNoMemory;
    }
    else if ((current_contactValidMask == 0) && (ctx->previousContacts.contactValidMask == 0) &&
             (buttons == 0) && (ctx->previousButtons == 0))
    {
        status = HID_NO_REPORT_RETURN_VALUE;
    }
    else
    {
        uint8_t c;
        uint8_t totalContacts = 0;
        uint8_t palmMask;
#if (PTP_INPUT_REPORT__SUPPRESS_BUTTON_WHEN_ONLY_PALMS == 1)
        uint8_t palmCounts = 0;
#endif

        for (c = 0; c < NUM_OF_TRACKABLE_CONTACTS; ++c)
        {
            if ((current_contactValidMask & (1 << c)) ||
                (ctx->previousContacts.contactValidMask & (1 << c)))
            {
                ++totalContacts;
            }

#if (PTP_INPUT_REPORT__SUPPRESS_BUTTON_WHEN_ONLY_PALMS == 1)

              if ((contactData->largeContactMask & (1 << c)) ||
                  (ctx->previousContacts.largeContactMask & (1 << c)) )
            {
            	palmCounts++;
            }
#endif
        }

#if (PTP_INPUT_REPORT__SUPPRESS_BUTTON_WHEN_ONLY_PALMS == 1)
        // If there are contacts, but they are all palms, disable the button output
		if ((totalContacts > 0) && (palmCounts == totalContacts))
		{
			buttons = 0;
		}
#endif

		size_t requiredReports = (totalContacts / CONTACTS_PER_PACKET) + ((totalContacts % CONTACTS_PER_PACKET) == 0 ? 0 : 1);
		
		// This is needed for a button report with no contacts.
		if (requiredReports == 0) requiredReports = 1;
		
		size_t requiredReportData = requiredReports * PTP_INPUT_REPORT_SIZE;

        // Verify there's enough space in pend buffer for all reports
        if ( Cirque_HidHw->GetPendSize( hidHwContext ) >= requiredReportData )
        {
            memset(outputBuffer, 0, PTP_INPUT_REPORT_SIZE);
            outputBuffer[PTPIdx_ReportSize] = PTP_INPUT_REPORT_SIZE;
            outputBuffer[PTPIdx_ReportID] = HID_Rep_ID_Touchpad;

            uint16_t scantime = ctx->previousScantime + (uint16_t)((contactData->timestampUs - ctx->previousContacts.timestampUs) / 100u);
            LE_set_u16( &outputBuffer[PTPIdx_Timestamp], scantime );
            ctx->previousScantime = scantime;

            outputBuffer[PTPIdx_TotalContacts] = totalContacts;
            outputBuffer[PTPIdx_ButtonMask] = ( buttons & ( CRQ_ButtonX ) ) ? 0x01 : 0;
            outputBuffer[PTPIdx_ButtonMask] |= ( buttons & ( CRQ_ButtonLeft | CRQ_ButtonLeft_StickPointer ) ) ? 0x02 : 0;
            outputBuffer[PTPIdx_ButtonMask] |= ( buttons & ( CRQ_ButtonRight | CRQ_ButtonRight_StickPointer ) ) ? 0x04 : 0;

            uint8_t contactSlotIndex = 0;
            uint8_t *nextFingerSlotInReport = &outputBuffer[PTPIdx_ConfidenceTipID];
            uint8_t totalContactsSent = 0;

#if ((HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == HAPTIC_VENDOR_TAIFANG))
            HapticService_SendFormatedDataFromHID(contactData);
#endif //HAPTIC_FEATURE

            for ( c = 0; c < NUM_OF_TRACKABLE_CONTACTS; ++c )
            {
                if ( ( current_contactValidMask & ~ctx->missedLiftoffMask) & ( 1 << c ) )
                {
                    nextFingerSlotInReport = InsertContactInReportStream(
                        nextFingerSlotInReport,
                        ctx, contactData,
                        true,
                        (contactData->largeContactMask | ctx->previousContacts.largeContactMask),
                        c);

                    contactSlotIndex++;

#if ((DEBUG_TRACING == 1) || defined(ENABLE_TRACING)) && (DEBUG_PALM_TYPE == 1)
                    OutputPalmToQMV(contactData, c, scantime);
#endif

                }
                else if ( ctx->previousContacts.contactValidMask & ( 1 << c ) )
                {
                    // Lift-off event
                    ctx->missedLiftoffMask &= (uint8_t)~( 1 << c );

                    nextFingerSlotInReport = InsertContactInReportStream(
                        nextFingerSlotInReport,
                        ctx, contactData,
                        false,
                        ctx->previousContacts.largeContactMask,
                        c);

                    // Clear largeContactMask so it doesn't carry forward to future contacts
                    ctx->previousContacts.largeContactMask &= (uint8_t)~(1 << c);

                    contactSlotIndex++;
                }
                else if ( totalContacts == 0 )
                {
                    // Send a single report for button data
                    c = NUM_OF_TRACKABLE_CONTACTS;  // Only report buttons once if there are no contacts.
                }

                // Check if a report needs to be sent
                if ((contactSlotIndex >= CONTACTS_PER_PACKET) || (c >= (NUM_OF_TRACKABLE_CONTACTS - 1)))
                {
                    status = ( osStatus ) Cirque_HidHw->PendData( hidHwContext, PTP_INPUT_REPORT_SIZE, outputBuffer );
                    totalContactsSent += contactSlotIndex;
                    contactSlotIndex = 0;
                    nextFingerSlotInReport = &outputBuffer[PTPIdx_ConfidenceTipID];

                    outputBuffer[PTPIdx_TotalContacts] = 0;  //Zero out contacts field for subsequent reports in the same frame

                    if ((status != osOK) || (totalContactsSent >= totalContacts))
                    {
                        break;
                    }
                }
            }

            // Keep palm mask the same for active contacts
            // Only preserve largeContactMask bits for Valid contacts
            palmMask = (ctx->previousContacts.largeContactMask | contactData->largeContactMask) & contactData->contactValidMask;
            ctx->previousContacts = *contactData;
            ctx->previousContacts.largeContactMask = palmMask;
            ctx->previousButtons = buttons;

            *bufferLength = PTP_INPUT_REPORT_SIZE;

            if ( status == osOK )
            {
                status = HID_NO_REPORT_RETURN_VALUE;    // Report no return value because this function is calling PendData itself.
            }
        }
        else
        {
            // No space to send out this set of contacts. If we would have sent a liftoff for
            // any contact, record it here in order to send it with the next available set.
            ctx->missedLiftoffMask |= ( current_contactValidMask ^ ctx->previousContacts.contactValidMask ) & ctx->previousContacts.contactValidMask;

            status = osErrorNoMemory;
        }
    }


#if (HOST_PROFILER == 1)
    host_prof_event_id_t eventId;
    if(ctx->missedLiftoffMask == 0){
        eventId = host_profiler_ptp_send_event_id;
    }
    else
    {
        eventId = host_profiler_ptp_buf_full_event_id;
    }
    HostProfiler_LogEvent(eventId);
#endif

    return status;
}  //HidReport_FormatReport

const Hid_InputFormatter_t  HidReports_PTP = {
    .id = HID_Rep_ID_Touchpad,
    .inputReportMode = Hid_InputReportMode_Absolute,
    .Formatter = HidReport_FormatReport
};
bool HidPTP_GetEnableContactReport(void)
{
	return StateFlags.enableContactReport;
}

#if ((DEBUG_TRACING == 1) || defined(ENABLE_TRACING)) && (DEBUG_PALM_TYPE == 1)
static void OutputPalmToQMV(Contacts_t  *contactData, uint8_t c, uint16_t scantime)
{
                    if ( QMV_IS_ENABLED(QMV_TextData) )
                    {
                        if ( (contactData->largeContactMask & 1 << c) != 0 )
                        {
                            char str[64];
                            uint8_t palmType = (contactData->palmTypeContactMask & 0xF << c * 4) >> c * 4;
                            switch (palmType)
                            {
                                case  0:
                                    snprintf(str, sizeof(str), "%d %d Palm not in mask\r\n",  scantime, c);
                                    break;
                                case  P_SETTLE:
                                    snprintf(str, sizeof(str), "%d %d PALM_SETTLE\r\n",       scantime, c);
                                    break;
                                case  P_NORMAL:
                                    snprintf(str, sizeof(str), "%d %d PALM_NORMAL\r\n",       scantime, c);
                                    break;
                                case  P_PALM:
                                    snprintf(str, sizeof(str), "%d %d PALM_PALM\r\n",         scantime, c);
                                    break;
                                case  P_MERGED:
                                    snprintf(str, sizeof(str), "%d %d PALM_MERGED\r\n",       scantime, c);
                                    break;
                                case  P_EDGE:
                                    snprintf(str, sizeof(str), "%d %d PALM_EDGE\r\n",         scantime, c);
                                    break;
                                case  P_CORNER:
                                    snprintf(str, sizeof(str), "%d %d PALM_CORNER\r\n",       scantime, c);
                                    break;
                                case  P_CURTAIN:
                                    snprintf(str, sizeof(str), "%d %d PALM_CURTAIN\r\n",      scantime, c);
                                    break;
                                case  P_INIT:
                                    snprintf(str, sizeof(str), "%d %d PALM_INIT\r\n",         scantime, c);
                                    break;
                                case P_UNKNOWN:
                                    snprintf(str, sizeof(str), "%d %d Unknown palm type\r\n", scantime, c);
                                    break;
                                default:
                                    snprintf(str, sizeof(str), "%d %d Error/Undefined\r\n",   scantime, c);
                            }
                            QuickMeasView_SendTextPacket(QMV_TextData, str);
                        }
                    }
}
#endif


/****** Helper functions ******/
