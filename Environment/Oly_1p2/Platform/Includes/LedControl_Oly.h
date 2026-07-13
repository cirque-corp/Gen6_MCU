#ifndef __LED_CONTROL_H__
#define __LED_CONTROL_H__

#include <stdbool.h>
#include <stdint.h>
#include "CRQ_LedApi.h"
#include "PwmGpio.h"

typedef struct LedInfo_Oly_t
{
	bool isPwm;
	bool isActiveLow;
	uint8_t gpioId;
	PWMGpio_t pwmInfo;
} LedInfo_Oly_t;

typedef struct LedState_Oly_t
{
	uint8_t dutyCycle;
} LedState_Oly_t;

void LED_Oly_Init(void);
void LED_Oly_SetTransition(uint8_t ledIndex, uint8_t dutyCycle, uint32_t timeUs);
void LED_Oly_QueueStates(void);
void LED_Oly_FlushStates(void);

#endif // __LED_CONTROL_H__
