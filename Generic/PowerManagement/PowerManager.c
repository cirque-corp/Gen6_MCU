#include <stdbool.h>
#include <string.h>

#include "PowerManager.h"
#include "CRQ_PowerApi.h"
#include "CRQ_TimestampApi.h"
#include "PlatformFunctions.h"
#include "TouchpadProfiler.h"
#include "Hid.h"

typedef enum ForceSleepMode_t
{
    ForceSleep_Inactive,
    ForceSleep_Active,
    ForceSleep_RecentlyCanceled,
} ForceSleepMode_t;

typedef struct PowerManager_Data_t
{
    PowerState_t        state;
    bool                dontSuspend;
    bool                dontSuspendLowPower;
    ForceSleepMode_t    forceSleepMode;
    uint32_t            wakupTimestamp;
    uint32_t            maxSuspendTime;
    uint8_t             *powerCommand;
} PowerManager_Data_t;

static PowerManager_Data_t PowerData;

static uint32_t GetSuspendTime( void )
{
    int32_t suspendTimeUs = (int32_t)PowerData.wakupTimestamp - (int32_t)Cirque_GetTimestampUs();
    if ( ( suspendTimeUs <= (int32_t)PowerData.maxSuspendTime ) && ( suspendTimeUs > 0 ) )
    {
        return (uint32_t)suspendTimeUs;
    }
    else
    {
        return 0;
    }
}

static void DoSuspendCPU( void )
{
    uint32_t suspendTimeUs = GetSuspendTime();
    if ( suspendTimeUs != 0 )
    {
    	TouchpadProfiler_ClearAndStart(profiler_power_timer_id, profiler_suspend_event_id);

        Cirque_PowerApi->SuspendCPU_Normal( suspendTimeUs );
        // Note: interrupts can be enabled by this call.

        TouchpadProfiler_StopAndSend(profiler_power_timer_id, profiler_suspend_event_id);
    }
}

static void DoSuspendCPU_LowPower( void )
{
    uint32_t suspendTimeUs = GetSuspendTime();
    if ( suspendTimeUs != 0 )
    {
    	TouchpadProfiler_ClearAndStart(profiler_power_timer_id, profiler_suspend_lowpower_event_id);

        Cirque_PowerApi->SuspendCPU_LowPower( suspendTimeUs );
        // Note: interrupts can be enabled by this call.

        TouchpadProfiler_StopAndSend(profiler_power_timer_id, profiler_suspend_lowpower_event_id);
    }
}

static void ProcessCommand( void )
{
    uint8_t cmd = *PowerData.powerCommand;

    if ( *PowerData.powerCommand & PowerCmd_ForceSleep )
    {
        cmd &= (uint8_t)~( PowerCmd_ForceSleep );
        Cirque_HidPowerTransition( HID_power_state_sleep );
    }

    if ( *PowerData.powerCommand & PowerCmd_CancelForceSleep )
    {
        cmd &= (uint8_t)~( PowerCmd_CancelForceSleep );
        Cirque_HidPowerTransition( HID_power_state_on);
    }

    *PowerData.powerCommand = cmd;
}


void PowerManager_Init( uint32_t maxSuspendTimeUs, Config_PowerManagement_NonPersist_t *configNonPersist )
{
    memset( &PowerData, 0, sizeof( PowerData ) );

    PowerData.maxSuspendTime = maxSuspendTimeUs;
    PowerData.wakupTimestamp = Cirque_GetTimestampUs() + PowerData.maxSuspendTime;
    PowerData.powerCommand = &configNonPersist->powerCommand;
}

void PowerManager_Process( void )
{
    ProcessCommand();

    uint32_t previousInterruptState = Platform_DisableInterrupts();

    // Make copies of the dont * variables so that interrupt routines
    // can wake from the STOP condition and call the PowerManager APIs
    // to change them. Otherwise, we might write over them.
    bool dontSuspend_copy = PowerData.dontSuspend;
    bool dontSuspendLowPower_copy = PowerData.dontSuspendLowPower;

    // Reset defaults
    PowerData.dontSuspend = false;
    PowerData.dontSuspendLowPower = false;

    switch ( PowerData.state )
    {
        case PowerState_ToSuspend:
            if ( PowerData.forceSleepMode == ForceSleep_RecentlyCanceled )
            {
                // Just return. Give all tasks a chance run with ToIdle as the state
                PowerData.forceSleepMode = ForceSleep_Inactive;
            }
            else if ( dontSuspendLowPower_copy == false )
            {
                PowerData.state = PowerState_ToSuspendLowPower;
            }
            else if ( dontSuspend_copy == false )
            {
            	DoSuspendCPU();
            }
            break;

        case PowerState_ToSuspendLowPower:
            if ( dontSuspendLowPower_copy == false )
            {
            	if ( PowerData.forceSleepMode != ForceSleep_Active )
            	{
					PowerData.state = PowerState_ToSuspend;
				}
            	
            	DoSuspendCPU_LowPower();
            }
            else if ( dontSuspend_copy == false )
            {
            	DoSuspendCPU();
            }
            break;

        default:
            break;
    }


    // Reset defaults
    PowerData.wakupTimestamp = Cirque_GetTimestampUs() + PowerData.maxSuspendTime;

    Platform_EnableInterrupts( previousInterruptState );
}

PowerState_t PowerManager_GetState( void )
{
    return PowerData.state;
}

void PowerManager_CantSuspend( void )
{
    PowerData.dontSuspend = true;
    PowerData.dontSuspendLowPower = true;
}

void PowerManager_CantSuspendLowPower( void )
{
    PowerData.dontSuspendLowPower = true;
}

void PowerManager_SuspendUntil( uint32_t wakeupTimestamp )
{
    // Calling this function implies the calling task can't suspend with low power
    PowerData.dontSuspendLowPower = true;

    PowerManager_SuspendLowPowerUntil( wakeupTimestamp );
}

void PowerManager_SuspendLowPowerUntil( uint32_t wakeupTimestamp )
{
    int32_t timestamp = (int32_t)Cirque_GetTimestampUs();

    if ( ( (int32_t)wakeupTimestamp - timestamp ) < ( (int32_t)PowerData.wakupTimestamp - timestamp ) )
    {
        PowerData.wakupTimestamp = wakeupTimestamp;
    }
}

void PowerManager_ForceSleep( void )
{
    PowerData.forceSleepMode = ForceSleep_Active;
    PowerData.state = PowerState_ToSuspendLowPower;
}

void PowerManager_CancelForceSleep( void )
{
    PowerData.forceSleepMode = ForceSleep_RecentlyCanceled;
    PowerData.state = PowerState_ToSuspend;
}

bool PowerManager_IsForceSleep( void )
{
	return (PowerData.forceSleepMode == ForceSleep_Active) ? true : false;
}
