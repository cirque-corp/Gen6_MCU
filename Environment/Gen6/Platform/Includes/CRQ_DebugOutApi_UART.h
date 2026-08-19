#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CRQ_DEBUG_OUT_API_UART_H__
#define __CRQ_DEBUG_OUT_API_UART_H__

#include "CRQ_DebugOutApi.h"

extern const CRQ_DebugOutApi_t Cirque_DebugOutApi_UART_Functions;

void Cirque_DebugOutApi_UART_ProcessRxData();

#endif //__CRQ_DEBUG_OUT_API_UART_H__


#ifdef __cplusplus
}
#endif
