#include "LedControl_PCA9532.h"
#include "olympus_1p2.h"
#include "CRQ_DelayCallbackApi.h"
#include "CRQ_TimestampApi.h"
#include <stddef.h>
#include <string.h>
#include "I2cMasterHw.h"
#include "PlatformFunctions.h"
#include "ProjectConfig.h"
#include "Utils.h"


#ifndef LED_PCA9532_MAX_INSTANCES
#define LED_PCA9532_MAX_INSTANCES 1
#endif

typedef struct LedDelayTransitionData_t
{
	LedControl_PCA9532_Handle_t *owner;
	uint16_t ledMask;
	uint8_t startDutyCycle;
	uint8_t targetDutyCycle;
	uint32_t startTimestamp;
	uint32_t completionTimestamp;
} LedDelayTransitionData_t;

typedef struct LedState_PCA9532_t
{
	uint8_t PSC0;	/**< PWM0 period prescalar. period = (PSC0 + 1) / 152 */
	uint8_t PWM0;	/**< PWM duty cycle percentage. If 0, LED is off, if 128, PWM is 50% */
	uint8_t PSC1;	/**< PWM1 period prescalar. period = (PSC1 + 1) / 152 */
	uint8_t PWM1;	/**< PWM duty cycle percentage. If 0, LED is off, if 128, PWM is 50% */
	uint8_t LS0;	/**< LED Selector. 2 bits per LED (00: LED off, 01: LED on, 10: PWM0 rate, 11: PWM1 rate. Bits 1:0 LED0, Bits 7:6 LED3 */
	uint8_t LS1;	/**< LED Selector. 2 bits per LED (00: LED off, 01: LED on, 10: PWM0 rate, 11: PWM1 rate. Bits 1:0 LED4, Bits 7:6 LED7 */
	uint8_t LS2;	/**< LED Selector. 2 bits per LED (00: LED off, 01: LED on, 10: PWM0 rate, 11: PWM1 rate. Bits 1:0 LED8, Bits 7:6 LED11 */
	uint8_t LS3;	/**< LED Selector. 2 bits per LED (00: LED off, 01: LED on, 10: PWM0 rate, 11: PWM1 rate. Bits 1:0 LED12, Bits 7:6 LED15 */
} LedState_PCA9532_t;

struct LedControl_PCA9532_Handle_t
{
	LedControl_PCA9532_Config_t config;
	LedState_PCA9532_t pending;
	LedState_PCA9532_t current;
	LedDelayTransitionData_t delayTransitions[2];
	bool activelyQueuing;
	uint16_t timedPwmCancelMask;
	bool inUse;
};

#define PCA9532_MAX_MESSAGE_LENGTH (sizeof(LedState_PCA9532_t)+1)

static LedControl_PCA9532_Handle_t DriverInstances[LED_PCA9532_MAX_INSTANCES];
static LedControl_PCA9532_Handle_t *DefaultHandle = NULL;
static bool I2cMasterInitialized = false;

static void TimedPwm_DelayCallback(LedDelayTransitionData_t *transitionData, void *unused);
static void LEDTransitionWithMask_SinglePWM(LedControl_PCA9532_Handle_t *handle, uint16_t mask, uint8_t dutyCycle, uint32_t timeUs, size_t pwmId);
static void LED_PCA9532_FlushStates_DelayCallback(LedControl_PCA9532_Handle_t *handle, void *unused);
static bool LED_PCA9532_Write(uint8_t address, uint8_t reg, uint8_t length, const uint8_t *data);
static bool GetFirstAndLastDiffIndexes(LedControl_PCA9532_Handle_t *handle, size_t *firstChangedIndex, size_t *lastChangedIndex);

static uint16_t LED_PCA9532_GetMaskForLedCount(uint8_t ledCount)
{
	if(ledCount >= 16u)
	{
		return UINT16_MAX;
	}

	if(ledCount == 0u)
	{
		return 0u;
	}

	return (uint16_t)((1u << ledCount) - 1u);
}

static void LED_PCA9532_ApplyResetIfRequested(const LedControl_PCA9532_Config_t *config)
{
	if((config == NULL) || !config->hasResetPin || !config->pulseResetOnInit)
	{
		return;
	}

	uint32_t intStatus = Platform_DisableInterrupts();
	*A_GPIO_ALT_FUNCT &= ~(1u << config->resetIcio);
	*A_GPIO_DATA_OUT &= ~(1u << config->resetIcio);
	*A_GPIO_OE |= (1u << config->resetIcio);
	*A_GPIO_DATA_OUT |= (1u << config->resetIcio);
	Platform_EnableInterrupts(intStatus);
}

static LedControl_PCA9532_Handle_t * LED_PCA9532_AllocateHandle(void)
{
	for(size_t i = 0; i < LED_PCA9532_MAX_INSTANCES; ++i)
	{
		if(!DriverInstances[i].inUse)
		{
			memset(&DriverInstances[i], 0, sizeof(DriverInstances[i]));
			DriverInstances[i].inUse = true;
			return &DriverInstances[i];
		}
	}

	return NULL;
}

LedControl_PCA9532_Handle_t * LED_PCA9532_InitHandle(const LedControl_PCA9532_Config_t *config)
{
	if((config == NULL) || (config->ledCount == 0u) || (config->ledCount > 16u))
	{
		return NULL;
	}

	LedControl_PCA9532_Handle_t *handle = LED_PCA9532_AllocateHandle();
	if(handle == NULL)
	{
		return NULL;
	}

	handle->config = *config;
	handle->config.pwmBitmask &= LED_PCA9532_GetMaskForLedCount(handle->config.ledCount);

	memset(&handle->pending, 0, sizeof(handle->pending));
	memset(&handle->current, 0, sizeof(handle->current));

	handle->current.PWM0 = 0x80;
	handle->current.PWM1 = 0x80;

	if(!I2cMasterInitialized)
	{
		I2cMasterHw_Init();
		I2cMasterInitialized = true;
	}

	LED_PCA9532_ApplyResetIfRequested(&handle->config);
	LED_PCA9532_FlushStatesHandle(handle);

	if(DefaultHandle == NULL)
	{
		DefaultHandle = handle;
	}

	return handle;
}

void LED_PCA9532_SetTransitionHandle(LedControl_PCA9532_Handle_t *handle, uint8_t ledIndex, uint8_t dutyCycle, uint32_t timeUs)
{
	if((handle == NULL) || (ledIndex >= handle->config.ledCount) || (ledIndex >= 16u))
	{
		return;
	}

	LED_PCA9532_SetTransitionWithMaskHandle(handle, (uint16_t)(1u << ledIndex), dutyCycle, timeUs);
}

void LED_PCA9532_SetTransitionWithMaskHandle(LedControl_PCA9532_Handle_t *handle, uint16_t mask, uint8_t dutyCycle, uint32_t timeUs)
{
	if(handle == NULL)
	{
		return;
	}

	mask &= LED_PCA9532_GetMaskForLedCount(handle->config.ledCount);

	if((~handle->config.pwmBitmask) & mask)
	{
		LEDTransitionWithMask_SinglePWM(handle, (uint16_t)((~handle->config.pwmBitmask) & mask), dutyCycle, timeUs, 0u);
	}
	if(handle->config.pwmBitmask & mask)
	{
		LEDTransitionWithMask_SinglePWM(handle, (uint16_t)(handle->config.pwmBitmask & mask), dutyCycle, timeUs, 1u);
	}
}

static void LEDTransitionWithMask_SinglePWM(LedControl_PCA9532_Handle_t *handle, uint16_t mask, uint8_t dutyCycle, uint32_t timeUs, size_t pwmId)
{
	if(handle == NULL)
	{
		return;
	}

	if(timeUs != 0u)
	{
		handle->delayTransitions[pwmId].owner = handle;
		handle->delayTransitions[pwmId].ledMask = mask;
		handle->delayTransitions[pwmId].startDutyCycle = (pwmId == 0u) ? handle->current.PWM0 : handle->current.PWM1;
		handle->delayTransitions[pwmId].targetDutyCycle = dutyCycle;
		handle->delayTransitions[pwmId].startTimestamp = Cirque_GetTimestampUs();
		handle->delayTransitions[pwmId].completionTimestamp = handle->delayTransitions[pwmId].startTimestamp + timeUs;

		uint32_t intStatus = Platform_DisableInterrupts();
		handle->timedPwmCancelMask &= (uint16_t)(~handle->delayTransitions[pwmId].ledMask);
		Platform_EnableInterrupts(intStatus);

		bool rc = Cirque_DelayCallback((CRQ_DelayCallbackFunc_t)TimedPwm_DelayCallback, &handle->delayTransitions[pwmId], NULL, 20000);
		if(rc)
		{
			return;
		}
	}

	for(size_t tempPwmId = 0; tempPwmId < 2u; ++tempPwmId)
	{
		uint16_t servicingMask = (tempPwmId == 0u)
				? (uint16_t)((~handle->config.pwmBitmask) & mask)
				: (uint16_t)(handle->config.pwmBitmask & mask);
		size_t i = 0;
		uint8_t tempLS[4] = { 0 };
		uint8_t tempLSMask[4] = { 0 };
		uint8_t commonLSSetting;

		if(servicingMask == 0u)
		{
			continue;
		}

		if(dutyCycle == 0u)
		{
			commonLSSetting = 0x0;
		}
		else if(dutyCycle == UINT8_MAX)
		{
			commonLSSetting = 0x1;
		}
		else
		{
			commonLSSetting = (uint8_t)(tempPwmId + 2u);
		}

		uint32_t intStatus = Platform_DisableInterrupts();
		handle->timedPwmCancelMask |= servicingMask;
		Platform_EnableInterrupts(intStatus);

		for(uint16_t tempMask = servicingMask; tempMask != 0u; tempMask >>= 1u, ++i)
		{
			if(tempMask & 0x1u)
			{
				size_t shift = (i % 4u) * 2u;
				size_t byteOffset = i / 4u;

				tempLS[byteOffset] |= (uint8_t)(commonLSSetting << shift);
				tempLSMask[byteOffset] |= (uint8_t)(0x3u << shift);
			}
		}

		handle->pending.LS0 = (uint8_t)(((uint8_t)(~tempLSMask[0]) & handle->pending.LS0) | tempLS[0]);
		handle->pending.LS1 = (uint8_t)(((uint8_t)(~tempLSMask[1]) & handle->pending.LS1) | tempLS[1]);
		handle->pending.LS2 = (uint8_t)(((uint8_t)(~tempLSMask[2]) & handle->pending.LS2) | tempLS[2]);
		handle->pending.LS3 = (uint8_t)(((uint8_t)(~tempLSMask[3]) & handle->pending.LS3) | tempLS[3]);

		// Only update the shared PWM register when the LED is in PWM mode; writing it for
		// hard-ON or hard-OFF would disturb other LEDs currently fading on the same channel.
		if((dutyCycle != 0u) && (dutyCycle != UINT8_MAX))
		{
			if(tempPwmId == 0u)
			{
				handle->pending.PWM0 = dutyCycle;
			}
			else
			{
				handle->pending.PWM1 = dutyCycle;
			}
		}
	}

	if(!handle->activelyQueuing)
	{
		LED_PCA9532_FlushStatesHandle(handle);
	}
}

void LED_PCA9532_QueueStatesHandle(LedControl_PCA9532_Handle_t *handle)
{
	if(handle == NULL)
	{
		return;
	}

	handle->activelyQueuing = true;
}

static bool GetFirstAndLastDiffIndexes(LedControl_PCA9532_Handle_t *handle, size_t *firstChangedIndex, size_t *lastChangedIndex)
{
	size_t first = (size_t)-1;
	size_t last = 0;
	bool areThereDifferences = false;

	if(handle == NULL)
	{
		return false;
	}

	for(size_t i = 0; i < sizeof(LedState_PCA9532_t); ++i)
	{
		if(((uint8_t*)&handle->pending)[i] != ((uint8_t*)&handle->current)[i])
		{
			areThereDifferences = true;

			if(i < first)
			{
				first = i;
			}
			if(i > last)
			{
				last = i;
			}
		}
	}

	if(areThereDifferences)
	{
		*firstChangedIndex = first;
		*lastChangedIndex = last;
	}

	return areThereDifferences;
}

static bool LED_PCA9532_Write(uint8_t address, uint8_t reg, uint8_t length, const uint8_t *data)
{
	uint8_t tx_buffer[PCA9532_MAX_MESSAGE_LENGTH];
	tx_buffer[0] = reg;
	memcpy(&tx_buffer[1], data, length);
	return (Cirque_OK == I2cMasterHw_Transact_InternalBuffer(address, tx_buffer, length + 1u, 0, 0)) ? true : false;
}

void LED_PCA9532_FlushStatesHandle(LedControl_PCA9532_Handle_t *handle)
{
	size_t firstIdx;
	size_t lastIdx;

	if(handle == NULL)
	{
		return;
	}

	if(GetFirstAndLastDiffIndexes(handle, &firstIdx, &lastIdx))
	{
		size_t length = lastIdx - firstIdx + 1u;

		bool success = LED_PCA9532_Write(
				handle->config.i2cAddress,
				(uint8_t)(0x10u | (2u + firstIdx)),
				(uint8_t)length,
				&(((uint8_t*)&handle->pending)[firstIdx]));

		if(success)
		{
			memcpy(&handle->current, &handle->pending, sizeof(handle->pending));
		}
		else
		{
			Cirque_DelayCallback((CRQ_DelayCallbackFunc_t)LED_PCA9532_FlushStates_DelayCallback, handle, NULL, 40000);
		}
	}

	handle->activelyQueuing = false;
}

static void LED_PCA9532_FlushStates_DelayCallback(LedControl_PCA9532_Handle_t *handle, void *unused)
{
	(void)unused;
	LED_PCA9532_FlushStatesHandle(handle);
}

static void TimedPwm_DelayCallback(LedDelayTransitionData_t *transitionData, void *unused)
{
	(void)unused;
	if((transitionData == NULL) || (transitionData->owner == NULL))
	{
		return;
	}

	LedControl_PCA9532_Handle_t *handle = transitionData->owner;
	uint32_t currentTime = Cirque_GetTimestampUs();
	int32_t percentProgress_Q8 = (1 << 8) -
			(
				(((int32_t)transitionData->completionTimestamp - (int32_t)currentTime) << 8)
				/
				((int32_t)transitionData->completionTimestamp - (int32_t)transitionData->startTimestamp)
			);
	int16_t newDutyCycle;

	if(handle->timedPwmCancelMask & transitionData->ledMask)
	{
		return;
	}

	if(percentProgress_Q8 > (1 << 8))
	{
		percentProgress_Q8 = (1 << 8);
		newDutyCycle = transitionData->targetDutyCycle;
	}
	else
	{
		int16_t dutyCycleChange = (int16_t)((percentProgress_Q8 * ((int16_t)transitionData->targetDutyCycle - (int16_t)transitionData->startDutyCycle)) >> 8);
		newDutyCycle = (int16_t)transitionData->startDutyCycle + dutyCycleChange;
	}

	if(newDutyCycle > UINT8_MAX)
	{
		newDutyCycle = UINT8_MAX;
	}
	else if(newDutyCycle < 0)
	{
		newDutyCycle = 0;
	}

	LED_PCA9532_SetTransitionWithMaskHandle(handle, transitionData->ledMask, (uint8_t)newDutyCycle, 0);
	handle->timedPwmCancelMask &= (uint16_t)(~transitionData->ledMask);

	if(percentProgress_Q8 < (1 << 8))
	{
		Cirque_DelayCallback((CRQ_DelayCallbackFunc_t)TimedPwm_DelayCallback, transitionData, NULL, 20000);
	}
}

void LED_PCA9532_SetDefaultHandle(LedControl_PCA9532_Handle_t *handle)
{
	DefaultHandle = handle;
}

LedControl_PCA9532_Handle_t * LED_PCA9532_GetDefaultHandle(void)
{
	return DefaultHandle;
}

void LED_PCA9532_Init(void)
{
#if defined(LED_PCA9532_I2C_ADDR) && defined(LED_COUNT_PCA9532_CONNECTED)
	LedControl_PCA9532_Config_t config;
	config.i2cAddress = LED_PCA9532_I2C_ADDR;
	config.ledCount = LED_COUNT_PCA9532_CONNECTED;
	config.pwmBitmask = LedInfo_PCA9532.PWMBitmask;
#if defined(LED_PCA9532_RST_ICIO)
	config.hasResetPin = true;
	config.resetIcio = LED_PCA9532_RST_ICIO;
	config.pulseResetOnInit = true;
#else
	config.hasResetPin = false;
	config.resetIcio = 0;
	config.pulseResetOnInit = false;
#endif

	DefaultHandle = LED_PCA9532_InitHandle(&config);
#else
	DefaultHandle = NULL;
#endif
}

void LED_PCA9532_SetTransition(uint8_t ledIndex, uint8_t dutyCycle, uint32_t timeUs)
{
	LED_PCA9532_SetTransitionHandle(DefaultHandle, ledIndex, dutyCycle, timeUs);
}

void LED_PCA9532_SetTransitionWithMask(uint16_t mask, uint8_t dutyCycle, uint32_t timeUs)
{
	LED_PCA9532_SetTransitionWithMaskHandle(DefaultHandle, mask, dutyCycle, timeUs);
}

void LED_PCA9532_QueueStates(void)
{
	LED_PCA9532_QueueStatesHandle(DefaultHandle);
}

void LED_PCA9532_FlushStates(void)
{
	LED_PCA9532_FlushStatesHandle(DefaultHandle);
}

