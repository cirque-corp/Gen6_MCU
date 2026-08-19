#include "InactivityShutdown.h"

#include <stdbool.h>
#include <stdint.h>

#include "CRQ_TimestampApi.h"
#include "ShutdownControl.h"

static uint32_t lastActivityTimestampUs;
static uint32_t inactivityTimeoutUs;
static bool shutdownTriggered;

void InactivityShutdown_Init(uint32_t timeoutUs)
{
    inactivityTimeoutUs = timeoutUs;
    lastActivityTimestampUs = Cirque_GetTimestampUs();
    shutdownTriggered = false;
}

void InactivityShutdown_NotifyActivity(void)
{
    lastActivityTimestampUs = Cirque_GetTimestampUs();
}

void InactivityShutdown_Process(void)
{
    uint32_t currentTimestampUs;

    if (shutdownTriggered)
    {
        return;
    }

    currentTimestampUs = Cirque_GetTimestampUs();
    if ((uint32_t)(currentTimestampUs - lastActivityTimestampUs) >= inactivityTimeoutUs)
    {
        shutdownTriggered = true;
        ShutdownControl_Shutdown();
    }
}