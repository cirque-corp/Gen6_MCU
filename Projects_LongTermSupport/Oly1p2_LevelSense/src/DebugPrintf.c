#include "DebugPrintf.h"

#if DEBUG_PRINTF_ENABLED

#include <stdarg.h>
#include <stdio.h>

#include "CustomMeas_Olympus.h"
#include "HidReportIds.h"

#define MAX_DEBUG_STRING_LENGTH 512U

static uint8_t DebugSendBuffer[MAX_DEBUG_STRING_LENGTH + 6U];
static char DebugString[MAX_DEBUG_STRING_LENGTH];
static CRQ_HID_t DebugHidHandle = NULL;

void DebugPrintf_Init(CRQ_HID_t hHID)
{
	DebugHidHandle = hHID;
}

void SendStringDebugReport(const char* str, uint16_t length)
{
	if((str == NULL) || (DebugHidHandle == NULL))
	{
		return;
	}

	// add I2CHID header
	// DebugSendBuffer[0] is not used
	DebugSendBuffer[1] = CUSTOMMEAS_I2C_INPUT_REPORT_LENGTH & 0xFF; // ignored by host
	DebugSendBuffer[2] = (CUSTOMMEAS_I2C_INPUT_REPORT_LENGTH >> 8) & 0xFF;
	DebugSendBuffer[3] = HID_Rep_ID_DebugString;

	// add message content
	char* pResultBuffer = (char*)&DebugSendBuffer[6];
	uint16_t resultIndex = 0;
	if(length > MAX_DEBUG_STRING_LENGTH)
	{
		length = MAX_DEBUG_STRING_LENGTH;
	}

	for(uint16_t i = 0; i < length; ++i)
	{
		pResultBuffer[resultIndex] = str[i];
		resultIndex++;
	}

	// add num valid bytes
	DebugSendBuffer[4] = resultIndex & 0xFF;
	DebugSendBuffer[5] = (resultIndex >> 8) & 0xFF;
	Cirque_Hid.PendInputReport(DebugHidHandle, 5 + resultIndex, &DebugSendBuffer[1]);
}

void DebugPrintf(const char* format, ...)
{
	if(format == NULL)
	{
		return;
	}

	va_list args;
	va_start(args, format);
	int charsWritten = vsnprintf(DebugString, MAX_DEBUG_STRING_LENGTH, format, args);
	va_end(args);

	if(charsWritten <= 0)
	{
		return;
	}

	uint16_t sendLength = (charsWritten >= (int)MAX_DEBUG_STRING_LENGTH) ? (MAX_DEBUG_STRING_LENGTH - 1U) : (uint16_t)charsWritten;
	SendStringDebugReport(DebugString, sendLength);
}

#else

void DebugPrintf_Init(CRQ_HID_t hHID)
{
	(void)hHID;
}

void SendStringDebugReport(const char* str, uint16_t length)
{
	(void)str;
	(void)length;
}

void DebugPrintf(const char* format, ...)
{
	(void)format;
}

#endif
