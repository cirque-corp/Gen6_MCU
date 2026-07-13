#if (HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == 4)

#include "HidHandler_HapticService.h"
#include "HidHandler_PTP.h"
#include <string.h>
#include <stdbool.h>
#include "ProjectConfig.h"
#include "ContactAndGestureData.h"
#include "HapticService.h"
#include "FeedControl.h"
#include "CRQ_ButtonApi.h"

static osStatus HidReport_FormatReport(
    void        **hFormatterContext,
    CRQ_HidHw_t hidHwContext,
    Contacts_t  *contactData,
    uint8_t     *outputBuffer,
    uint16_t    *bufferLength
    )
{
    osStatus status = osErrorParameter;
    HidReports_HapticService_Ctx_t *ctx;
    Contacts_t HBModifiedContactData;
    Contacts_t *ptrHBModifiedContactData = &HBModifiedContactData;
    (void)hidHwContext;

    if ((hFormatterContext == NULL) ||
        ((ctx = (HidReports_HapticService_Ctx_t*)*hFormatterContext) == NULL) ||
        (contactData == NULL) ||
        (outputBuffer == NULL) ||
        (bufferLength == NULL))
    {
        return osErrorParameter;
    }

	memcpy(ptrHBModifiedContactData, contactData, sizeof(Contacts_t)); //  copy

    ChangePTPBehaviorBasedOnTestMode(ptrHBModifiedContactData);

    uint8_t current_contactValidMask = ptrHBModifiedContactData->contactValidMask;
    uint16_t buttons = ptrHBModifiedContactData->buttons & (CRQ_ButtonX | CRQ_ButtonLeft | CRQ_ButtonRight);
	uint8_t newLiftOff = (ctx->previousContacts.contactValidMask ^ current_contactValidMask) & ctx->previousContacts.contactValidMask;

    bool doWeSendData = ( current_contactValidMask != 0 ) || ( buttons != 0 ) || ( newLiftOff != 0 ) ? true : false;
    

    if (doWeSendData == false)
    {
        status = HID_NO_REPORT_RETURN_VALUE;
    }
    else
    {
    	bool isPtpModeActive = FeedControl__IsFeedTypeNormal_ActiveInterface() && FeedControl__IsFeedTypeAbsolute_ActiveInterface() ? true : false;
    	if( (isPtpModeActive == false) ||
    		((isPtpModeActive == true) && HidPTP_GetEnableContactReport()))
    	{
    		HapticService_SendFormatedDataFromContacts(ptrHBModifiedContactData);
    	}

		// Keep palm mask the same for active contacts
    	uint8_t palmMask = ctx->previousContacts.largeContactMask & ptrHBModifiedContactData->contactValidMask;
		ctx->previousContacts = *ptrHBModifiedContactData;
		ctx->previousContacts.largeContactMask |= palmMask;
		ctx->previousButtons = buttons;

		if ( status == osOK )
		{
			status = HID_NO_REPORT_RETURN_VALUE;    // Report no return value because this function is calling PendData itself.
		}
    }

    return status;
}  //HidReport_FormatReport

const Hid_InputFormatter_t  HidReports_HapticService = {
    .id = 0xFF,
    .inputReportMode = Hid_InputReportMode_All,
    .Formatter = HidReport_FormatReport
};

/****** Helper functions ******/

#endif //(HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == 4)

