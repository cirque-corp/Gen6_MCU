
/**
 ******************************************************************************
 * @file    CRQ_DebugOutApi_HIDSerial.c
 * @brief   This file contains the implementation of the Debug Out API for 
 *			HID serial
 *
 * @date    2018-12-12
 * @copyright (C) 2018 by Cirque Corporation
 *            Restrictions apply. www.cirque.com/sw-license
 *
 ******************************************************************************
 */

#include <stdint.h>
#include <string.h>

#include "QuickMeasView.h"
#include "CRQ_DebugOutApi.h"
#include "CRQ_DebugOutApi_HIDSerial.h"
#include "HidHandler_Serial.h"

#include "PlatformFunctions.h"

static CRQ_DebugOut_ByteReceivedCallback_t ByteReceivedCallback;

static bool RegisterCallback(CRQ_DebugOut_ByteReceivedCallback_t callback)
{
    ByteReceivedCallback = callback;
    return true;
}

bool HIDSerial_Init( CRQ_DebugOut_ByteReceivedCallback_t callback /*uint32_t BaudRate*/ )
{
	RegisterCallback(callback);
    return true;
}

void HIDSerial_Deinit(void)
{
    return;
}

void HIDSerial_SendByte( uint8_t ByteToSend )
{   
	HidSerial_SendData(&ByteToSend, 1);
}

void HIDSerial_SendShort( uint16_t ShortToSend )
{
	uint8_t buffer[2] = { (uint8_t)(ShortToSend), 
						(uint8_t)(ShortToSend >> 8) };
	
	HidSerial_SendData(&buffer[0], sizeof(buffer));
}

void HIDSerial_SendLong( uint32_t LongToSend )
{
	uint8_t buffer[4] = { (uint8_t)(LongToSend), 
						(uint8_t)(LongToSend >> 8),
						(uint8_t)(LongToSend >> 16), 
						(uint8_t)(LongToSend >> 24), };

	HidSerial_SendData(&buffer[0], sizeof(buffer));
}

void HIDSerial_SendByteBuffer( uint8_t* pBuffer, uint32_t NumBytes )
{
	HidSerial_SendData(pBuffer, NumBytes);
}
        
void HIDSerial_SendString( int8_t* szString ) 
{
	size_t length = strlen((char*)szString);
	HidSerial_SendData((uint8_t*)szString, length);
}

void HIDSerial_SendSignedValueInAscii( int32_t Value, bool bZeroPad )
{
    uint8_t outputArray[12];
    uint8_t validChars;

    validChars = SignedValueToAsciiString(Value, bZeroPad, outputArray);
    validChars -= 1; // Remove null-termination

	HidSerial_SendData(outputArray, validChars);
}

bool HIDSerial_CanSend( uint32_t dataSize )
{
	return HidSerial_CanSendData( dataSize ) == osOK ? true : false;
}

void HIDSerial_RxCallback(uint8_t* buf, uint32_t length)
{
	if (ByteReceivedCallback != NULL)
	{
		uint32_t i;
		for (i = 0; i < length; ++i)
		{
			ByteReceivedCallback(buf[i]);
		}
	}
}

const CRQ_DebugOutApi_t Cirque_DebugOutApi_HIDSerial_Functions =
{
    .Init = HIDSerial_Init,
    .RegisterCallback = RegisterCallback,
    .SendByte = HIDSerial_SendByte,
    .SendShort = HIDSerial_SendShort,
    .SendLong = HIDSerial_SendLong,
    .SendByteBuffer = HIDSerial_SendByteBuffer,
    .SendString = HIDSerial_SendString,
    .SendSignedValueInAscii = HIDSerial_SendSignedValueInAscii,
    .CanSend = HIDSerial_CanSend,
};

