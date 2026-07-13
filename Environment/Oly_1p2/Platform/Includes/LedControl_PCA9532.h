#ifndef __LED_CONTROL_PCA9532_H__
#define __LED_CONTROL_PCA9532_H__

#include <stdbool.h>
#include <stdint.h>

typedef struct LedInfo_PCA9532_t
{
	uint16_t PWMBitmask; /**< 1 bit for each LED indicating which PWM to use */
} LedInfo_PCA9532_t;

extern const LedInfo_PCA9532_t LedInfo_PCA9532;

void LED_PCA9532_Init(void);
void LED_PCA9532_SetTransition(uint8_t ledIndex, uint8_t dutyCycle, uint32_t timeUs);
void LED_PCA9532_SetTransitionWithMask(uint16_t mask, uint8_t dutyCycle, uint32_t timeUs);
void LED_PCA9532_QueueStates(void);
void LED_PCA9532_FlushStates(void);

#endif // __LED_CONTROL_PCA9532_H__
