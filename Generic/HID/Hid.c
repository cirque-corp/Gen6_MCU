#include "Hid.h"
#include "HidReports.h"
#include "CirqueApi.h"
#include "Config_FeedControl.h"
#include "CRQ_HostDataReadyApi.h"
#include "CRQ_ResetApi.h"
#include "FeedControl.h"
#include "CRQ_TPDisableApi.h"
#include <string.h>

// defines for Input Mode Report
#define HID_INPUTMODE_MOUSE                 (0)
#define HID_INPUTMODE_PRECISIONTOUCHPAD     (3) // spec says 2 but its 3 (direct from Microsoft(David Abzarian))

// defines for Report Select switches
#define HID_REPORTSELECTSWITCH_SURFACE      (0x01)
#define HID_REPORTSELECTSWITCH_BUTTONS      (0x02)


typedef struct {
    CRQ_HidHw_t                 hidHw;
    Sensor_t                    *sensor;
    uint8_t                     previousReportMode;     /**< Helps to manage transitioning report types. Use @ref Hid_InputReportMode_t */
    bool                        lastReportHadPhysicalPresence;  /**< Helps to manage transitioning report types. If true when a transition occurs, an empty data set is sent to report formatters. */
    uint16_t                    reportDescriptorLength;
    const uint8_t               *reportDescriptor;
    Hid_Input_ContextFormatterPair_t *inputReportFormatters;    /**< An array of size reportCount */
    uint8_t                     reportCount;            /**< Number of reports in descriptor and Formatters */
    uint16_t                    lastReportLength;
    uint8_t                     lastReportBuffer[64];
    Hid_ReportHandlers_t const  *reportHandlers;        /**< A pointer to a report handlers structure */
    Config_FeedControl_RW_t     *configRW;
} Hid_Ctx_t;

static Hid_Ctx_t DefaultHid_Ctx;

static osStatus RequestHandler(
    CRQ_HID_t           handle,
    Hid_RequestType_t   requestType,
    Hid_ReportType_t    reportType,
    uint8_t             reportId,
    CRQ_HidData_t       *hidData
    );

/******* Helper functions *******/
static osStatus CommandProcess(
    Hid_Ctx_t           *ctx,
    Hid_RequestType_t   requestType,
    Hid_ReportType_t    reportType,
    uint8_t             reportId,
    uint8_t             **data,
    uint16_t            *size
    );
static void ResetCompleted(void *ctx);




static CRQ_HID_t Hid_Init(
    Sensor_t *sensor,
    const Hid_InitData_t  *initData
    )
{
    Hid_Ctx_t           *ctx = NULL;
    Hid_HwInit_t        hidHwInitData = { 0 };
    ConfigDataHeader_t const    *config;

    if ((initData == NULL) ||
        (initData->vendorId == 0) ||
        (initData->reportDescriptorLength == 0) ||
        (initData->reportDescriptor == NULL)
        )
    {
        goto ErrorExit;
    }

    // Check for configuration settings
    config = Config_GetDataHeader(CONFIG_EXT_ADDRESS(CfgId_FeedControl, 0));
    if ((config == NULL) ||
        (config->rwData == NULL) ||
        (config->rwLength == 0))
    {
        return NULL;
    }

    // Use statically-allocated memory for HID structure
    ctx = &DefaultHid_Ctx;
    if (ctx == NULL) goto ErrorExit;

    // Populate struct members
    ctx->sensor = sensor;
    ctx->previousReportMode = 0;
    ctx->lastReportHadPhysicalPresence = false;
    ctx->reportDescriptor = initData->reportDescriptor;
    ctx->reportDescriptorLength = initData->reportDescriptorLength;
    ctx->reportCount = initData->reportCount;
    ctx->inputReportFormatters = initData->inputReportFormatters;
    ctx->lastReportLength = 0;
    ctx->reportHandlers = initData->reportHandlers;
    ctx->configRW = (Config_FeedControl_RW_t*)config->rwData;

    // Initialize HW layer
    hidHwInitData.hHID = ctx;
    hidHwInitData.HidInitInfo = initData;
    hidHwInitData.HidRequestHandler = RequestHandler;
    ctx->hidHw = Cirque_HidHw->Init(&hidHwInitData);

    if (ctx->hidHw == NULL) goto ErrorExit;

    return (CRQ_HID_t)ctx;

ErrorExit:

    return (CRQ_HID_t)NULL;
}

#if (NO_HID_DELETE == 0)
static void Hid_Delete(
    CRQ_HID_t   hHID
    )
{
    Hid_Ctx_t   *ctx = (Hid_Ctx_t*)hHID;
    int32_t     i;

    if (ctx != NULL)
    {
        for (i = 0; i < ctx->reportCount; ++i)
        {
            if (ctx->inputReportFormatters[i].context != NULL)
            {
                osFreeMemory(ctx->inputReportFormatters[i].context);
                ctx->inputReportFormatters[i].context = NULL;
            }
        }


        Cirque_HidHw->Delete(ctx->hidHw);
    }
}
#endif //NO_HID_DELETE

static Cirque_Status_t Hid_FormatAndSendContact(
    CRQ_HID_t   handle,
    Contacts_t  *contactData
    )
{
    osStatus                status = osErrorOS;
    Hid_Ctx_t               *ctx = (Hid_Ctx_t*)handle;
    bool                    isAbsolute;
    bool                    isAdvanced;
    bool                    doesCurrentDataHavePhysicalPresence;
    Hid_InputReportMode_t   inputReportMode;
    int                     i;
    uint16_t                length = sizeof(ctx->lastReportBuffer) / sizeof(ctx->lastReportBuffer[0]);

    if ((handle == NULL) ||
        (contactData == NULL))
    {
        return (Cirque_Status_t)osErrorParameter;
    }

    if ( !FeedControl__IsFeedEnabled_ActiveInterface() )
    {
        return (Cirque_Status_t)osOK;
    }

    // Determine which report format is active
    isAbsolute = FeedControl__IsFeedTypeAbsolute_ActiveInterface();
    isAdvanced = FeedControl__IsFeedTypeAdvanced_ActiveInterface();

    // Select appropriate output mode
    if (isAdvanced)
    {
        if (isAbsolute) inputReportMode = Hid_InputReportMode_Advanced_Absolute;
        else            inputReportMode = Hid_InputReportMode_Advanced_Relative;
    }
    else
    {
        if (isAbsolute) inputReportMode = Hid_InputReportMode_Absolute;
        else            inputReportMode = Hid_InputReportMode_Relative;
    }

    doesCurrentDataHavePhysicalPresence = ((contactData->contactValidMask != 0) || (contactData->buttons != 0)) ? true : false;

    // Are we transitioning report types
    if ((inputReportMode != ctx->previousReportMode) && (ctx->lastReportHadPhysicalPresence))
    {
        Hid_InputReportMode_t tempReportMode = inputReportMode;

        // Keep old report mode
        inputReportMode = (Hid_InputReportMode_t)ctx->previousReportMode;

        // If current data doesn't have physical presence, then let the
        // previousReportMode field be updated.
        if (!doesCurrentDataHavePhysicalPresence)
        {
            ctx->previousReportMode = tempReportMode;
        }

        ctx->lastReportHadPhysicalPresence = doesCurrentDataHavePhysicalPresence;

        // Clear contacts
        memset(contactData, 0, sizeof(*contactData));
    }
    else
    {
        ctx->lastReportHadPhysicalPresence = doesCurrentDataHavePhysicalPresence;
        ctx->previousReportMode = inputReportMode;
    }

    // Call the associated formatter function
    // Search through Formatter list and call all that apply
    for (i = 0; i < ctx->reportCount; ++i)
    {
        if ((ctx->inputReportFormatters[i].handler->inputReportMode == inputReportMode) ||
            (ctx->inputReportFormatters[i].handler->inputReportMode == Hid_InputReportMode_All))
        {
            status = ctx->inputReportFormatters[i].handler->Formatter(&ctx->inputReportFormatters[i].context, ctx->hidHw, contactData, ctx->lastReportBuffer, &length);
            if (status == HID_NO_REPORT_RETURN_VALUE)
            {
                // This is OK if the formatter deems there to be no important data to report
                status = osOK;
                continue;
            }
            
            if (status == osOK)
            {
                // Send HID data to the HW layer for transmission
                ctx->lastReportLength = length;
                status = (osStatus)Cirque_HidHw->PendData(ctx->hidHw, length, ctx->lastReportBuffer);
            }
        }
    }

    
    return (Cirque_Status_t)status;
}

static Cirque_Status_t Hid_GetBuffer (
    CRQ_HID_t   handle,
    uint8_t     **buffer,
    uint16_t    *bufferSize
    )
{
    Hid_Ctx_t   *ctx = (Hid_Ctx_t*)handle;

    if ((ctx == NULL))
    {
        return Cirque_ErrorParameter;
    }

    return Cirque_HidHw->GetBuffer(ctx->hidHw, buffer, bufferSize);
}

static Cirque_Status_t Hid_PendInputReport (
    CRQ_HID_t   handle,
    uint16_t    size,
    uint8_t     *data
    )
{
    Hid_Ctx_t *ctx = ( Hid_Ctx_t* ) handle;
    return Cirque_HidHw->PendData( ctx->hidHw, size, data );
}


const CRQ_HidFunctions_t  Cirque_Hid = {
    .Init = Hid_Init,
#if (NO_HID_DELETE == 0)
    .Delete = Hid_Delete,
#endif
    .FormatAndSend = Hid_FormatAndSendContact,
    .GetBuffer = Hid_GetBuffer,
    .PendInputReport = Hid_PendInputReport,
};

osStatus RequestHandler(
    CRQ_HID_t           hHID,
    Hid_RequestType_t   requestType,
    Hid_ReportType_t    reportType,
    uint8_t             reportId,
    CRQ_HidData_t       *hidData
    )
{
    osStatus                    status = osOK;
    Hid_Ctx_t                   *ctx = (Hid_Ctx_t*)hHID;
    HidHandler_IdHandlerPair_t const *const *handlerArray = NULL;
    uint8_t                     handlerCount = 0, i;

    // Check input parameters
    if ((ctx == NULL) ||
        (requestType >= HID_Req_MAX) || (requestType == HID_Req_Invalid) ||
        ((hidData == NULL) && (hidData->validCount != 0))
        )
    {
        return osErrorParameter;
    }

    // Search through report handlers for a match
    if (ctx->reportHandlers != NULL)
    {
        switch (reportType)
        {
        case HID_Rep_Output:
            handlerCount = ctx->reportHandlers->outputHandlerCount;
            handlerArray = ctx->reportHandlers->OutputReportHandlers;
            break;
        case HID_Rep_Feature:
            handlerCount = ctx->reportHandlers->featureHandlerCount;
            handlerArray = ctx->reportHandlers->FeatureReportHandlers;
            break;
        default:
            break;
        }
    }

    for (i = 0; i < handlerCount; ++i)
    {
        if (reportId == handlerArray[i]->id)
        {
            status = handlerArray[i]->Handler(hHID, ctx->sensor, requestType, hidData);
            break;
        }
    }

    if (i >= handlerCount)
    {
        // handle our vendor-defined actions
        if (requestType == HID_Req_VendorDefined)
        {
            if (reportType == HID_Rep_Feature)
            {
                switch (reportId)
                {
                case HID_Rep_ID_ReportDescriptor:
                    // Casting const pointer to non-const. Since data is bi-directional
                    // we can't declare data as const.
                    hidData->validCount = 1;
                    hidData->data[0] = (uint8_t*)ctx->reportDescriptor;
                    hidData->lengths[0] = ctx->reportDescriptorLength;
                    break;
                default:
                    status = osErrorOS;
                    break;
                }
            }

#if (HID_TP_DISABLE_FEATURE == 1)
            if ((reportType == 0x00) && (reportId == 0x00))
            {
                uint8_t cirqueCommand = hidData->data[0][0];

                switch (cirqueCommand)
                {
                case (HID_Cirque_TPDisable_status):
                {
                    uint8_t status = hidData->data[0][1];
                    TPDisableHIDCallback((status == 0x00) ? false : true);
                    break;
                }
                default:
                    break;
                }
            }
#endif //HID_TP_DISABLE_FEATURE

        }
        else
        {
            // handle all other actions
            status = CommandProcess(ctx, requestType, reportType, reportId, &hidData->data[0], &hidData->lengths[0]);
            if (hidData->data[0] == NULL)
            {
                hidData->validCount = 0;
            }
            else
            {
                hidData->validCount = 1;
            }
        }
    }

    return status;
}



/******* Helper functions *******/
osStatus CommandProcess(
    Hid_Ctx_t           *ctx,
    Hid_RequestType_t   requestType,
    Hid_ReportType_t    reportType,
    uint8_t             reportId,
    uint8_t             **data,
    uint16_t            *size
    )
{
    //HID_output_is_cmd_response = false;

    switch (requestType)
    {
    case HID_Req_Reset:
        Cirque_ResetRequest(CRQ_ResetFromHost, ResetCompleted, ctx->hidHw);
        break;

    case HID_Req_GetReport:
    {
        switch (reportType)
        {
        case HID_Rep_Input:
        {
            // report IDs HID_REPORTID_TOUCHPAD and HID_REPORTID_MOUSE are valid
            if (reportId == HID_Rep_ID_Touchpad ||
                reportId == HID_Rep_ID_Mouse)
            {
                *size = ctx->lastReportLength;
                if (ctx->lastReportLength == 0)
                    *data = NULL;
                else
                    *data = ctx->lastReportBuffer;
                /*if (HID_input_report_valid &&
                    (HID_reports_get_current_input_report_ID() == reportId))
                {
                    HID_out = HID_reports_get_current_input_report();
                    HID_output_is_cmd_response = true;
                }*/
            }
            break;
        }

        case HID_Rep_Feature:
        {
            switch (reportId)
            {                        
            default:
                *data = NULL;
                *size = 0;
                break;
            }
            break;
        }

        case HID_Rep_Output:
            // output type is invalid for get report
        default:
            *data = NULL;
            *size = 0;
            break;
        }
        break;
    }

    case HID_Req_SetReport:
    {
        switch (reportType)
        {
        case HID_Rep_Feature:
        {
            switch (reportId)
            {
            default:
                *data = NULL;
                *size = 0;
                break;
            }
            break;
        }

        case HID_Rep_Output:
            // no output reports
        case HID_Rep_Input:
            // input type is invalid for set report
        default:
            break;
        }
        break;
    }

    case HID_Req_GetIdle:
    case HID_Req_SetIdle:
    case HID_Req_GetProtocol:
    case HID_Req_SetProtocol:
        // these are obsolete commands
        break;

    case HID_Req_SetPower:
    {
        reportId &= 1;

        if (reportId == HID_power_state_on)
        {
            Cirque_HidPowerTransition( HID_power_state_on );
        }
        else if (reportId == HID_power_state_sleep)
        {
            Cirque_HidPowerTransition( HID_power_state_sleep );

            Cirque_HidHw->Clear( ctx->hidHw );  // Clear out any pending packets ( And for HID over I2C, deassert HostDR )
        }
        break;
    }
	
    default:
        break;
    }

    return osOK;
}

static void ResetCompleted(void *ctx)
{
    CRQ_HidHw_t hHidHw = (CRQ_HidHw_t*)ctx;

    Cirque_HidHw->Reset(hHidHw);
}

CRQ_HidHw_t GetHidHwContext( CRQ_HID_t hHID )
{
    Hid_Ctx_t *ctx = ( Hid_Ctx_t* ) hHID;
    return ctx->hidHw;
}
