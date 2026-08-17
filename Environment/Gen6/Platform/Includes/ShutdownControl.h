#ifdef __cplusplus
extern "C" {
#endif

#ifndef __SHUTDOWN_CONTROL_H__
#define __SHUTDOWN_CONTROL_H__

#include <stdbool.h>

void ShutdownControl_Init(void);
void ShutdownControl_Process(void);
void ShutdownControl_Shutdown(void);

#endif // __SHUTDOWN_CONTROL_H__

#ifdef __cplusplus
}
#endif