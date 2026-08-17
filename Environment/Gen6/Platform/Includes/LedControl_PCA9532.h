#ifndef __LED_CONTROL_PCA9532_H__
#define __LED_CONTROL_PCA9532_H__

#include <stdbool.h>
#include <stdint.h>

typedef struct LedControl_PCA9532_Handle_t LedControl_PCA9532_Handle_t;

typedef struct LedControl_PCA9532_Config_t
{
	uint8_t i2cAddress;
	uint8_t ledCount;
	uint16_t pwmBitmask;
	bool hasResetPin;
	uint8_t resetIcio;
	bool pulseResetOnInit;
} LedControl_PCA9532_Config_t;

LedControl_PCA9532_Handle_t * LED_PCA9532_InitHandle(const LedControl_PCA9532_Config_t *config);
void LED_PCA9532_SetTransitionHandle(LedControl_PCA9532_Handle_t *handle, uint8_t ledIndex, uint8_t dutyCycle, uint32_t timeUs);
void LED_PCA9532_SetTransitionWithMaskHandle(LedControl_PCA9532_Handle_t *handle, uint16_t mask, uint8_t dutyCycle, uint32_t timeUs);
void LED_PCA9532_QueueStatesHandle(LedControl_PCA9532_Handle_t *handle);
void LED_PCA9532_FlushStatesHandle(LedControl_PCA9532_Handle_t *handle);
void LED_PCA9532_SetDefaultHandle(LedControl_PCA9532_Handle_t *handle);
LedControl_PCA9532_Handle_t * LED_PCA9532_GetDefaultHandle(void);

typedef struct LedInfo_PCA9532_t
{
	uint16_t PWMBitmask; /**< 1 bit for each LED indicating which PWM to use */
} LedInfo_PCA9532_t;

extern const LedInfo_PCA9532_t LedInfo_PCA9532;

// Legacy compatibility wrappers that operate on the default handle.
void LED_PCA9532_Init(void);
void LED_PCA9532_SetTransition(uint8_t ledIndex, uint8_t dutyCycle, uint32_t timeUs);
void LED_PCA9532_SetTransitionWithMask(uint16_t mask, uint8_t dutyCycle, uint32_t timeUs);
void LED_PCA9532_QueueStates(void);
void LED_PCA9532_FlushStates(void);

#endif // __LED_CONTROL_PCA9532_H__
