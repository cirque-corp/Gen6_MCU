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
		.pwmBitmask = 1 << 4, // LED 4 (HEARTBEAT) is PWM controlled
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
    {1,  7, {LED_PCA9532_INSTANCE_2,  3}, false, true }, // BTTN_8
    {0,  8, {LED_PCA9532_INSTANCE_2,  8}, false, false}, // BTTN_9
};
#define NUM_RADIO_GROUP_BUTTONS 6
ButtonIndex_t radioGroupButtons[NUM_RADIO_GROUP_BUTTONS] = {BTTN_3, BTTN_4, BTTN_5, BTTN_6, BTTN_7, BTTN_8}; // buttons that behave as a radio group

#define SLIDER_THRESHOLD 200
#define NUM_SLIDER_POINTS 7
#define SLIDER_POSITION_FP_BITS 8
#define SLIDER_POSITION_FP_SCALE (1 << SLIDER_POSITION_FP_BITS)
static const uint8_t sliderMeasIndex = 2; // assuming slider measurements are in measIndex 2
static const uint8_t sliderAdcIndices[NUM_SLIDER_POINTS] = 
{
    10, 
    12, 
    14, 
    15, 
    01, 
    03, 
    06
};
#define NUM_SLIDER_LEDS 8
static const ledAddr_t sliderLedAddresses[NUM_SLIDER_LEDS] = 
{
    {LED_PCA9532_INSTANCE_1, 3}, // S_LED 3
    {LED_PCA9532_INSTANCE_1, 2}, // S_LED 2
    {LED_PCA9532_INSTANCE_1, 1}, // S_LED 1
    {LED_PCA9532_INSTANCE_1, 0}, // S_LED 0
    {LED_PCA9532_INSTANCE_1, 7}, // S_LED 7
    {LED_PCA9532_INSTANCE_1, 6}, // S_LED 6
    {LED_PCA9532_INSTANCE_1, 5}, // S_LED 5
    {LED_PCA9532_INSTANCE_1, 4}, // S_LED 4
}; 
static int32_t SliderLedState = -1; // -1 indicates no valid state

#define NUM_STATUS_LEDS 3
static const ledAddr_t statusLeds[NUM_STATUS_LEDS] = 
{
    {LED_PCA9532_INSTANCE_2, 4}, // B_LED 13
    {LED_PCA9532_INSTANCE_2, 5}, // B_LED 14
    {LED_PCA9532_INSTANCE_2, 9}, // LED 18
};
typedef enum
{
    STATUS_LED_HEARTBEAT = 0,
    STATUS_LED_PRESENCE = 1,
    STATUS_LED_POWER_ACTIVE = 2
} StatusLedIndex_t;
#define PRESENCE_THRESHOLD 800
#define INACTIVITY_TIMEOUT_US 15000000 // 30 seconds
static bool ledsTurnedOffDueToInactivity = false;
static uint32_t lastActivityTimestamp = 0;

static void CheckSensorButtons(Olympus_MeasurementResult_t *pResultsArray);
static void ProcessButtonState(ButtonIndex_t buttonIndex, bool currentState, bool previousState);
static void SimpleButtonPressedHandler(LedButtonControl_t *buttonControl, bool currentState, bool previousState);
static void SetButtonLed(LedButtonControl_t *buttonControl, bool newState);
static void RadioButtonPressedHandler(ButtonIndex_t buttonIndex, bool currentState, bool previousState);
static void IncDecSliderButtonHandler(ButtonIndex_t buttonIndex, bool currentState, bool previousState);
static void IncDecSlider(ButtonIndex_t buttonIndex);
static void UpdateSliderState(Olympus_MeasurementResult_t *pResultsArray);
static void SetSliderToPosition(int32_t sliderPosition_Q8);
static void SetSliderLedsToPosition(int32_t position);
static void SetStatusLed(StatusLedIndex_t ledIndex, bool isOn);
static void SetStatusLedPWM(StatusLedIndex_t ledIndex, bool isOn, uint32_t transitionTimeUs);
static void CheckForPresence(Olympus_MeasurementResult_t *pResultsArray);
static int32_t CalculatePresenceValue(Olympus_MeasurementResult_t *pResultsArray);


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
    SetSliderLedsToPosition(0);
    SetStatusLed(STATUS_LED_HEARTBEAT, false);
    SetStatusLed(STATUS_LED_PRESENCE, false);
    SetStatusLed(STATUS_LED_POWER_ACTIVE, true); // turn on status LED 3 to indicate system is active
    ledButtonControls[BTTN_8].isPressed = true;
    ProcessButtonState(BTTN_8, ledButtonControls[BTTN_8].isPressed, !ledButtonControls[BTTN_8].isPressed); // set initial state of button 8 LED
}

void AppLogic_FrameCallback(CustomMeasTaskInfo_t* pCustomMeasTaskInfo)
{
	(void)pCustomMeasTaskInfo;
    // check button states and update LEDs accordingly
    CheckSensorButtons(pCustomMeasTaskInfo->pResultsArray);
    UpdateSliderState(pCustomMeasTaskInfo->pResultsArray);
    CheckForPresence(pCustomMeasTaskInfo->pResultsArray);
}

static void CheckSensorButtons(Olympus_MeasurementResult_t *pResultsArray)
{
    for (size_t i = 0; i < NUM_BUTTONS; ++i)
    {
        LedButtonControl_t *buttonControl = &ledButtonControls[i];
        uint8_t measIndex = buttonControl->measIndex;
        uint8_t adcIndex = buttonControl->adcIndex;
        bool previousState = buttonControl->isPressed;
        bool currentState = (pResultsArray[measIndex].result[adcIndex] > BUTTON_THRESHOLD) ? true : false;
        buttonControl->isPressed = currentState;
        ProcessButtonState((ButtonIndex_t)i, currentState, previousState);
    }
}
static void ProcessButtonState(ButtonIndex_t buttonIndex, bool currentState, bool previousState)
{
    LedButtonControl_t *buttonControl = &ledButtonControls[buttonIndex];
    switch(buttonIndex)
    {
        case BTTN_1:
        case BTTN_2:
            IncDecSliderButtonHandler(buttonIndex, currentState, previousState);
            break;
        case BTTN_3:
        case BTTN_4:
        case BTTN_5:
        case BTTN_6:
        case BTTN_7:
        case BTTN_8:
            RadioButtonPressedHandler(buttonIndex, currentState, previousState);
            break;
        case BTTN_9:
            SimpleButtonPressedHandler(buttonControl, currentState, previousState);
            break;
        default:
            break;
    }
}

static void SimpleButtonPressedHandler(LedButtonControl_t *buttonControl, bool currentState, bool previousState)
{
    if (currentState && !previousState) // button pressed
    {
        SetButtonLed(buttonControl, !buttonControl->ledIsOn); // toggle LED state
    }
}
static void SetButtonLed(LedButtonControl_t *buttonControl, bool newState)
{
    uint8_t ledIndex = buttonControl->ledAddr.ledIndex;
    LedPca9532Instance_t deviceIndex = buttonControl->ledAddr.deviceIndex;
    if (ledHandles[deviceIndex] != NULL)
    {
        uint8_t dutyCycle = newState ? UINT8_MAX : 0;
        LED_PCA9532_SetTransitionHandle(ledHandles[deviceIndex], ledIndex, dutyCycle, 0); // immediate change

        buttonControl->ledIsOn = newState;
        size_t buttonIndex = buttonControl - ledButtonControls; // calculate index based on pointer arithmetic
        DEBUG_PRINTF("Button %d state changed: %d\n", buttonIndex, buttonControl->ledIsOn);
    }
}
static void RadioButtonPressedHandler(ButtonIndex_t buttonIndex, bool currentState, bool previousState)
{
    if (currentState && !previousState) // button pressed
    {
        // turn off all other buttons in the radio group
        for (size_t i = 0; i < NUM_RADIO_GROUP_BUTTONS; ++i)
        {
            LedButtonControl_t *otherButton = &ledButtonControls[radioGroupButtons[i]];
            bool newButtonState = (otherButton == &ledButtonControls[buttonIndex]);
            SetButtonLed(otherButton, newButtonState);
        }
    }
}
    
static void IncDecSliderButtonHandler(ButtonIndex_t buttonIndex, bool currentState, bool previousState)
{
    static uint32_t lastRepeatTimestamp[2] = {0,0};
    uint32_t currentTimestamp = Cirque_GetTimestampUs();
    SetButtonLed(&ledButtonControls[buttonIndex], currentState); // update LED state to reflect button press/release
    if(currentState && !previousState) // button pressed
    {
        IncDecSlider(buttonIndex);
        lastRepeatTimestamp[buttonIndex] = currentTimestamp;
    }
    else if(currentState && previousState) // button held down
    {
        if(currentTimestamp - lastRepeatTimestamp[buttonIndex] >= 500000) // repeat every 500ms
        {
            lastRepeatTimestamp[buttonIndex] = currentTimestamp;
            IncDecSlider(buttonIndex);
        }
    }
    else if(!currentState && previousState) // button released
    {
        // reset the repeat timestamp to allow immediate response on next press
        lastRepeatTimestamp[buttonIndex] = 0;
    }
}

static void IncDecSlider(ButtonIndex_t buttonIndex)
{
    int32_t currentSliderPosition = SliderLedState;
    if (buttonIndex == BTTN_2) // decrement
    {
        currentSliderPosition -= 1; // decrement by one position
    }
    else if (buttonIndex == BTTN_1) // increment
    {
        currentSliderPosition += 1; // increment by one position
    }
    // clamp the value to valid range
    if (currentSliderPosition < 0)
    {
        currentSliderPosition = 0;
    }
    else if (currentSliderPosition > NUM_SLIDER_LEDS - 1)
    {
        currentSliderPosition = NUM_SLIDER_LEDS - 1;
    }
    SetSliderLedsToPosition(currentSliderPosition);
}

static void UpdateSliderState(Olympus_MeasurementResult_t *pResultsArray)
{
    // extract slider measurements values from the results array
    int16_t sliderValues[NUM_SLIDER_POINTS];
    for (size_t i = 0; i < NUM_SLIDER_POINTS; ++i)
    {
        uint8_t adcIndex = sliderAdcIndices[i];
        sliderValues[i] = pResultsArray[sliderMeasIndex].result[adcIndex]; // measIndex 2 for slider
    }
    // zero out anything below threshold
    for (size_t i = 0; i < NUM_SLIDER_POINTS; ++i)
    {
        if (sliderValues[i] < SLIDER_THRESHOLD)
        {
            sliderValues[i] = 0;
        }
    }
    // Take weighted average of the slider values to determine position
    int32_t weightedSum = 0;
    int32_t totalWeight = 0;
    for (size_t i = 0; i < NUM_SLIDER_POINTS; ++i)
    {
        weightedSum += sliderValues[i] * (i); 
        totalWeight += sliderValues[i];
    }
    int32_t sliderPosition_Q8 = -1; // -1 indicates no valid position
    if (totalWeight > 0)
    {
        int32_t weightedSumScaled = weightedSum << SLIDER_POSITION_FP_BITS;
        sliderPosition_Q8 = (weightedSumScaled + (totalWeight / 2)) / totalWeight;
    }
    SetSliderToPosition(sliderPosition_Q8);
    
}
static void SetSliderToPosition(int32_t sliderPosition_Q8)
{
    static int32_t lastSliderPositionReport_Q8 = -1;
    if (sliderPosition_Q8 != lastSliderPositionReport_Q8)
    {
        lastSliderPositionReport_Q8 = sliderPosition_Q8;
        if(sliderPosition_Q8 >= 0)
        {
            int32_t scaledPosition = (sliderPosition_Q8 * NUM_SLIDER_LEDS) / NUM_SLIDER_POINTS; // scale to number of LEDs
            int32_t sliderPositionIntRounded = (scaledPosition + (1 << (SLIDER_POSITION_FP_BITS - 1))) >> SLIDER_POSITION_FP_BITS;
            SetSliderLedsToPosition(sliderPositionIntRounded);
        }
    }
}


static void SetSliderLedsToPosition(int32_t position)
{
    SliderLedState = position;
    for (size_t i = 0; i < NUM_SLIDER_LEDS; ++i)
    {
        uint8_t ledIndex = sliderLedAddresses[i].ledIndex;
        LedPca9532Instance_t deviceIndex = sliderLedAddresses[i].deviceIndex;
        if (ledHandles[deviceIndex] != NULL)
        {
            uint8_t dutyCycle = (position >= i) ? UINT8_MAX : 0; // turn on the LED corresponding to the position
            LED_PCA9532_SetTransitionHandle(ledHandles[deviceIndex], ledIndex, dutyCycle, 0); // assuming immediate transition
        }
    }
}


static void SetStatusLedPWM(StatusLedIndex_t ledIndex, bool isOn, uint32_t transitionTimeUs)
{
    if (ledIndex < NUM_STATUS_LEDS)
    {
        ledAddr_t ledAddr = statusLeds[ledIndex];
        if (ledHandles[ledAddr.deviceIndex] != NULL)
        {
            uint8_t dutyCycle = isOn ? UINT8_MAX : 0;
            LED_PCA9532_SetTransitionHandle(ledHandles[ledAddr.deviceIndex], ledAddr.ledIndex, dutyCycle, transitionTimeUs);
        }
    }
}
static void SetStatusLed(StatusLedIndex_t ledIndex, bool isOn)
{
    SetStatusLedPWM(ledIndex, isOn, 0); // immediate transition
}


static void CheckForPresence(Olympus_MeasurementResult_t *pResultsArray)
{
    // Assuming presence is detected by a specific measurement index and ADC index
    int32_t presenceValue = CalculatePresenceValue(pResultsArray);
    
    // filter the presence value to avoid rapid toggling
    static int32_t filteredPresenceValue = 0;
    filteredPresenceValue = (filteredPresenceValue * 7 + presenceValue) / 8;
    presenceValue = filteredPresenceValue;
    
    static bool lastPresenceDetected = false;
    bool presenceDetected = (presenceValue > PRESENCE_THRESHOLD) ? true : false;
    if(presenceDetected != lastPresenceDetected)
    {
        lastPresenceDetected = presenceDetected;
        SetStatusLed(STATUS_LED_PRESENCE, presenceDetected);
    }
    if(presenceDetected)
    {
        lastActivityTimestamp = Cirque_GetTimestampUs();
        if(ledsTurnedOffDueToInactivity)
        {
            // turn on all LEDs to previous states or default state
            SetSliderLedsToPosition(SliderLedState >= 0 ? SliderLedState : 0);
            for (size_t i = 0; i < NUM_BUTTONS; ++i)
            {
                SetButtonLed(&ledButtonControls[i], ledButtonControls[i].ledIsOn);
            }
            SetStatusLed(STATUS_LED_POWER_ACTIVE, true);
            ledsTurnedOffDueToInactivity = false;
        }
    }
}

static int32_t CalculatePresenceValue(Olympus_MeasurementResult_t *pResultsArray)
{
    uint8_t presenceMeasIndex = 3;
    // sum up 8 greatest values from the presence measurement results
    int32_t sum = 0;
    // copy the results to a temporary array
    int32_t temp[16];
    for (size_t i = 0; i < 16; ++i)
    {
        temp[i] = pResultsArray[presenceMeasIndex].result[i];
    }
    // sort the temporary array in descending order
    for (size_t i = 0; i < 16 - 1; ++i)
    {
        for (size_t j = i + 1; j < 16; ++j)
        {
            if (temp[j] > temp[i])
            {
                int32_t t = temp[i];
                temp[i] = temp[j];
                temp[j] = t;
            }
        }
    }
    // sum the 8 greatest values
    for (size_t i = 0; i < 8; ++i)
    {
        sum += temp[i];
    }
    return sum;
}

void AppLogic_Process(void)
{
	// heartbeat debug printf each second
	static uint32_t lastDebugTimestamp = 0;
	uint32_t currentTimestamp = Cirque_GetTimestampUs();
    if(currentTimestamp - lastDebugTimestamp >= 1000000)
    {
        lastDebugTimestamp = currentTimestamp;
        DEBUG_PRINTF("Timestamp: %lu\n", currentTimestamp);
        // toggle status LED 1 to indicate system is alive
        static bool statusLed1State = false;
        statusLed1State = !statusLed1State;
        SetStatusLedPWM(STATUS_LED_HEARTBEAT, statusLed1State, 750000); // 500ms transition time
    }
    // if no activity/presence for 30 seconds, save current LED states and turn off all LEDs
    if(currentTimestamp - lastActivityTimestamp >= INACTIVITY_TIMEOUT_US && !ledsTurnedOffDueToInactivity)
    {
        // turn off all LEDs except heartbeat LED (status LED 1)
        uint16_t ledDevice0Mask = (uint16_t)((1u << ledConfig[LED_PCA9532_INSTANCE_1].ledCount) - 1u);
        LED_PCA9532_SetTransitionWithMaskHandle(ledHandles[0], ledDevice0Mask, 0, 0); // turn off all LEDs immediately
        uint16_t ledDevice1Mask = 0xFFFF & ~(1 << statusLeds[STATUS_LED_HEARTBEAT].ledIndex); // turn off all except heartbeat LED
        LED_PCA9532_SetTransitionWithMaskHandle(ledHandles[1], ledDevice1Mask, 0, 0); // turn off all LEDs slowly
        ledsTurnedOffDueToInactivity = true;
    }
}
