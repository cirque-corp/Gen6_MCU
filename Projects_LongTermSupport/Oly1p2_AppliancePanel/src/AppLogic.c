#include "AppLogic.h"

#include "MeasurementConfigs_Load.h"
#include "CRQ_TimestampApi.h"
#include "DebugPrintf.h"
#include "LedControl_PCA9532.h"
#include "ProjectConfig.h"

extern CustomMeasTaskInfo_t CustomMeasTaskInfo;



const LedInfo_PCA9532_t LedInfo_PCA9532 = {
    .PWMBitmask = 0x0000 /**< 1 bit for each LED indicating which PWM to use */,
};


void AppLogic_Init(void)
{
	CustomMeas_LoadFromGenerated(&CustomMeasTaskInfo);
	LED_PCA9532_Init();
	uint16_t allLedMask = (1 << LED_COUNT_PCA9532_CONNECTED) - 1;
	LED_PCA9532_SetTransitionWithMask(allLedMask, UINT8_MAX, 0); // start with all leds on
}

void AppLogic_FrameCallback(CustomMeasTaskInfo_t* pCustomMeasTaskInfo)
{
	(void)pCustomMeasTaskInfo;
}

static uint8_t dutyCycle = 0;
uint8_t ledIndex = 0;

void AppLogic_Process(void)
{
	// heartbeat debug printf each second
	static uint32_t lastDebugTimestamp = 0;
	uint32_t currentTimestamp = Cirque_GetTimestampUs();
    if(currentTimestamp - lastDebugTimestamp >= 1000000)
    {
        lastDebugTimestamp = currentTimestamp;
        DEBUG_PRINTF("Timestamp: %lu\n", currentTimestamp);
        DEBUG_PRINTF("dutyCycle(target): %u\n", dutyCycle);

        // For PCA9532, PWM duty is shared per channel.
        // Prime this LED's channel to the correct start, then do timed transition.
        uint8_t targetDuty = dutyCycle;                          // 0 or 255 in your toggle scheme
        uint8_t startDuty  = (targetDuty == 0) ? UINT8_MAX : 0; // fade-down starts at 255, fade-up starts at 0

        // 1) Immediate prime so the channel has the right starting duty
        LED_PCA9532_QueueStates();
        LED_PCA9532_SetTransition(ledIndex, startDuty, 0);
        LED_PCA9532_FlushStates();

        // 2) Timed ramp over 0.5 s
        LED_PCA9532_SetTransition(ledIndex, targetDuty, 500000);

        ledIndex++;
        if(ledIndex >= LED_COUNT_PCA9532_CONNECTED)
        {
            ledIndex = 0;

            // Toggle target between 0 and 255 each full pass
            dutyCycle++;
            if(dutyCycle > 0)
            {
                dutyCycle = UINT8_MAX;
            }
        }
    }
}