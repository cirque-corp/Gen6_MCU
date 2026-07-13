#include "HidHandler_Serial.h"
#include <string.h>
#include "GenericRingBuffer.h"
#include "PlatformFunctions.h"

typedef struct HidSerialData_t
{
    HidSerial_ByteReceivedCallback_t rxDataCallback;
    CRQ_HID_t hHID;
    const CRQ_HidFunctions_t *HidFuncs;
#if (HID_SERIAL_RUNTIME_DISABLE == 1)
    bool isDisabled;
#endif

} HidSerialData_t;

static HidSerialData_t Context;

RingBuffer HidSerialOutputRingBuffer;
RingBuffer HidSerialInputRingBuffer;

osStatus HidSerial_Init( HidSerial_ByteReceivedCallback_t rxDataCallback, CRQ_HID_t hHID, const CRQ_HidFunctions_t *hidFuncs,
						 uint8_t* pHidSerialOutputBuffer, uint32_t HidSerialOutputBufferSize,
						 uint8_t* pHidSerialInputBuffer, uint32_t HidSerialInputBufferSize)
{
    Context.rxDataCallback = rxDataCallback;
    Context.hHID = hHID;
    Context.HidFuncs = hidFuncs;
#if (HID_SERIAL_RUNTIME_DISABLE == 1)
    Context.isDisabled = false;
#endif

    rb_init( &HidSerialOutputRingBuffer, pHidSerialOutputBuffer, HidSerialOutputBufferSize );
    rb_init( &HidSerialInputRingBuffer, pHidSerialInputBuffer, HidSerialInputBufferSize );
    
    return osOK;
}

#if (HID_SERIAL_RUNTIME_DISABLE == 1)
void HidSerial_EnableDisable(bool disable)
{
	uint32_t intState = (uint32_t)Platform_DisableInterrupts();

	if(disable)
	{
		rb_empty(&HidSerialOutputRingBuffer);
		rb_empty(&HidSerialInputRingBuffer);
	}

	Context.isDisabled = disable;

	Platform_EnableInterrupts(intState);
}
#endif //(HID_SERIAL_RUNTIME_DISABLE == 1)


static osStatus OutputReportHandler(
    CRQ_HID_t           handle,
    Sensor_t            *sensor,
    Hid_RequestType_t   requestType,
    CRQ_HidData_t       *hidData
    )
{
    size_t serialDataLength;
    osStatus retVal = osOK;
    (void)handle;
    (void)sensor;
    (void)requestType;

#if (HID_SERIAL_RUNTIME_DISABLE == 1)
    if(Context.isDisabled == false)
#endif
    {
		for ( size_t i = 0; i < hidData->validCount; ++i )
		{
			serialDataLength = hidData->data[i][3];

			if(rb_remain(&HidSerialInputRingBuffer) < serialDataLength)
			{
				retVal = osErrorNoMemory;
				break;
			}

			rb_write( &HidSerialInputRingBuffer, &hidData->data[i][4], serialDataLength );

		}
    }

#if (HID_SERIAL_RUNTIME_DISABLE == 1)
    else
	{
    	retVal = osErrorTimeoutResource;
	}
#endif

    hidData->validCount = 0;
    hidData->data[0] = NULL;
    hidData->lengths[0] = 0;

    return retVal;
}

const HidHandler_IdHandlerPair_t HidHandler_Serial_OutputReport = {
    .id = HID_Rep_ID_Serial,
    .Handler = OutputReportHandler,
};

osStatus HidSerial_SendData( uint8_t *buffer, size_t length )
{
#if (HID_SERIAL_RUNTIME_DISABLE == 1)
    if(Context.isDisabled == false)
#endif
    {
		uint32_t intState = (uint32_t)Platform_DisableInterrupts();
		if(rb_remain(&HidSerialOutputRingBuffer) < length)
		{
			Platform_EnableInterrupts(intState);
			return osErrorNoMemory;
		}

		rb_write( &HidSerialOutputRingBuffer, buffer, length );
		Platform_EnableInterrupts(intState);
    }
	return osOK;
}

osStatus HidSerial_CanSendData( uint32_t dataSize )
{
#if (HID_SERIAL_RUNTIME_DISABLE == 1)
    if(Context.isDisabled == false)
#endif
    {
		if(rb_remain(&HidSerialOutputRingBuffer) >= dataSize)
			return osOK;
    }
	
	return osErrorNoMemory;
}

osStatus HidSerial_Process()
{
	// process serial data in the inbound queue
	uint8_t byteVal;
	uint32_t intState = (uint32_t)Platform_DisableInterrupts();
	while( !rb_is_empty(&HidSerialInputRingBuffer) )
	{
		rb_read(&HidSerialInputRingBuffer, &byteVal, 1, true);
		Context.rxDataCallback( byteVal );
	}
	Platform_EnableInterrupts(intState);
	
	// Push out serial data over HID, if any
	while( !rb_is_empty(&HidSerialOutputRingBuffer) )
	{
		uint8_t reportBuffer[HID_SERIAL_I2C_INPUT_REPORT_LENGTH];
		size_t sendLength = rb_used(&HidSerialOutputRingBuffer);
		
		if (sendLength > HID_SERIAL_DATA_BYTES_PER_REPORT)
		{
			sendLength = HID_SERIAL_DATA_BYTES_PER_REPORT;
		}
		
		reportBuffer[0] = HID_SERIAL_I2C_INPUT_REPORT_LENGTH;
		reportBuffer[1] = 0;
		reportBuffer[2] = HID_Rep_ID_Serial;
		reportBuffer[3] = (uint8_t)sendLength;
		
		//uint32_t intState = (uint32_t)Platform_DisableInterrupts();
		rb_read(&HidSerialOutputRingBuffer, &reportBuffer[4], sendLength, false);
		//Platform_EnableInterrupts(intState);
		
		if (Context.HidFuncs->PendInputReport( Context.hHID, sizeof(reportBuffer), reportBuffer ) == Cirque_OK)
		{
			//uint32_t intState = (uint32_t)Platform_DisableInterrupts();
			rb_read_commit(&HidSerialOutputRingBuffer, sendLength);
			//Platform_EnableInterrupts(intState);
		}
		else
		{
			break;
		}
	}
	
	return osOK;
}

bool HidSerial_IsSendBufferEmpty()
{
	return rb_is_empty(&HidSerialOutputRingBuffer);
}

bool HidSerial_IsReceiveBufferEmpty()
{
	return rb_is_empty(&HidSerialInputRingBuffer);
}

/****** Helper functions ******/


