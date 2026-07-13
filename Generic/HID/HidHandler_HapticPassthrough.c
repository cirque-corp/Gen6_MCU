/* 
 * HidHandler_HapticPassthrough.c
 *
 * Copyright (c) 2021 Cirque Corp. Restrictions apply. 
 * See: www.cirque.com/sw-license
 */

#include <string.h>
#include <stdint.h>

#if (HAPTIC_FEATURE == 1)

#include "HapticService.h"
#include "Hid.h"
#include "HidHandler_HapticPassthrough.h"

#include "CRQ_DebugOutApi_UART.h"


typedef struct HidHapticPassthruData_t
{
    CRQ_HID_t hHID;
    const CRQ_HidFunctions_t *HidFuncs;

} HidHapticPassthruData_t;

static HidHapticPassthruData_t Context;

osStatus HidInputReport_Haptic_Passthru_Init(CRQ_HID_t hHID, const CRQ_HidFunctions_t *hidFuncs)
{

    Context.hHID = hHID;
    Context.HidFuncs = hidFuncs;

	return osOK;
}

void InputReportHandler_HapticPassthrough(uint8_t *inputBuf)
{
	uint8_t reportBuffer[HAPTIC_PASSTHRU_INPUT_REPORT_BUFFER_LEN] ;
	if ( HapticService_GetPassthroughFlag() && inputBuf)
	{
	    HapticService_ResetPassthroughFlag();
		//Cirque_DebugOutApi_UART_Functions.SendByte(0xE9);

		reportBuffer[0] = HAPTIC_PASSTHRU_INPUT_REPORT_SIZE;
		reportBuffer[1] = 0x00;
		reportBuffer[2] = HID_Rep_ID_HapticPassThrough;
		memcpy(&reportBuffer[3], inputBuf, HAPTIC_PASSTHRU_DATA_BYTES);

		if (Context.HidFuncs->PendInputReport( Context.hHID, HAPTIC_PASSTHRU_INPUT_REPORT_SIZE, reportBuffer ) == Cirque_OK)
		{
			//Cirque_DebugOutApi_UART_Functions.SendByte(0xEA);
			//Cirque_DebugOutApi_UART_Functions.SendByte(reportBuffer[0]);

		}
		else
		{
			//Cirque_DebugOutApi_UART_Functions.SendByte(0xEB);
		}
		HapticService_ResetPassthroughFlag();
	}

}
static osStatus OutputReportHandler_HapticPassthrough(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData)
{
    osStatus status = osErrorParameter;

	//Cirque_DebugOutApi_UART_Functions.SendByte(0xBB);


    if ((requestType == HID_Req_SetReport))
    {

        HapticService_ProcessHIDSetReport(hidData->data[0], hidData->lengths[0]);
        hidData->validCount = 0;
        hidData->data[0] = NULL;
        hidData->lengths[0] = 0;

        status = osOK;
    }
    return status;
}





const HidHandler_IdHandlerPair_t HidHandler_HapticPassthrough_OutputReport =
{
    .id = HID_Rep_ID_HapticPassThrough,
    .Handler = OutputReportHandler_HapticPassthrough,
};

#endif //(HAPTIC_FEATURE == 1)
