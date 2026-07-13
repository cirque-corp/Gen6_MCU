
#include <string.h>
#include "CRQ_DelayCallback_Olympus.h"
#include "CRQ_TimestampApi.h"
#include "PowerManager.h"
#include "PlatformFunctions.h"

#if (ALL_IN_ONE_COMPILE == 1)
#include "ProjectConfig.h"
#endif

#if !defined(DELAY_CALLBACK_REQUEST_SLOTS)
#define DELAY_CALLBACK_REQUEST_SLOTS 2
#endif

#if (DELAY_CALLBACK == 1)

typedef struct DelayCallbackData_t
{
	CRQ_DelayCallbackFunc_t	func;
	void 					*context;
	void					*data;
	uint32_t				wakeupTimestamp;
} DelayCallbackData_t;

static DelayCallbackData_t RequestSets[DELAY_CALLBACK_REQUEST_SLOTS];

void DelayCallback_Init()
{
	memset(&RequestSets, 0, sizeof(RequestSets));
}

void DelayCallback_Timer_Process(uint32_t currentTimestamp)
{
	for(int i = 0; i < sizeof(RequestSets)/sizeof(RequestSets[0]); ++i)
	{
		if(RequestSets[i].func != NULL)
		{
			uint32_t diffTime = currentTimestamp - RequestSets[i].wakeupTimestamp;

            // To judge difference in timestamp, we need to be careful to manage roll-over
            // properly. There is also a very narrow range of diffTime that is valid. For
            // any value outside that range we can default it to be considered triggered.
            // Valid range of diffTime: from (2^32 - DELAY_CALLBACK_MAX_TIME_US) to 
            // one timer tick interval (ie TIMESTAMP_TICK_INTERVAL_US). Because we are using
            // unsigned values, we could say the triggered range is anything less than
            // (2^32 - DELAY_CALLBACK_MAX_TIME_US). If the timer tick doesn't trigger for
            // some very long time, we've maximized our chances of not locking up the
            // delayed callback array.
			if( diffTime < (UINT32_MAX - DELAY_CALLBACK_MAX_TIME_US) )
			{
				CRQ_DelayCallbackFunc_t function = RequestSets[i].func;
				RequestSets[i].func = NULL;

				function(RequestSets[i].context, RequestSets[i].data);
			}
		}
	}
}

void Cirque_DelayCallback_PowerManagementCheck(void)
{
	for(int i = 0; i < sizeof(RequestSets)/sizeof(RequestSets[0]); ++i)
	{
		if(RequestSets[i].func != NULL)
		{
			PowerManager_SuspendLowPowerUntil( RequestSets[i].wakeupTimestamp );
		}
	}
}

bool Cirque_DelayCallback( CRQ_DelayCallbackFunc_t function, void *context, void *data, uint32_t delayUs )
{
	bool rc = false;
	DelayCallbackData_t *nextEmpty = NULL;
	DelayCallbackData_t *matchFuncAndCtx = NULL;

	if((function == NULL) || (delayUs > DELAY_CALLBACK_MAX_TIME_US)) return false;

	for(int i = 0; i < sizeof(RequestSets)/sizeof(RequestSets[0]); ++i)
	{
		if((nextEmpty == NULL) && (RequestSets[i].func == NULL))
		{
			nextEmpty = &RequestSets[i];
		}
		else if((RequestSets[i].func == function) && (RequestSets[i].context == context))
		{
			matchFuncAndCtx = &RequestSets[i];
			break;
		}
	}

	DelayCallbackData_t *bestFit = (matchFuncAndCtx != NULL) ? matchFuncAndCtx : nextEmpty;

	if(bestFit != NULL)
	{
		uint32_t interruptStatus = Platform_DisableInterrupts();
		uint32_t currentTimestamp = Cirque_GetTimestampUs();

		bestFit->func = function;
		bestFit->context = context;
		bestFit->data = data;
		bestFit->wakeupTimestamp = delayUs + currentTimestamp;

		Platform_EnableInterrupts(interruptStatus);
		rc = true;
	}

	return rc;
}

bool Cirque_DelayCallback_Cancel( CRQ_DelayCallbackFunc_t function, void *context)
{
    bool retval = false;
    DelayCallbackData_t *nextEmpty = NULL;
    DelayCallbackData_t *matchFuncAndCtx = NULL;

    for(int i = 0; i < sizeof(RequestSets)/sizeof(RequestSets[0]); ++i)
    {
        if((nextEmpty == NULL) && (RequestSets[i].func == NULL))
        {
            nextEmpty = &RequestSets[i];
        }
        else if((RequestSets[i].func == function) && (RequestSets[i].context == context))
        {
            matchFuncAndCtx = &RequestSets[i];
            break;
        }
    }

    DelayCallbackData_t *bestFit = (matchFuncAndCtx != NULL) ? matchFuncAndCtx : nextEmpty;

    if(bestFit != NULL)
    {
        bestFit->func = NULL;
        bestFit->context = NULL;
        bestFit->data = NULL;
        bestFit->wakeupTimestamp = 0;
        retval = true;
    }

    return retval;
}
#endif // (DELAY_CALLBACK == 1)
