#include "AppLogic.h"

#include "MeasurementConfigs_Load.h"
#include "CRQ_TimestampApi.h"
#include "DebugPrintf.h"
#include "LedControl_PCA9532.h"
#include "ProjectConfig.h"

extern CustomMeasTaskInfo_t CustomMeasTaskInfo;


static LedControl_PCA9532_Handle_t* ledHandles[LED_PCA9532_MAX_INSTANCES] = {NULL};

#define LED_PCA9532_I2C_ADDR 0x61
#define LED_PCA9532_RST_ICIO 9
#define LED_COUNT_PCA9532_CONNECTED 12

#define LED_PCA9532_I2C_ADDR_2 0x60
#define LED_COUNT_PCA9532_CONNECTED_2 8

static const LedControl_PCA9532_Config_t ledConfig[LED_PCA9532_MAX_INSTANCES] = {
    {
        .i2cAddress = 0x60,
        .ledCount = 8,
        .pwmBitmask = 0x0000,
        .hasResetPin = true,
        .resetIcio = LED_PCA9532_RST_ICIO,
        .pulseResetOnInit = true
    },
	{
		.i2cAddress = 0x61,
		.ledCount = 12,
		.pwmBitmask = 0x0000,
		.hasResetPin = true,
		.resetIcio = LED_PCA9532_RST_ICIO,
		.pulseResetOnInit = false // Shared reset line: pulse once during primary init.
	},
};


void AppLogic_Init(void)
{
    CustomMeas_LoadFromGenerated(&CustomMeasTaskInfo);

	for(size_t i = 0; i < LED_PCA9532_MAX_INSTANCES; ++i)
	{
    	ledHandles[i] = LED_PCA9532_InitHandle(&ledConfig[i]);
		if(ledHandles[i] != NULL)
		{
			uint16_t allLedMask = (ledConfig[i].ledCount >= 16u) ? UINT16_MAX : (uint16_t)((1u << ledConfig[i].ledCount) - 1u);
			LED_PCA9532_SetTransitionWithMaskHandle(ledHandles[i], allLedMask, UINT8_MAX, 0); // start with all leds on
		}
	}
}

void AppLogic_FrameCallback(CustomMeasTaskInfo_t* pCustomMeasTaskInfo)
{
	(void)pCustomMeasTaskInfo;
}

static uint8_t dutyCycle[LED_PCA9532_MAX_INSTANCES] = {0};
uint8_t ledIndex[LED_PCA9532_MAX_INSTANCES] = {0};

void AppLogic_Process(void)
{
    if(ledHandles[0] == NULL)
    {
        return;
    }

	// heartbeat debug printf each second
	static uint32_t lastDebugTimestamp = 0;
	uint32_t currentTimestamp = Cirque_GetTimestampUs();
    if(currentTimestamp - lastDebugTimestamp >= 500000)
    {
        lastDebugTimestamp = currentTimestamp;
        DEBUG_PRINTF("Timestamp: %lu\n", currentTimestamp);

		for(size_t i = 0; i < LED_PCA9532_MAX_INSTANCES; ++i)
		{
			if(ledHandles[i] != NULL)
			{
				// For PCA9532, PWM duty is shared per channel.
				// Prime this LED's channel to the correct start, then do timed transition.
				uint8_t targetDuty = dutyCycle[i];                          // 0 or 255 in your toggle scheme
				uint8_t startDuty  = (targetDuty == 0) ? UINT8_MAX : 0; // fade-down starts at 255, fade-up starts at 0
				// 1) Immediate prime so the channel has the right starting duty
				LED_PCA9532_QueueStatesHandle(ledHandles[i]);
				LED_PCA9532_SetTransitionHandle(ledHandles[i], ledIndex[i], startDuty, 0);
				LED_PCA9532_FlushStatesHandle(ledHandles[i]);

				// 2) Timed ramp over 0.5 s
        		LED_PCA9532_SetTransitionHandle(ledHandles[i], ledIndex[i], targetDuty, 300000);
				uint32_t tstamp = Cirque_GetTimestampUs();
				DEBUG_PRINTF("%lu - LED[%u] index: %u, dutyCycle(target): %u\n", tstamp, i, ledIndex[i], dutyCycle[i]);

				ledIndex[i]++;
				if(ledIndex[i] >= ledConfig[i].ledCount)
				{
					ledIndex[i] = 0;
					
					// Toggle target between 0 and 255 each full pass
					dutyCycle[i]++;
					if(dutyCycle[i] > 0)
					{
						dutyCycle[i] = UINT8_MAX;
					}
				}

			}
		}
    }
}