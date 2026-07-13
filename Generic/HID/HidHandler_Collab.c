#if (COLLAB_TOUCHPAD == 1)
#include <string.h>
#include "HidHandler_Collab.h"
#include "CTP.h"


static osStatus OutputReportHandler(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData
)
{

    uint32_t ledControlBitmask;

    uint8_t buttonEnableBitmask;
    uint8_t breatheCycleCount;




    //parse HID data
    ledControlBitmask = hidData->data[0][3] |
            (hidData->data[0][4] << 8) |
            (hidData->data[0][5] << 16);
    buttonEnableBitmask = hidData->data[0][6];
    breatheCycleCount = hidData->data[0][7] & 0xF;

    CTP_OutputReportCallback(
            ledControlBitmask,
            buttonEnableBitmask,
            breatheCycleCount);

    hidData->validCount = 0;
    hidData->data[0] = NULL;
    hidData->lengths[0] = 0;

    return osOK;
}

const HidHandler_IdHandlerPair_t HidHandler_Collab_OutputReport = {
    .id = HID_Rep_ID_CTP2,
    .Handler = OutputReportHandler,
};

static osStatus Collab_FeatureReportHandler(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData
    )
{
    osStatus status = osErrorParameter;
    uint8_t *buffer;
    uint16_t bufferSize;
    uint16_t maxTapDurationMs;
    CTP_Feature_Type ctp_data;

    Config_HidHandler_Keypad_RW_t *keysConfigRW = (Config_HidHandler_Keypad_RW_t*)(CTP_GetKeypadConfig()->configDataHeader.rwData);

    if ((requestType == HID_Req_GetReport) &&
        (hidData != NULL))
    {
        uint8_t *ptr;

        CTP_GetFeatureReportValues(&ctp_data);
        maxTapDurationMs = keysConfigRW->buttonTapDurationUs / 1000;
        Cirque_Hid.GetBuffer(handle, &buffer, &bufferSize);

        hidData->validCount = 1;
        hidData->data[0] = buffer;
        hidData->lengths[0] = COLLAB_FEATURE_REPORT_SIZE;

        buffer[0] = COLLAB_FEATURE_REPORT_SIZE;
        buffer[1] = 0;
        buffer[2] = HID_Rep_ID_CTP2;

        ptr = LE_set_u16(&buffer[3], maxTapDurationMs);
        ptr = LE_set_u16(ptr, (uint16_t)(ctp_data.LedBreatheDownDurationUs / 1000));
        ptr = LE_set_u16(ptr, (uint16_t)(ctp_data.LedBreatheUpDurationUs / 1000));

        *(ptr++) = ctp_data.LedBreatheMinDutyCycle;
        *(ptr++) = ctp_data.LedBreatheMaxDutyCycle;

        // PWM Settings
        *(ptr++) = ctp_data.PWMDutyCycle[1];
        *(ptr++) = ctp_data.PWMDutyCycle[2];

        ptr = LE_set_u16(ptr, (uint16_t)(ctp_data.DoubleTapWindowUs / 1000));

        status = osOK;
    }
    else if ((requestType == HID_Req_SetReport) &&
            (hidData != NULL))
    {
        uint16_t LedBreatheDownMs, LedBreatheUpMs, doubleTapTiming;
        const uint8_t *ptr = &((hidData->data[0])[3]);

        ptr = LE_get_u16(ptr, &maxTapDurationMs);
        ptr = LE_get_u16(ptr, &LedBreatheDownMs);
        ptr = LE_get_u16(ptr, &LedBreatheUpMs);
        ctp_data.LedBreatheMinDutyCycle = *(ptr++);
        ctp_data.LedBreatheMaxDutyCycle = *(ptr++);

        // PWM Settings
        ctp_data.PWMDutyCycle[1] = *(ptr++);
        ctp_data.PWMDutyCycle[2] = *(ptr++);

        ptr = LE_get_u16(ptr, &doubleTapTiming);


        keysConfigRW->buttonTapDurationUs = maxTapDurationMs * 1000;
        ctp_data.LedBreatheDownDurationUs = LedBreatheDownMs * 1000;
        ctp_data.LedBreatheUpDurationUs = LedBreatheUpMs * 1000;
        if(hidData->lengths[0] >= 15)
            ctp_data.DoubleTapWindowUs = doubleTapTiming * 1000;
        status = osOK;

        CTP_SetFeatureReportValues(&ctp_data);

        hidData->validCount = 0;
        hidData->data[0] = NULL;
        hidData->lengths[0] = 0;
    }

    return status;
}

const HidHandler_IdHandlerPair_t HidHandler_Collab_Feature = {
    .id = HID_Rep_ID_CTP2,
    .Handler = Collab_FeatureReportHandler,
};

#endif //#if (COLLAB_TOUCHPAD == 1)
