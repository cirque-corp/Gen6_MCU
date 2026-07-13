
#ifndef __CRQ_HOSTDATAREADYAPI_GPIO_H__
#define __CRQ_HOSTDATAREADYAPI_GPIO_H__


#include "CRQ_HostDataReadyApi.h"

extern const CRQ_HostDataReadyApi_t *Cirque_HostDataReadyApi;


#if (HOST_DR_USE_DELAY == 1)
void HostDataReady_ProcessDelay(void);
#endif

#endif /* __CRQ_HOSTDATAREADYAPI_GPIO_H__ */
