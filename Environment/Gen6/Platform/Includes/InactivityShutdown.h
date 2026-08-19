#ifdef __cplusplus
extern "C" {
#endif

#ifndef __INACTIVITY_SHUTDOWN_H__
#define __INACTIVITY_SHUTDOWN_H__

#include <stdint.h>

void InactivityShutdown_Init(uint32_t timeoutUs);
void InactivityShutdown_NotifyActivity(void);
void InactivityShutdown_Process(void);

#endif // __INACTIVITY_SHUTDOWN_H__

#ifdef __cplusplus
}
#endif