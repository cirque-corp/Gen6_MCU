#include <stdint.h>

#include "olympus_1p2.h"
#include "CRQ_HostDataReadyApi_Gpio.h"
#include "ProjectConfig.h"
#if (HOST_DR_USE_DELAY == 1)
#include "PlatformFunctions.h"
#endif
#if (HOST_PROFILER == 1)
#include "HostProfiler.h"
#endif

// HOST_DR_xxx defines in ProjectConfig.h

#if (HOST_DR_DYNAMIC == 1)
uint32_t HOST_DR_GPIO_MASK = (1 << HOST_DR_ICIO_NUM);
#else
#define HOST_DR_GPIO_MASK (1 << HOST_DR_ICIO_NUM)
#endif

#if (HOST_DR_USE_DELAY == 1)
static bool IsDelayValueValid;
static bool DelayValue;
#endif

static void HostDr_Clear ( void )
{
#if (HOST_DR_ACTIVE_HIGH == 1)
	_GPIO.DATA_OUT &= ~(HOST_DR_GPIO_MASK);
#else
    _GPIO.DATA_OUT |= HOST_DR_GPIO_MASK;
#endif
#if (HOST_PROFILER == 1)
    HostProfiler_LogEvent(host_profiler_dr_deassert_event_id);
#endif
}

static void HostDr_Init ( void )
{
    HostDr_Clear();
#ifdef HOST_DR_OPEN_DRAIN
    _GPIO.OD |= HOST_DR_GPIO_MASK;
    _GPIO.PULL_POL &= ~(HOST_DR_GPIO_MASK);
    _GPIO.PULL_EN |= HOST_DR_GPIO_MASK;
#else
    _GPIO.OE |= HOST_DR_GPIO_MASK;
#endif

    // Set drive strength to lowest option.
    // This helps avoid disturbing the incoming
    // I2C SCL signal when both are rising and
    // having mistaken extra clock pulses.
    _GPIO.DIO_DS0 &= ~HOST_DR_GPIO_MASK;
    _GPIO.DIO_DS1 &= ~HOST_DR_GPIO_MASK;

#if (HOST_DR_USE_DELAY == 1)
	IsDelayValueValid = false;
	DelayValue = false;
#endif
}

#if (HOST_DR_DYNAMIC == 1)
static void HostDr_SetMask( uint32_t mask )
{
	HOST_DR_GPIO_MASK = mask;
	HostDr_Clear();

#ifdef HOST_DR_OPEN_DRAIN
    _GPIO.OD |= HOST_DR_GPIO_MASK;
    _GPIO.PULL_POL &= ~(HOST_DR_GPIO_MASK);
    _GPIO.PULL_EN |= HOST_DR_GPIO_MASK;
#else
	_GPIO.OE |= HOST_DR_GPIO_MASK;
#endif
}
#endif // HOST_DR_DYNAMIC

static void HostDr_Set ( void )
{
#if (HOST_DR_ACTIVE_HIGH == 1)
    _GPIO.DATA_OUT |= HOST_DR_GPIO_MASK;
#else
	_GPIO.DATA_OUT &= ~(HOST_DR_GPIO_MASK);
#endif
#if (HOST_PROFILER == 1)
    HostProfiler_LogEvent(host_profiler_dr_assert_event_id);
#endif
}

static bool HostDr_IsSet ( void )
{
#if (HOST_DR_ACTIVE_HIGH == 1)
    return (_GPIO.DATA_OUT & HOST_DR_GPIO_MASK) == 0 ? false : true;
#else
    return (_GPIO.DATA_OUT & HOST_DR_GPIO_MASK) == 0 ? true : false;
#endif
}

#if (HOST_DR_USE_DELAY == 1)
static void HostDr_DelaySetClear ( bool setSignal )
{
	uint32_t interruptState = Platform_DisableInterrupts();

	DelayValue = setSignal;
	IsDelayValueValid = true;

	Platform_EnableInterrupts(interruptState);
}

void HostDataReady_ProcessDelay(void)
{
	if(IsDelayValueValid)
	{
		uint32_t interruptState = Platform_DisableInterrupts();

		if(DelayValue)
		{
			HostDr_Set();
		}
		else
		{
			HostDr_Clear();
		}

		IsDelayValueValid = false;

		Platform_EnableInterrupts(interruptState);
	}
}
#endif // HOST_DR_USE_DELAY

static const CRQ_HostDataReadyApi_t HostDataReadyApi = {
    .Init = HostDr_Init,
    .Set = HostDr_Set,
    .Clear = HostDr_Clear,
    .IsSet = HostDr_IsSet,
#if (HOST_DR_DYNAMIC == 1)
	.SetMask = HostDr_SetMask,
#endif // HOST_DR_DYNAMIC

#if (HOST_DR_USE_DELAY == 1)
	.DelaySetClear = HostDr_DelaySetClear,
#endif
};

const CRQ_HostDataReadyApi_t *Cirque_HostDataReadyApi = &HostDataReadyApi;
