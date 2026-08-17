#include "LedControl_Oly.h"
#include "olympus_1p2.h"
#include "PWM.h"
#include "CRQ_DelayCallbackApi.h"
#include "CRQ_TimestampApi.h"
#include "CRQ_DelayCallbackApi.h"
#include <stddef.h>
#include "ProjectConfig.h"


#if defined(LED_COUNT_OLY_CONNECTED)

typedef struct LedDelayTransitionData_t
{
	uint8_t ledIndex;
	uint8_t startDutyCycle;
	uint8_t targetDutyCycle;
	uint32_t startTimestamp;
	uint32_t completionTimestamp;
} LedDelayTransitionData_t;

extern const LedInfo_Oly_t LedInfo_Oly[LED_COUNT_OLY_CONNECTED];
LedState_Oly_t LedStates_Oly_Pending[LED_COUNT_OLY_CONNECTED] = { 0 };
LedState_Oly_t LedStates_Oly_Current[LED_COUNT_OLY_CONNECTED] = { 0 };

LedDelayTransitionData_t LedDelayTransitions[LED_COUNT_OLY_CONNECTED];


static int16_t AffectedGpioMask = 0;
static int16_t GPIO_Out = 0;
static int16_t GPIO_OutEn = 0;
static int16_t GPIO_AltFunc = 0;

static bool ActivelyQueuing = false;

static void TimedPwm_DelayCallback(LedDelayTransitionData_t *transitionData, void *unused);

void LED_Oly_Init(void)
{
	for(int i = 0; i < LED_COUNT_OLY_CONNECTED; ++i)
	{
		uint16_t mask = 1 << LedInfo_Oly[i].gpioId;
		AffectedGpioMask |= mask;
		GPIO_OutEn |= mask;

		if(LedInfo_Oly[i].isActiveLow)
		{
			GPIO_Out |= mask;
		}/*
		else
		{
			GPIO_Out &= ~mask;
		}*/

		// When in the default off state, leave as a GPIO
		//if(LedInfo_Oly[i].isPwm)
		//{
		//	GPIO_AltFunc |= mask;
		//}
	}

	if ((AffectedGpioMask & 0x600) != 0)
	{
		_SysController.security |= A_SYS_PROT_CODE | A_SYS_SECURITY_JTAG_DIS_MASK;
	}

	LED_Oly_FlushStates();
}

void LED_Oly_SetTransition(uint8_t ledIndex, uint8_t dutyCycle, uint32_t timeUs)
{
	uint16_t mask = 1 << LedInfo_Oly[ledIndex].gpioId;

	if( (timeUs != 0) && LedInfo_Oly[ledIndex].isPwm )
	{
		// Make a recursive call that calculates time left and uses that
		// to find out what duty cycle it should be at the moment. Then it calls
		// Cirque_DelayCallback on itself to wake up in some time and update the
		// duty cycle until it is done.
		LedDelayTransitions[ledIndex].ledIndex = ledIndex;
		LedDelayTransitions[ledIndex].startDutyCycle = LedStates_Oly_Current[ledIndex].dutyCycle;
		LedDelayTransitions[ledIndex].targetDutyCycle = dutyCycle;
		LedDelayTransitions[ledIndex].startTimestamp = Cirque_GetTimestampUs();
		LedDelayTransitions[ledIndex].completionTimestamp = LedDelayTransitions[ledIndex].startTimestamp + timeUs;

		bool rc = Cirque_DelayCallback( (CRQ_DelayCallbackFunc_t)TimedPwm_DelayCallback, &LedDelayTransitions[ledIndex], NULL, 20000 );

		if(rc == true)
		{
			return;
		}
		else
		{
			// Fall through and immediately act on input parameters
		}
	}

	if( (dutyCycle == 0) != (LedInfo_Oly[ledIndex].isActiveLow == true) )
	{
		GPIO_Out &= ~mask;
	}
	else
	{
		GPIO_Out |= mask;
	}

	if(LedInfo_Oly[ledIndex].isPwm)
	{
		if((dutyCycle == 0) || (dutyCycle == UINT8_MAX))
		{
			GPIO_AltFunc &= ~mask;
		}
		else
		{
			GPIO_AltFunc |= mask;
		}
		LedStates_Oly_Pending[ledIndex].dutyCycle = dutyCycle;
	}

	if(!ActivelyQueuing)
	{
		LED_Oly_FlushStates();
	}
}

void LED_Oly_QueueStates(void)
{
	ActivelyQueuing = true;
}

void LED_Oly_FlushStates(void)
{
	for(int i = 0; i < LED_COUNT_OLY_CONNECTED; ++i)
	{
		if(LedInfo_Oly[i].isPwm)
		{
			if((GPIO_AltFunc & (1 << LedInfo_Oly[i].gpioId)) == 0)
			{
				PWM_Disable(LedInfo_Oly[i].pwmInfo);
			}
			else
			{
				if(LedStates_Oly_Current[i].dutyCycle != LedStates_Oly_Pending[i].dutyCycle)
				{
					PWM_SetPWM(LedInfo_Oly[i].pwmInfo, LedStates_Oly_Pending[i].dutyCycle);
				}
			}
			LedStates_Oly_Current[i].dutyCycle = LedStates_Oly_Pending[i].dutyCycle;
		}
	}
	_GPIO.dataOut = (_GPIO.dataOut & ~AffectedGpioMask) | GPIO_Out;
	_GPIO.alternateFunc = (_GPIO.alternateFunc & ~AffectedGpioMask) | GPIO_AltFunc;
	_GPIO.outputEn = (_GPIO.outputEn & ~AffectedGpioMask) | GPIO_OutEn;

	ActivelyQueuing = false;
}

void TimedPwm_DelayCallback(LedDelayTransitionData_t *transitionData, void *unused)
{
	uint32_t currentTime = Cirque_GetTimestampUs();
	int32_t percentProgress_Q8 = (1 << 8) -
			(
				(((int32_t)transitionData->completionTimestamp - (int32_t)currentTime) << 8)
				/
				((int32_t)transitionData->completionTimestamp - (int32_t)transitionData->startTimestamp)
			);
	int16_t newDutyCycle;

	if(percentProgress_Q8 > (1 << 8))
	{
		percentProgress_Q8 = (1 << 8);
		newDutyCycle = transitionData->targetDutyCycle;
	}
	else
	{
		int16_t dutyCycleChange = (int16_t) ((percentProgress_Q8 * ((int16_t)transitionData->targetDutyCycle - (int16_t)transitionData->startDutyCycle)) >> 8);
		newDutyCycle = (int16_t)transitionData->startDutyCycle + dutyCycleChange;
	}

	if(newDutyCycle > UINT8_MAX)
	{
		newDutyCycle = UINT8_MAX;
	}
	else if (newDutyCycle < 0)
	{
		newDutyCycle = 0;
	}


	LED_Oly_SetTransition(transitionData->ledIndex, (uint8_t)newDutyCycle, 0);


	if(percentProgress_Q8 < (1 << 8))
	{
		Cirque_DelayCallback( (CRQ_DelayCallbackFunc_t)TimedPwm_DelayCallback, transitionData, NULL, 20000 );
	}
}
#endif // defined(LED_COUNT_OLY_CONNECTED)

