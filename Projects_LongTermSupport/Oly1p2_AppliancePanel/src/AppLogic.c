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

typedef enum 
{
	LED_PCA9532_INSTANCE_1 = 0,
	LED_PCA9532_INSTANCE_2 = 1,
} LedPca9532Instance_t;

typedef struct ledAddr_t
{
	LedPca9532Instance_t deviceIndex;
	uint8_t ledIndex;
} ledAddr_t;

typedef struct LedButtonControl_t
{
    uint8_t measIndex;
    uint8_t adcIndex;
    ledAddr_t ledAddr;
    bool isPressed;
    bool ledIsOn;
} LedButtonControl_t;

// if the sensitivity isn't uniform, we can add this to the button struct
#define BUTTON_THRESHOLD 2000 

typedef enum
{
    BTTN_1,
    BTTN_2,
    BTTN_3,
    BTTN_4,
    BTTN_5,
    BTTN_6,
    BTTN_7,
    BTTN_8,
    BTTN_9
} ButtonIndex_t;

#define NUM_BUTTONS 9
LedButtonControl_t ledButtonControls[NUM_BUTTONS] = {
    {0, 13, {LED_PCA9532_INSTANCE_2,  7}, false, false}, // BTTN_1
    {1,  5, {LED_PCA9532_INSTANCE_2,  1}, false, false}, // BTTN_2
    {0, 11, {LED_PCA9532_INSTANCE_2,  6}, false, false}, // BTTN_3
    {0,  4, {LED_PCA9532_INSTANCE_2, 10}, false, false}, // BTTN_4
    {0,  2, {LED_PCA9532_INSTANCE_2, 11}, false, false}, // BTTN_5
    {1, 11, {LED_PCA9532_INSTANCE_2,  0}, false, false}, // BTTN_6
    {1,  9, {LED_PCA9532_INSTANCE_2,  2}, false, false}, // BTTN_7
    {1,  7, {LED_PCA9532_INSTANCE_2,  3}, false, false}, // BTTN_8
    {0,  8, {LED_PCA9532_INSTANCE_2,  8}, false, false}, // BTTN_9
};


static void CheckSensorButtons(Olympus_MeasurementResult_t *pResultsArray);



void AppLogic_Init(void)
{
    CustomMeas_LoadFromGenerated(&CustomMeasTaskInfo);

	for(size_t i = 0; i < LED_PCA9532_MAX_INSTANCES; ++i)
	{
    	ledHandles[i] = LED_PCA9532_InitHandle(&ledConfig[i]);
		if(ledHandles[i] != NULL)
		{
			uint16_t allLedMask = (ledConfig[i].ledCount >= 16u) ? UINT16_MAX : (uint16_t)((1u << ledConfig[i].ledCount) - 1u);
			LED_PCA9532_SetTransitionWithMaskHandle(ledHandles[i], allLedMask, 0, 0); // start with all leds off
		}
	}

}

void AppLogic_FrameCallback(CustomMeasTaskInfo_t* pCustomMeasTaskInfo)
{
	(void)pCustomMeasTaskInfo;
    // check button states and update LEDs accordingly
    CheckSensorButtons(pCustomMeasTaskInfo->pResultsArray);
}

void CheckSensorButtons(Olympus_MeasurementResult_t *pResultsArray)
{
    for (size_t i = 0; i < NUM_BUTTONS; ++i)
    {
        LedButtonControl_t *buttonControl = &ledButtonControls[i];
        uint8_t measIndex = buttonControl->measIndex;
        uint8_t adcIndex = buttonControl->adcIndex;
        bool previousState = buttonControl->isPressed;
        bool currentState = (pResultsArray[measIndex].result[adcIndex] > BUTTON_THRESHOLD) ? true : false;
        buttonControl->isPressed = currentState;

        if (currentState && !previousState) // button pressed
        {
            uint8_t ledIndex = buttonControl->ledAddr.ledIndex;
            LedPca9532Instance_t deviceIndex = buttonControl->ledAddr.deviceIndex;
            if (ledHandles[deviceIndex] != NULL)
            {
                buttonControl->ledIsOn = !buttonControl->ledIsOn; // toggle LED state
                uint8_t dutyCycle = buttonControl->ledIsOn ? UINT8_MAX : 0;
                LED_PCA9532_SetTransitionHandle(ledHandles[deviceIndex], ledIndex, dutyCycle, 0); // immediate change
                DEBUG_PRINTF("Button %d state changed: %d\n", i, buttonControl->ledIsOn);
            }
        }
    }
}


void AppLogic_Process(void)
{
	// heartbeat debug printf each second
	static uint32_t lastDebugTimestamp = 0;
	uint32_t currentTimestamp = Cirque_GetTimestampUs();
    if(currentTimestamp - lastDebugTimestamp >= 500000)
    {
        lastDebugTimestamp = currentTimestamp;
        DEBUG_PRINTF("Timestamp: %lu\n", currentTimestamp);

    }
}
