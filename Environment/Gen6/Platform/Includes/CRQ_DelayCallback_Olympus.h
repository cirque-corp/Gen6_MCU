#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CRQ_DELAY_CALLBACK_API_OLYMPUS_H__
#define __CRQ_DELAY_CALLBACK_API_OLYMPUS_H__

#include "CRQ_DelayCallbackApi.h"

#if (DELAY_CALLBACK == 1)

void DelayCallback_Init();
void DelayCallback_Timer_Process(uint32_t currentTimestamp);
void Cirque_DelayCallback_PowerManagementCheck(void);

#endif // (DELAY_CALLBACK == 1)

#endif //__CRQ_DELAY_CALLBACK_API_OLYMPUS_H__


#ifdef __cplusplus
}
#endif
