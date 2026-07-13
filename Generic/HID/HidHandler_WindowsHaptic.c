/*
 * HidHandler_WindowsHaptic.c
 *
 * Copyright (c) 2022 Cirque Corp. Restrictions apply.
 * See: www.cirque.com/sw-license
 */

#include <string.h>
#include <stdint.h>

#include "HapticService.h"
#include "Hid.h"
#include "HidHandler_WindowsHaptic.h"

typedef void(*HIDGetFeatureHandler)(CRQ_HidData_t *hidData);
typedef void(*HIDSetFeatureHandler)(uint8_t *data, uint16_t length);

HIDGetFeatureHandler getHandler;
HIDSetFeatureHandler setHandler;

void WindowsHaptic_RegisterCallbacks(
		HIDGetFeatureHandler get,
		HIDSetFeatureHandler set)
{
	getHandler = get;
	setHandler = set;
}


static osStatus FeatureReportHandler_WindowsHaptic(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData)
{
    osStatus status = osErrorParameter;
    (void)handle;
    (void)sensor;

    if ((requestType == HID_Req_GetReport) &&
        (hidData != NULL))
    {
        getHandler(hidData);

        status = osOK;
    }

    if ((requestType == HID_Req_SetReport) &&
        (hidData != NULL))
    {
        setHandler(hidData->data[0], hidData->lengths[0]);

        hidData->validCount = 0;
        hidData->data[0] = NULL;
        hidData->lengths[0] = 0;

        status = osOK;
    }
    return status;
}

const HidHandler_IdHandlerPair_t HidHandler_WindowsHaptic_FeatureReport =
{
    .id = HID_Rep_ID_WindowsHaptic,
    .Handler = FeatureReportHandler_WindowsHaptic,
};

