/* 
 * HidHandler_HapticDynamicPalmRejection.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */

#if (HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == 3)

#include <string.h>
#include <stdint.h>

#include "HapticService.h"
#include "Hid.h"
#include "HidHandler_HapticDynamicPalmRejection.h"
#include "CRQ_DebugOutApi_UART.h"
static osStatus FeatureReportHandler_HapticDynamicPalmRejection(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData)
{
    osStatus status = osErrorParameter;
    if ((requestType == HID_Req_GetReport) &&
        (hidData != NULL))
    {
        HapticService_ProcessHIDGetDynamicPalmRejectionFeature(hidData);
        status = osOK;
    }

    if ((requestType == HID_Req_SetReport) &&
        (hidData != NULL))
    {
        HapticService_ProcessHIDSetDynamicPalmRejectionFeature(hidData->data[0], hidData->lengths[0]);
        hidData->validCount = 0;
        hidData->data[0] = NULL;
        hidData->lengths[0] = 0;

        status = osOK;
    }
    return status;
}

const HidHandler_IdHandlerPair_t HidHandler_HapticDynamicPalmRejection_FeatureReport =
{
    .id = HID_Rep_ID_HapticDynamicPalmRejction,
    .Handler = FeatureReportHandler_HapticDynamicPalmRejection,
};

#endif //(HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == 3)
