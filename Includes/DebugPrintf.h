#ifndef DEBUG_PRINTF_H
#define DEBUG_PRINTF_H

#include <stdint.h>
#include "Hid.h"

#ifndef DEBUG_PRINTF_ENABLED
#if defined(NDEBUG)
#define DEBUG_PRINTF_ENABLED 0
#else
#define DEBUG_PRINTF_ENABLED 1
#endif
#endif

void DebugPrintf_Init(CRQ_HID_t hHID);
void SendStringDebugReport(const char* str, uint16_t length);
void DebugPrintf(const char* format, ...);

#if DEBUG_PRINTF_ENABLED
#define DEBUG_PRINTF(...) DebugPrintf(__VA_ARGS__)
#else
#define DEBUG_PRINTF(...) ((void)0)
#endif

#endif // DEBUG_PRINTF_H
