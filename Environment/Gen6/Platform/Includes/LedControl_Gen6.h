#ifndef __LED_CONTROL_H__
#define __LED_CONTROL_H__

#include <stdbool.h>
#include <stdint.h>
#include "PwmGpio.h"

typedef struct LedInfo_Gen6_t
{
	bool isPwm;
	bool isActiveLow;
	uint8_t gpioId;
	PWMGpio_t pwmInfo;
} LedInfo_Gen6_t;

typedef struct LedState_Gen6_t
{
	uint8_t dutyCycle;
} LedState_Gen6_t;

void LED_Gen6_Init(void);
void LED_Gen6_SetTransition(uint8_t ledIndex, uint8_t dutyCycle, uint32_t timeUs);
void LED_Gen6_QueueStates(void);
void LED_Gen6_FlushStates(void);

#endif // __LED_CONTROL_H__
