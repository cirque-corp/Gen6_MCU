#include "LedControl_PCA9532.h"
#include "olympus_1p2.h"
#include "CRQ_DelayCallbackApi.h"
#include "CRQ_TimestampApi.h"
#include "CRQ_DelayCallbackApi.h"
#include <stddef.h>
#include <string.h>
#include "I2cMasterHw.h"
#include "PlatformFunctions.h"
#include "ProjectConfig.h"
#include "Utils.h"


#if (LED_COUNT_PCA9532_CONNECTED > 0)

typedef struct LedDelayTransitionData_t
{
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

#define PCA9532_MAX_MESSAGE_LENGTH (sizeof(LedState_PCA9532_t)+1)

LedState_PCA9532_t LedStates_PCA9532_Pending;
LedState_PCA9532_t LedStates_PCA9532_Current;

LedDelayTransitionData_t LedDelayTransitions[2];

static bool ActivelyQueuing = false;

static uint16_t TimedPwmCancelMask = 0;
static void TimedPwm_DelayCallback(LedDelayTransitionData_t *transitionData, void *unused);
static void LEDTransitionWithMask_SinglePWM(uint16_t mask, uint8_t dutyCycle, uint32_t timeUs, size_t pwmId);

void LED_PCA9532_Init(void)
{
	// Modify GPIO registers only while interrupts are disabled
	uint32_t intStatus = Platform_DisableInterrupts();
	// Reset pulse needs to be 10ns (Less than 1 instruction long).
	// 400ns (15 instructions) after reset is when
	// the part's I2C and LEDs will be reset.
	*A_GPIO_ALT_FUNCT &= ~(1 << LED_PCA9532_RST_ICIO);
	*A_GPIO_DATA_OUT &= ~(1 << LED_PCA9532_RST_ICIO);
	*A_GPIO_OE |= (1 << LED_PCA9532_RST_ICIO);

	// Do some extra setup before releasing reset
	memset(&LedStates_PCA9532_Pending, 0, sizeof(LedStates_PCA9532_Pending));
	memset(&LedStates_PCA9532_Current, 0, sizeof(LedStates_PCA9532_Current));

	// Default state of PCA9532 part
	LedStates_PCA9532_Current.PWM0 = 0x80;
	LedStates_PCA9532_Current.PWM1 = 0x80;

	// Release reset
	*A_GPIO_DATA_OUT |= (1 << LED_PCA9532_RST_ICIO);
	Platform_EnableInterrupts(intStatus);

	I2cMasterHw_Init();

	LED_PCA9532_FlushStates();
}

void LED_PCA9532_SetTransition(uint8_t ledIndex, uint8_t dutyCycle, uint32_t timeUs)
{
	LED_PCA9532_SetTransitionWithMask(1 << ledIndex, dutyCycle, timeUs);
}

void LED_PCA9532_SetTransitionWithMask(uint16_t mask, uint8_t dutyCycle, uint32_t timeUs)
{
	if(~LedInfo_PCA9532.PWMBitmask & mask)
	{
		LEDTransitionWithMask_SinglePWM(~LedInfo_PCA9532.PWMBitmask & mask, dutyCycle, timeUs, 0);
	}
	if(LedInfo_PCA9532.PWMBitmask & mask)
	{
		LEDTransitionWithMask_SinglePWM(LedInfo_PCA9532.PWMBitmask & mask, dutyCycle, timeUs, 1);
	}
}

static void LEDTransitionWithMask_SinglePWM(uint16_t mask, uint8_t dutyCycle, uint32_t timeUs, size_t pwmId)
{

	if( timeUs != 0 )
	{
		// Make a recursive call that calculates time left and uses that
		// to find out what duty cycle it should be at the moment. Then it calls
		// Cirque_DelayCallback on itself to wake up in some time and update the
		// duty cycle until it is done.
		LedDelayTransitions[pwmId].ledMask = mask;
		LedDelayTransitions[pwmId].startDutyCycle = (pwmId == 0) ? LedStates_PCA9532_Current.PWM0 : LedStates_PCA9532_Current.PWM1;
		LedDelayTransitions[pwmId].targetDutyCycle = dutyCycle;
		LedDelayTransitions[pwmId].startTimestamp = Cirque_GetTimestampUs();
		LedDelayTransitions[pwmId].completionTimestamp = LedDelayTransitions[pwmId].startTimestamp + timeUs;


		uint32_t intStatus = Platform_DisableInterrupts();
		TimedPwmCancelMask &= ~(LedDelayTransitions[pwmId].ledMask);
		Platform_EnableInterrupts(intStatus);

		bool rc = Cirque_DelayCallback( (CRQ_DelayCallbackFunc_t)TimedPwm_DelayCallback, &LedDelayTransitions[pwmId], NULL, 20000 );

		if(rc == true)
		{
			return;
		}
		else
		{
			// Fall through and immediately act on input parameters
		}
	}

	for(size_t tempPwmId = 0; tempPwmId < 2; ++tempPwmId)
	{
		uint16_t servicingMask = (tempPwmId == 0) ? ( ~LedInfo_PCA9532.PWMBitmask & mask ) : ( LedInfo_PCA9532.PWMBitmask & mask );
		size_t i = 0;
		uint8_t tempLS[4] = { 0 };
		uint8_t tempLSMask[4] = { 0 };
		uint8_t commonLSSetting;

		if (servicingMask == 0) continue;

		if(dutyCycle == 0)
		{
			commonLSSetting = 0x0;
		}
		else if(dutyCycle == UINT8_MAX)
		{
			commonLSSetting = 0x1;
		}
		else
		{
			commonLSSetting = (tempPwmId + 2);
		}

		uint32_t intStatus = Platform_DisableInterrupts();
		// If any delay callbacks are in process for this mask of LEDs, set flags
		// to make them stop so they don't overwrite this operation.
		TimedPwmCancelMask |= servicingMask;
		Platform_EnableInterrupts(intStatus);

		for(uint16_t tempMask = servicingMask; tempMask != 0; tempMask >>= 1, ++i)
		{
			if(tempMask & 0x1)
			{
				size_t shift = (i % 4) * 2;
				size_t byteOffset = i / 4;

				tempLS[byteOffset] |= commonLSSetting << shift;
				tempLSMask[byteOffset] |= 0x3 << shift;
			}
		}
		LedStates_PCA9532_Pending.LS0 = (~tempLSMask[0] & LedStates_PCA9532_Pending.LS0) | tempLS[0];
		LedStates_PCA9532_Pending.LS1 = (~tempLSMask[1] & LedStates_PCA9532_Pending.LS1) | tempLS[1];
		LedStates_PCA9532_Pending.LS2 = (~tempLSMask[2] & LedStates_PCA9532_Pending.LS2) | tempLS[2];
		LedStates_PCA9532_Pending.LS3 = (~tempLSMask[3] & LedStates_PCA9532_Pending.LS3) | tempLS[3];

		if(tempPwmId == 0)
		{
			LedStates_PCA9532_Pending.PWM0 = dutyCycle;
		}
		else
		{
			LedStates_PCA9532_Pending.PWM1 = dutyCycle;
		}
	}

	if(!ActivelyQueuing)
	{
		LED_PCA9532_FlushStates();
	}
}

void LED_PCA9532_QueueStates(void)
{
	ActivelyQueuing = true;
}


static bool GetFirstAndLastDiffIndexs(size_t * firstChangedIndex, size_t * lastChangedIndex)
{
	size_t first = (size_t) -1;
	size_t last = 0;
	bool areThereDifferences = false;

	for(size_t i = 0; i < sizeof(LedState_PCA9532_t); ++i)
	{
		if( ((uint8_t*)&LedStates_PCA9532_Pending)[i] != ((uint8_t*)&LedStates_PCA9532_Current)[i] )
		{
			areThereDifferences = true;

			if( i < first )
			{
				first = i;
			}
			if( i > last )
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

bool LED_PCA9532_Write(uint8_t address,
        uint8_t reg,
        uint8_t length,
        uint8_t *data)
{
	uint8_t tx_buffer[PCA9532_MAX_MESSAGE_LENGTH];
	tx_buffer[0] = reg;
	memcpy(&tx_buffer[1], data, length);
	return (Cirque_OK == I2cMasterHw_Transact_InternalBuffer(address, tx_buffer, length + 1, 0, 0)) ? true : false;
}

void LED_PCA9532_FlushStates(void)
{
	size_t firstIdx, lastIdx;

	if(GetFirstAndLastDiffIndexs(&firstIdx, &lastIdx))
	{
		size_t length = lastIdx - firstIdx + 1;

		bool success = LED_PCA9532_Write(
				LED_PCA9532_I2C_ADDR,
				0x10 | ( 2 + firstIdx),
				length,
				&(((uint8_t*)&LedStates_PCA9532_Pending)[firstIdx]));

		if(success)
		{
			memcpy(&LedStates_PCA9532_Current, &LedStates_PCA9532_Pending, sizeof(LedStates_PCA9532_Pending));
		}
		else
		{
			Cirque_DelayCallback( (CRQ_DelayCallbackFunc_t)LED_PCA9532_FlushStates, NULL, NULL, 40000 );
		}
	}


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

	// Discontinue timed PWM modifications.
	if(TimedPwmCancelMask & transitionData->ledMask) return;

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


	LED_PCA9532_SetTransitionWithMask(transitionData->ledMask, (uint8_t)newDutyCycle, 0);
	TimedPwmCancelMask &= ~(transitionData->ledMask);


	if(percentProgress_Q8 < (1 << 8))
	{
		Cirque_DelayCallback( (CRQ_DelayCallbackFunc_t)TimedPwm_DelayCallback, transitionData, NULL, 20000 );
	}
}
#endif // LED_COUNT_PCA9532_CONNECTED

