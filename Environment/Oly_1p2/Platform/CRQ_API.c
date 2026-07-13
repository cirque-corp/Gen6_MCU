
#include "PlatformFunctions.h"
#include "CRQ_DebugOutApi_UART.h"
#include "CRQ_DebugOutApi_HIDSerial.h"
#include "TimerHw.h"
#include "CRQ_ButtonApi_OlympusGpio.h"
#include "CRQ_HostDataReadyApi_Gpio.h"
#include "CRQ_TimestampApi.h"
#include "PowerLib.h"
#include "GpioIsrManager.h"

#include "olympus_1p2.h"

#include "CRQ_API.h"

#if (CONTACT_MULTIPLIER == 1)
#include "Task_Olympus_MeasToContact.h"
extern TaskOlympusMeasToContactInfo_t	MeasToContactTaskInfo;
#endif

#if (DELAY_CALLBACK == 1)
#include "CRQ_DelayCallback_Olympus.h"
#endif


#if ((HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == 3))
#include "Lenovo_3HBDynamicPalm.h"
#endif

#if (HOST_PROFILER == 1)
    #include "HostProfiler.h"
#endif

#if (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)
void I2c_CheckTxTimer(uint32_t timestampUs);
#endif

static TimerCtx_t *TimestampTimer = NULL;
static uint32_t TimestampTickUs = 0;
static void Timestamp_IsrHandler(void)
{
	TimestampTickUs += TIMESTAMP_TICK_INTERVAL_US;
	
#if (DELAY_CALLBACK == 1)
	DelayCallback_Timer_Process(TimestampTickUs);
#endif

#if (CONTACT_MULTIPLIER == 1)
	Task_Olympus_MeasToContact_KickOffTimedMeasurement(&MeasToContactTaskInfo, TimestampTickUs);
	Task_Olympus_MeasToContact_ProcessQueuedContacts(&MeasToContactTaskInfo, TimestampTickUs);

#if (HOST_DR_USE_DELAY == 1)
	// Process delayed Host DR actions when I2C is not busy.
	if((_I2cSlave.CTL & A_I2C_CTL__BUSY) == 0)
	{
		HostDataReady_ProcessDelay();
	}
#endif //HOST_DR_USE_DELAY
#endif //CONTACT_MULTIPLIER

#if (CLICKPAD_BUTTON_DEBOUNCE_FILTER == 1)
	Olympus_Buttons_TimerCallback();
#endif // CLICKPAD_BUTTON_DEBOUNCE_FILTER

#if (I2C_HW_BUG_FIXED__ACK_FALSE_POSITIVE == 0)
	I2c_CheckTxTimer(TimestampTickUs);
#endif

#if ((HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == 3))
    if( (_GPIO.DATA_IN & (1 << TRACK_POINT_4_ACTIVITY_PIN_ICIO)) == 0 )
    {
        Lenovo_3HBDynamicPalm_ReportTrackPointActivity(TimestampTickUs);
    }
#endif
}
static uint32_t GetTimestampUs(void)
{
    if (TimestampTimer != NULL)
    {
    	// We need to be careful here since we are producing a timestamp
    	// from two, non-atomic pieces. In order to tell if a timer
    	// interrupt comes in during a call to this, we pull the
    	// timestamp twice. If they are ever different, we just use
    	// the second value and discard the value from Timer_GetValue().
    	// If they are the same, then we add the firstTimestamp to
    	// the remainder value from Timer_GetValue() to get a fairly
    	// accurate timestamp.
    	// If this function is called from another ISR, or while interrupts
    	// are disabled, it can block the timestamp ISR from running. We need
    	// to check if the timer interrupt is active and produce a close
    	// timestamp value to the actual one.
    	volatile uint32_t firstTimestamp = TimestampTickUs;
    	uint32_t subTickCount = Timer_GetValue(TimestampTimer);
    	bool isTickInterruptActive = Timer_IsInterruptActive(TimestampTimer);
    	
    	if(firstTimestamp != TimestampTickUs)
    	{
    		return TimestampTickUs;
    	}
    	else if(isTickInterruptActive)
    	{
    		return firstTimestamp + TIMESTAMP_TICK_INTERVAL_US;
    	}
    	else
    	{
    		return firstTimestamp + subTickCount;
    	}
    }
    else
    {
        return 0;
    }
}
static uint32_t GetLowResTimestampUs(void)
{
    if (TimestampTimer != NULL)
    {
        // Some applications don't need a granular timestamp value.
        // For those, we can quickly return whatever the current
        // timestamp tick value is set to.
        return TimestampTickUs;
    }
    else
    {
        return 0;
    }
}
void AddTimeToTimestamp(uint32_t timeUs)
{
	TimestampTickUs += timeUs;
}
void StopTimestamp(void)
{
	Timer_Stop(TimestampTimer);
}
void StartTimestamp(void)
{
	Timer_Start(TimestampTimer);
}
void Timestamp_Init(void)
{
	TimestampTimer = Timer_Init(TimerType_Periodic, Timestamp_IsrHandler, TIMESTAMP_TICK_INTERVAL_US, false);
	if (TimestampTimer == NULL){ while (1); }
}


CRQ_GetTimestampUs_t Cirque_GetTimestampUs = GetTimestampUs;
CRQ_GetTimestampUs_t Cirque_GetLowResTimestampUs = GetLowResTimestampUs;

#if (TYPE_GUARD_FEATURE == 1)
void TypeGuardPin_Init(void)
{
    _GPIO.IE |= (1 << TYPE_GUARD_ICIO);
}

bool TypeGuard_IsKeyboardActive(void)
{
    // Active Low
    if((_GPIO.DATA_IN & (1 << TYPE_GUARD_ICIO)) == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}
#endif


void CirqueApiInit(void)
{
	// GPIO-related API functions
    GpioIsrManager_Init();
    
    // Timestamp
    Timestamp_Init();

#if (DELAY_CALLBACK == 1)
    DelayCallback_Init();
#endif
	
	// Power sub-system
	Power_Init();

#if (HOST_PROFILER == 1)
	// Must be before HostDataReady is initialized
    HostProfiler_Init(&GlobalConfig_RO.hostProfiler);
#endif
	
	// Host Data Ready
	Cirque_HostDataReadyApi->Init();


#if ((HAPTIC_FEATURE == 1) && (HAPTIC_VENDOR_ID == 3))
    #if (TRACK_POINT_4_ACTIVITY_PIN_ICIO == 10) || ((TRACK_POINT_4_ACTIVITY_PIN_ICIO >= 12) && (TRACK_POINT_4_ACTIVITY_PIN_ICIO <= 14))
        _SysController.SECURITY |= A_SYS_PROT_CODE | A_SYS_SECURITY_JTAG_DIS_MASK;
    #endif
    _GPIO.IE |= (1 << TRACK_POINT_4_ACTIVITY_PIN_ICIO);
#endif

#if (TYPE_GUARD_FEATURE == 1)
    TypeGuardPin_Init();
#endif
}
