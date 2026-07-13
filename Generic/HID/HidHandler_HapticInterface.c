/* 
 * HidHandler_HapticInterface.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */
#if (HAPTIC_FEATURE == 1)

#include <string.h>
#include <stdint.h>

#include "HapticService.h"
#include "Hid.h"
#include "HidHandler_HapticInterface.h"
#include "CRQ_DebugOutApi_UART.h"
static osStatus FeatureReportHandler_HapticInterface(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData)
{
    osStatus status = osErrorParameter;
    //Cirque_DebugOutApi_UART_Functions.SendByte( 0x0b);
    if ((requestType == HID_Req_GetReport) &&
        (hidData != NULL))
    {
        HapticService_ProcessHIDGetFeature(hidData);
       // Cirque_DebugOutApi_UART_Functions.SendByte( 0x0c);
        status = osOK;
    }

    if ((requestType == HID_Req_SetReport) &&
        (hidData != NULL))
    {
    	//Cirque_DebugOutApi_UART_Functions.SendByte( 0x0d);
        HapticService_ProcessHIDSetFeature(hidData->data[0], hidData->lengths[0]);
        hidData->validCount = 0;
        hidData->data[0] = NULL;
        hidData->lengths[0] = 0;

        status = osOK;
    }
    return status;
}

const HidHandler_IdHandlerPair_t HidHandler_HapticInterface_FeatureReport =
{
    .id = HID_Rep_ID_HapticInterface,
    .Handler = FeatureReportHandler_HapticInterface,
};

#endif //(HAPTIC_FEATURE == 1)

