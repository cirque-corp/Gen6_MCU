/*
 * HidHandler_BoreasHaptic.c
 *
 * Copyright (c) 2022 Cirque Corp. Restrictions apply.
 * See: www.cirque.com/sw-license
 */

#include <string.h>
#include <stdint.h>

//#include "boreas_service.h"
#include "Utils.h"

#include "HidHandler_SerialPassthrough.h"
//#warning include "HapticCommunication_UART.h" for debug only
//#include "HapticCommunication_UART.h"
#include "ProjectConfig.h"



typedef enum
{
	BL_cmd_serial_passthrough_config,
	BL_cmd_serial_passthrough_read,
	BL_cmd_serial_passthrough_write,
	BL_cmd_serial_passthrough_finish
} Passthrough_cmd;

static Serial_App_If_t  App_FW = {NULL,NULL,NULL,NULL,NULL};

bool Hid_Serial_Passthrough_Init(
        Hid_SerialPassthrough_PortConfig configure,
        Hid_SerialPassthrough_Read read,
        Hid_SerialPassthrough_Write write,
        Hid_SerialPassthrough_Finish finish,
        Hid_SerialPassthrough_SetupRead setupRead)
{
	if((configure != NULL) && (read != NULL) && (write != NULL))
	{
		App_FW.SerialPortConfig = configure;
		App_FW.SerialPortRead= read;
		App_FW.SerialPortWrite = write;
		App_FW.SerialPortFinish = finish;
		App_FW.SerialPortSetupRead = setupRead;
		return true;
	}
	else
	{
		return false;
	}

}

static osStatus FeatureReportHandler_SerialPassthrough(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData)
{
    osStatus status = osOK;
    uint8_t const *pReport;
    uint8_t passthroughStat;
    (void)sensor;

    if ((handle == NULL) ||
        (hidData == NULL))
    {
        return osErrorParameter;
    }

    if (requestType == HID_Req_GetReport)
    {
        uint16_t dataLength = 0;
        uint8_t  *pData = NULL;
    	if(App_FW.SerialPortRead == NULL )
    	{
    		return osErrorResource;
    	}
		hidData->validCount = 1;
		uint8_t *buffer = hidData->data[0];
		pData = buffer + 6; // actual data starts. 		buffer[0,1] packet length, buffer[2] - report ID, pbuff[3,4] - actual data length buffer[5] - status
    	App_FW.SerialPortRead(&dataLength, pData, &passthroughStat);

		hidData->lengths[0] = dataLength + 1 /*report ID*/ + 1 /*status*/ + 2 /*packet length*/ + 2 /*actual length*/ ;
		uint16_t buffer_size = HID_SERIAL_PASSTHROUGH_REPORT_SIZE;
		*(buffer++) = (uint8_t)(buffer_size & 0xFF);
		*(buffer++) = (uint8_t)((buffer_size >> 8) & 0xFF);
		*(buffer++) = HID_Rep_ID_SerialPassthrough;
		*(buffer++) = (uint8_t)(dataLength & 0xFF);
		*(buffer++) = (uint8_t)((dataLength >> 8) & 0xFF);

		*(buffer++) = passthroughStat;
    }
    else if ((requestType == HID_Req_SetReport) && (hidData != NULL))
    {
        pReport = &((hidData->data[0])[3]);
        uint8_t cmd = *pReport;
        //char debugBuff[20];
        status = osOK;

        switch (cmd)
        {
			// designed for updating FW of downstream device.
			// It acts as a bridge between HID and serial interfaces.
			case BL_cmd_serial_passthrough_config :
			{
				status = App_FW.SerialPortConfig();
				pReport++;

                break;
            }
            case BL_cmd_serial_passthrough_read:
            {
                uint16_t readLen;

                pReport++;
                pReport = LE_get_u16(pReport, &readLen);

                App_FW.SerialPortSetupRead(readLen);
                break;
            }
            case BL_cmd_serial_passthrough_write :
            {
                uint16_t Length;

                pReport++;
                // get num bytes
                /*
                HapticCommunication_SendByte(*pReport);
                HapticCommunication_SendByte(*(pReport+1));
                HapticCommunication_SendByte(*(pReport+2));
                HapticCommunication_SendByte(*(pReport+3));
				*/

                pReport = LE_get_u16(pReport, &Length);

                // bail if invalid length
                if (Length > SERIAL_PASSTHROUGH_TOTAL_REPORT_LENGTH)
                {
                    status = osErrorParameter;
                    break;
                }

                // pReport now points to write data

                // get checksum
                //Checksum = *(pReport + Length + 1);
                //Checksum <<= 8;
                //Checksum |= *(pReport + Length);
                // validate checksums match
                //                                       CmdByte  + AddrBytes  + LengthBytes  + DataBytes
                //if( Checksum == Fletcher16( pChecksumStart, 1u    +    4u      +      2u      +  Length) )
                //{
    				status = App_FW.SerialPortWrite(Length, pReport);

                //}
                //else
                //{
                //	status = osErrorParameter;
                //}

				break;
			}
			case BL_cmd_serial_passthrough_finish:
			{
				App_FW.SerialPortFinish();
				break;
			}
			default:
			{
				status = osErrorParameter;
				break;
			}

        }
        hidData->validCount = 0;
        hidData->data[0] = NULL;
        hidData->lengths[0] = 0;

    }
    return status;
}

const HidHandler_IdHandlerPair_t HidHandler_SerialPassthrough = {
    .id = HID_Rep_ID_SerialPassthrough,
    .Handler = FeatureReportHandler_SerialPassthrough
};
