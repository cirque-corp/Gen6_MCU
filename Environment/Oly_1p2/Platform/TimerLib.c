#include "TimerHw.h"
#include "olympus_1p2.h"
#include <stddef.h>
#include <string.h>
#include <esirisc/multichannel_timer.h>
#include <esirisc/interrupt.h>
#include "Isr.h"
#include "ProjectConfig.h"

// Use the following two defines to configure how many timers are available.
// The more that are made available, the more RAM is used.
#ifndef COUNT_OF_LOW_POWER_TIMERS
#define COUNT_OF_LOW_POWER_TIMERS (1)
#endif

#ifndef COUNT_OF_NON_LOW_POWER_TIMERS
#define COUNT_OF_NON_LOW_POWER_TIMERS (1)
#endif

// Only T64 can act as a low-power timer
#if COUNT_OF_LOW_POWER_TIMERS > 1
#error "Only 1 low-power timer exists in HW"
#endif

#if COUNT_OF_LOW_POWER_TIMERS == 1
#define ENABLE_T64 1
#endif

// Non low-power timers will start with Ensilica timers, then move to the remaining PWM timer
#if COUNT_OF_NON_LOW_POWER_TIMERS > 3
#error "Only 3 non-low-power timers exist in HW"
#endif

#if COUNT_OF_NON_LOW_POWER_TIMERS == 3
#define ENABLE_PWM_TIMER
#endif

#if !defined(PWM_START_STOP_DELAY)
#define PWM_START_STOP_DELAY 1
#endif

struct _TimerCtx_t {
    bool                isInitialized:1;
    bool                is_esirisc_timer:1;
    uint8_t             timer_index:6;
    TimerType_t         type;
    uint8_t				isrNumber;
    TimerIsrHandler_t   isr;
    uint32_t            period_reg_value;
};

typedef struct {
    esi_multichannel_timer_t  *hw;
    TimerCtx_t *data;
} ensilica_timer_t;

typedef struct {
	OLY_PwmTimer_t  *hw;
    TimerCtx_t *data;
} pwm_timer_t;

#define SYS_CPUCLK_VALUE (2)
#define RATIO_OF_ESI_TIMER_COUNTS_TO_100NS ((75000000u / SYS_CPUCLK_VALUE) / 100000u)

#define PWM_TIMER_NS_PER_COUNT (1000000 / 64)



static TimerCtx_t  timers[COUNT_OF_LOW_POWER_TIMERS + COUNT_OF_NON_LOW_POWER_TIMERS] = { 0 };

static ensilica_timer_t const ensilica_timer[] = {
#if COUNT_OF_NON_LOW_POWER_TIMERS >= 1
    {
        .hw = (esi_multichannel_timer_t*)&_timer0,      // Input clock is fixed to the SYS clock, but can be adjusted by divisors and prescalars
        .data = &timers[COUNT_OF_LOW_POWER_TIMERS + 0],
    },
#endif
#if COUNT_OF_NON_LOW_POWER_TIMERS >= 2
    {
        .hw = (esi_multichannel_timer_t*)&_timer1,      // Input clock is fixed to the SYS clock, but can be adjusted by divisors and prescalars
        .data = &timers[COUNT_OF_LOW_POWER_TIMERS + 1],
    },
#endif
};

static pwm_timer_t const pwm_timer[] = {
#ifdef ENABLE_T64
    {
        .hw = (OLY_PwmTimer_t*)&_PwmTimer1,    // Input clock is optional to the 64k clock, runs as long as OSC64K is running
        .data = &timers[COUNT_OF_LOW_POWER_TIMERS - 1],
    },
#endif
#ifdef ENABLE_PWM_TIMER
    {
        .hw = (OLY_PwmTimer_t*)_PwmTimer0,    // Input clock is fixed to the SYS clock
        .data = &timers[COUNT_OF_LOW_POWER_TIMERS + 2],
    },
#endif
};


void ensilica_timer__generic_isr(uint32_t index)
{
    // Clear interrupt flags
    uint32_t stat = ensilica_timer[index].hw->status;
    ensilica_timer[index].hw->status = ESI_MULTICHANNEL_TIMER_WRAP | ESI_MULTICHANNEL_TIMER_WRAP_OVERFLOW;
    if(index == 0) {
        esi_interrupt_acknowledge(VectorNumber_Vtimer0);
    } else {
        esi_interrupt_acknowledge(VectorNumber_Vtimer1);
    }

    if (ensilica_timer[index].data->isInitialized &&
        (ensilica_timer[index].data->isr != NULL))
    {
        ensilica_timer[index].data->isr();
        if((stat & ESI_MULTICHANNEL_TIMER_WRAP_OVERFLOW) != 0)
        {
            // If overflow occurred, run ISR a second time. This is not guaranteed
            // to correct things since we don't know how many times it overflowed.
            ensilica_timer[index].data->isr();
        }
    }
    
    if (ensilica_timer[index].data->type == TimerType_Oneshot)
        ensilica_timer[index].hw->control = 0;
}

#if (SECURE_BL_MODE == 1)
void __attribute__((interrupt)) __timer0_interrupt(void)
#else
void __attribute__((interrupt)) TimerIsr0(void)
#endif
{
#if COUNT_OF_NON_LOW_POWER_TIMERS >= 1
    ensilica_timer__generic_isr(0);
#endif
}

#if (SECURE_BL_MODE == 1)
void __attribute__((interrupt)) __timer1_interrupt(void)
#else
void __attribute__((interrupt)) TimerIsr1(void)
#endif
{
#if COUNT_OF_NON_LOW_POWER_TIMERS >= 2
    ensilica_timer__generic_isr(1);
#endif
}

void pwm_timer__generic_isr(uint32_t index)
{
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
    volatile uint8_t reg; // Used to clear volatile read register
#pragma GCC diagnostic pop
    
    if (pwm_timer[index].data->isInitialized &&
        (pwm_timer[index].data->isr != NULL))
    {
        pwm_timer[index].data->isr();
    }
    
    if (pwm_timer[index].data->type == TimerType_Oneshot)
        pwm_timer[index].hw->CTL = 0;
    
    // Read EOI register to clear interrupt.
    reg = pwm_timer[index].hw->EOI;
}

#if (PWM_HW == 0) // If PWM is enabled, the interrupt will be defined elsewhere.
#if (SECURE_BL_MODE == 1)
void __attribute__((interrupt)) __pwm_timer0_interrupt(void)
#else
void __attribute__((interrupt)) PwmTimerIsr0(void)
#endif
{
#ifdef ENABLE_PWM_TIMER
    pwm_timer__generic_isr(COUNT_OF_LOW_POWER_TIMERS);
#endif
    esi_interrupt_acknowledge(VectorNumber_Vpwm0);
}
#endif // !(PWM_HW)
#if (SECURE_BL_MODE == 1)
void __attribute__((interrupt)) __pwm_timer1234_interrupt(void)
#else
void __attribute__((interrupt)) PwmTimerIsr1(void)
#endif
{
#ifdef ENABLE_T64
    pwm_timer__generic_isr(0);
#endif
    esi_interrupt_acknowledge(VectorNumber_Vpwm1234);
}

static void SetPwmTimerRegValue(TimerCtx_t * timer, uint32_t periodInUs)
{
	uint32_t remainder;
	
	timer->period_reg_value = periodInUs / PWM_TIMER_NS_PER_COUNT;
	remainder = periodInUs - ( timer->period_reg_value * PWM_TIMER_NS_PER_COUNT );
	
	timer->period_reg_value *= 1000;
	
	if(remainder != 0)
	{
		timer->period_reg_value += (remainder * 1000 / PWM_TIMER_NS_PER_COUNT) + 1;
	}
}

TimerCtx_t * Timer_Init(
    TimerType_t         timerType,
    TimerIsrHandler_t   timerIsrHandler,
    uint32_t            periodInUs,
    bool                mustBeActiveInLowPower
    )
{
    TimerCtx_t *timer = NULL;
    uint32_t            i;

    if (periodInUs == 0) return NULL;

    if (periodInUs == TIMER_MAX_PERIOD_IN_US)
    {
        periodInUs = 0xFFFFFFFF;
    }

    // Find next uninitialized timer structure
    // Only the PWM 64k timer is active in low power, so we need to reserve that.
    // Otherwise, lets prefer to use the DMA timers over the normal PWM timer.
    if (mustBeActiveInLowPower)
    {
        if (!(COUNT_OF_LOW_POWER_TIMERS) || pwm_timer[0].data->isInitialized)
        {
            return NULL;    // low-power capable timers are either non-existent or in use already.
        }
        else
        {
            timer = pwm_timer[0].data;
            timer->is_esirisc_timer = false;
            timer->timer_index = 0;
            timer->isrNumber = VectorNumber_Vpwm1234;
        }
    }
    else
    {
        for (i = 0; i < COUNT_OF_NON_LOW_POWER_TIMERS; ++i)
        {
#ifdef ENABLE_PWM_TIMER
            if (i == COUNT_OF_NON_LOW_POWER_TIMERS - 1)
            {
                if (pwm_timer[COUNT_OF_LOW_POWER_TIMERS].data->isInitialized == false)
                {
                    timer = pwm_timer[COUNT_OF_LOW_POWER_TIMERS].data;
                    timer->is_esirisc_timer = false;
                    timer->timer_index = COUNT_OF_LOW_POWER_TIMERS;
                    timer->isrNumber = VectorNumber_Vpwm0;
                    break;
                }
            }
            else
#endif
            {
                if (ensilica_timer[i].data->isInitialized == false)
                {
                    timer = ensilica_timer[i].data;
                    timer->is_esirisc_timer = true;
                    timer->timer_index = (uint8_t)i;
                    timer->isrNumber = VectorNumber_Vtimer0 + i;
                    break;
                }
                
            }
        }
    }
    if (timer == NULL) return NULL;
    i = timer->timer_index;
    
    timer->isr = timerIsrHandler;
    
    
    if (timer->is_esirisc_timer)
    {
        // Ensilica timer
        
        // Set target value and handle prescalar
        switch (timerType)
        {
        case TimerType_Periodic:
        case TimerType_Oneshot:
            timer->period_reg_value = periodInUs * RATIO_OF_ESI_TIMER_COUNTS_TO_100NS / 10;
            break;

        case TimerType_FreeRun:
            timer->period_reg_value = 0xFFFFFFFF;
            break;

        default:
            return NULL;
        }
    }
    else
    {
        // PWM timer
        
        // Set target value
        switch (timerType)
        {
        case TimerType_Periodic:
        case TimerType_Oneshot:
        	SetPwmTimerRegValue(timer, periodInUs);
            break;

        case TimerType_FreeRun:
            timer->period_reg_value = 0x00FFFFFF;
            break;

        default:
            return NULL;
        }
    }
    
    timer->isInitialized = true;
    timer->type = timerType;

    Timer_Start(timer);

    

    return timer;
}

void Timer_Deinit(
    TimerCtx_t  *timer
    )
{
    if ((timer == NULL))
    {
        return;
    }

    Timer_Stop(timer);
    memset(timer, 0, sizeof(*timer));

    return;
}

void Timer_SetPeriod(
    TimerCtx_t  *timer,
    uint32_t    periodInUs
    )
{
#if !(EXCLUDE_PARAMETER_CHECKING == 1)
    if ((timer == NULL) ||
        (periodInUs == 0) ||
        (!timer->isInitialized))
        return;
#endif
    
    if (timer->is_esirisc_timer)
    {
        if (periodInUs == TIMER_MAX_PERIOD_IN_US)
        {
            timer->period_reg_value = 0xFFFFFFFF;
        }
        else
        {
            timer->period_reg_value = periodInUs * RATIO_OF_ESI_TIMER_COUNTS_TO_100NS / 10;
        }
    }
    else
    {
        // PWM timer
        if (periodInUs == TIMER_MAX_PERIOD_IN_US)
        {
            timer->period_reg_value = 0x00FFFFFF;
        }
        else
        {
        	SetPwmTimerRegValue(timer, periodInUs);
        }
    }
    
    Timer_Start(timer);
}

void Timer_Start(
    TimerCtx_t  *timer
    )
{
    uint32_t    index;

#if !(EXCLUDE_PARAMETER_CHECKING == 1)
    if (timer == NULL) return;
    if (!timer->isInitialized) return;
#endif
    
    Timer_Stop(timer);
    
    index = timer->timer_index;
    
    if (timer->is_esirisc_timer)
    {
        ensilica_timer[index].hw->wrap_comparator = timer->period_reg_value;
        ensilica_timer[index].hw->control = ((timer->type == TimerType_Oneshot) ? ESI_MULTICHANNEL_TIMER_SINGLE_SHOT : ESI_MULTICHANNEL_TIMER_CONTINUOUS)
        		| ESI_MULTICHANNEL_TIMER_ENABLE | ESI_MULTICHANNEL_TIMER_WRAP_INT_ENABLE;
    }
    else
    {
        // PWM timer
        pwm_timer[index].hw->VAL0 = timer->period_reg_value;
        pwm_timer[index].hw->VAL1 = 0x00FFFFFF;
        pwm_timer[index].hw->CTL = A_PWM_TMR_CTL__ENABLE | A_PWM_TMR_CTL__PWM_EN;
    }
}

void Timer_Stop(
    TimerCtx_t  *timer
    )
{
#if !(EXCLUDE_PARAMETER_CHECKING == 1)
    if (timer == NULL) return;
    if (!timer->isInitialized) return;
#endif

    if (timer->is_esirisc_timer)
    {
        ensilica_timer[timer->timer_index].hw->control = 0;
    }
    else
    {
        // PWM timer
        pwm_timer[timer->timer_index].hw->CTL = 0;
#if (PWM_START_STOP_DELAY == 1)
        // Wait 50us (The Flare Spec states that the timer may not start for 3 periods after setting
        // the _EN bit. Apparently something similar must be going on when the timer is stopped
        // because if I try to stop a timer, change the VAL0 count, then re-enable it, the old
        // countdown value remains.)
        // This for loop assumes the CPU is running on the 75MHz clock divided by SYS_CPUCLK
        // and that a single cycle of the for loop takes 6 clock cycles (2 cycles per each of
        // the 3 assembly instructions it is composed of)
        for(volatile uint32_t i = ((50U * 75000000U / 1000000U / 6U) / (_SysController.CPUCLK & A_SYS_CPUCLK__CPUCLK_CFG_MASK)); i != 0 ; --i);
#endif //PWM_START_STOP_DELAY
    }
}

uint32_t Timer_GetValue(
    TimerCtx_t  *timer
    )
{
    uint8_t index;

#if !(EXCLUDE_PARAMETER_CHECKING == 1)
    if ((timer == NULL) ||
        (!timer->isInitialized))
    {
        return 0;
    }
#endif

    index = timer->timer_index;
    
    if (timer->is_esirisc_timer)
    {
        return ensilica_timer[index].hw->counter * 10 / RATIO_OF_ESI_TIMER_COUNTS_TO_100NS;
    }
    else
    {
    	uint32_t timeUs;
    	uint32_t hwCount = pwm_timer[index].hw->COUNT;
    	
    	// PWM timer
    	if( timer->type == TimerType_Oneshot )
    	{
    		// To tell whether or not the timer has restarted, we use the PWM
    		// mode to load the max count number into the COUNT register (0x00FFFFFF)
    		// after the first time value has reached 0.
    		// If this function is called reasonably soon after the interrupt, we'll
    		// be able to give a more definitive answer as to the amount of time
    		// that has passed.
    		
    		if(hwCount > timer->period_reg_value)
    		{
    			hwCount = timer->period_reg_value + (0x00FFFFFF - hwCount);
    		}
    		else
    		{
        		hwCount = (timer->period_reg_value - hwCount);
    		}
    	}
    	else
    	{
    		hwCount = (timer->period_reg_value - hwCount);
    	}
    	
    	timeUs = (hwCount * (PWM_TIMER_NS_PER_COUNT / 1000)) + ((hwCount * (PWM_TIMER_NS_PER_COUNT % 1000)) / 1000);
        return timeUs;
    }

    return 0;
}

bool Timer_IsInterruptActive(
    TimerCtx_t  *timer
    )
{
	return (esi_interrupt_get_pending() & (1 << timer->isrNumber)) ? true : false;
}

void Timer_MaskInterrupt(
    TimerCtx_t  *timer
    )
{
    uint32_t    index = timer->timer_index;

    if (timer->is_esirisc_timer)
    {
        ensilica_timer[index].hw->control &= ~(ESI_MULTICHANNEL_TIMER_WRAP_INT_ENABLE);
    }
    else
    {
        pwm_timer[index].hw->CTL |= A_PWM_TMR_CTL__ITR_MASK;
    }
}

void Timer_UnMaskInterrupt(
    TimerCtx_t  *timer
    )
{
    uint32_t    index = timer->timer_index;

    if (timer->is_esirisc_timer)
    {
        ensilica_timer[index].hw->control |= ESI_MULTICHANNEL_TIMER_WRAP_INT_ENABLE;
    }
    else
    {
        pwm_timer[index].hw->CTL &= ~(A_PWM_TMR_CTL__ITR_MASK);
    }
}
