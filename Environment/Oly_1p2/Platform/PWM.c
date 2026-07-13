#include "PWM.h"
#include "PwmGpio.h"
#include "olympus_1p2.h"
#include "Isr.h"
#include <esirisc/interrupt.h>
#include "ProjectConfig.h"

#if (PWM_HW == 1)

static const PWM_Sequence_t *ActiveSequence;
static size_t IterationCycle; // Tracks how many PWM low-high cycles have occurred with the same settings.
static bool RunInReverse;
static bool LastIteration;
static bool SequenceComplete = true;
static bool PwmIsActive = false;

#if (SECURE_BL_MODE == 1)
void __attribute__((interrupt)) __pwm_timer0_interrupt(void)
#else
void __attribute__((interrupt)) PwmTimerIsr0(void)
#endif
{
	++IterationCycle;
	if(IterationCycle >= (ActiveSequence->cyclesPerIteration * 2))
	{
		if(LastIteration)
		{
			// Keep PWM at this level, but we don't need interrupts anymore
			_PwmTimer0.CTL |= A_PWM_TMR_CTL__ITR_MASK;
			SequenceComplete = true;

			if ( _PwmTimer0.VAL1 == 0 )
			{
				PwmIsActive = false;
				_PwmTimer0.CTL &= ~(A_PWM_TMR_CTL__PWM_EN | A_PWM_TMR_CTL__ENABLE);
			}
		}
		else
		{
			int32_t val;
			int32_t delta;
			uint32_t stopValue;

			// Adjust for reverse order
			if(RunInReverse)
			{
				delta = -((int32_t)ActiveSequence->iterationDelta);
				stopValue = ActiveSequence->startHighCycleCount;
			}
			else
			{
				delta = (int32_t)ActiveSequence->iterationDelta;
				stopValue = ActiveSequence->stopHighCycleCount;
			}


			// Advance counters
			val = (int32_t)(_PwmTimer0.VAL1) + delta;

			if( ( ( val <= stopValue ) && ( _PwmTimer0.VAL1 >= stopValue ) ) ||
				( ( val >= stopValue ) && ( _PwmTimer0.VAL1 <= stopValue ) )	)
			{
				val = stopValue;
				LastIteration = true;
			}

			_PwmTimer0.VAL0 = ActiveSequence->fullCycleCount - val;
			_PwmTimer0.VAL1 = val;

			IterationCycle = 0;
		}
	}

	(void)_PwmTimer0.EOI; // Volatile read of EOI register
    esi_interrupt_acknowledge(VectorNumber_Vpwm0);
}

void PWM_StartSequence(const PWM_Sequence_t *sequence, uint8_t pwmGpio, bool runInReverse)
{
	uint32_t sysGpioMuxSelect;
	uint32_t GpioMask = 1;
	uint32_t GpioNumber;

	// Prepare GPIO
	// Determine GPIO for PWM0 based on mux selection
	if( (pwmGpio & PwmNumMask ) != ( 0 << PwmNumShift ) ) return;
	GpioNumber = ( pwmGpio & PwmGpioMask ) >> PwmGpioShift;

	GpioMask <<= GpioNumber;

	sysGpioMuxSelect = GpioNumber;

	if(runInReverse)
	{
		_GPIO.DATA_OUT |= GpioMask;
	}
	else
	{
		_GPIO.DATA_OUT &= ~GpioMask;
	}
	_GPIO.OE |= GpioMask;
	_GPIO.ALT_FUNCT |= GpioMask;
	_SysController.GPIO_MUX0 = (_SysController.GPIO_MUX0 & ~(0xf << A_SYS_GPIO_MUX0__PWM0_SEL_SHIFT))
			| (sysGpioMuxSelect << A_SYS_GPIO_MUX0__PWM0_SEL_SHIFT);

	ActiveSequence = sequence;
	IterationCycle = 1;
	RunInReverse = runInReverse;
	LastIteration = false;
	SequenceComplete = false;

	if(runInReverse)
	{
		_PwmTimer0.VAL0 = sequence->fullCycleCount - sequence->stopHighCycleCount;
		_PwmTimer0.VAL1 = sequence->stopHighCycleCount;
	}
	else
	{
		_PwmTimer0.VAL0 = sequence->fullCycleCount - sequence->startHighCycleCount;
		_PwmTimer0.VAL1 = sequence->startHighCycleCount;
	}

	PwmIsActive = true;

	_PwmTimer0.CTL = A_PWM_TMR_CTL__PWM_EN | A_PWM_TMR_CTL__ENABLE;
}

bool PWM_IsSequenceDone(void)
{
	return SequenceComplete;
}

bool PWM_IsPwmActive( void )
{
	return PwmIsActive;
}

#endif // PWM_HW
