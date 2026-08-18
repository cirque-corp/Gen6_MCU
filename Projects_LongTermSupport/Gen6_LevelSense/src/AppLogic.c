#include "AppLogic.h"

#include "MeasurementConfigs_Load.h"
#include "CRQ_TimestampApi.h"
#include "DebugPrintf.h"
#include "ProjectConfig.h"
#include "Gen6_1p3.h"

extern CustomMeasTaskInfo_t CustomMeasTaskInfo;


typedef struct
{
	uint8_t measIndex;
	uint8_t resultIndex;
	int16_t threshold;
} ElectrodeButtonConfig_t;

static ElectrodeButtonConfig_t ElectrodeButtonConfigs[2] =
{
	{ // AS Button
		.measIndex = 2,
		.resultIndex = 11,
		.threshold = 10000,
	},
	{ // DS Button
		.measIndex = 2,
		.resultIndex = 12,
		.threshold = 10000,
	},
};

static uint32_t ButtonState = 0;

/** Electrode LEDS ***************
    To use the Electrode Leds the developer must define ELECTRODE_LED_ENABLED to 1 in the build process (build-config.ps1)
    You must also globally declare the extern variables in ElectrodeLedConfig.h
        * const ElectrodeLEDConfig_t ElectrodeLEDConfigs[];
        * const size_t ElectrodeLEDConfigsSize;
        * uint32_t ElectrodeLED_CurrentState;
 */
const ElectrodeLEDConfig_t ElectrodeLEDConfigs[16] = 
{
	{ .pinIndex = 27, .reserved = 0 }, // SL6
	{ .pinIndex = 28, .reserved = 0 }, // SL5
	{ .pinIndex = 29, .reserved = 0 }, // SL4
	{ .pinIndex = 30, .reserved = 0 }, // SL3
	{ .pinIndex = 31, .reserved = 0 }, // SL2
	{ .pinIndex = 32, .reserved = 0 }, // SL1
	{ .pinIndex = 33, .reserved = 0 }, // S_CENTER
	{ .pinIndex = 34, .reserved = 0 }, // SR1
	{ .pinIndex = 35, .reserved = 0 }, // SR2
	{ .pinIndex = 36, .reserved = 0 }, // SR3
	{ .pinIndex = 37, .reserved = 0 }, // SR4
	{ .pinIndex = 38, .reserved = 0 }, // SR5
	{ .pinIndex = 39, .reserved = 0 }, // SR6
	{ .pinIndex = 40, .reserved = 0 }, // LOW_POWER_LED
	{ .pinIndex = 41, .reserved = 0 }, // LIVE_WIRE_LED
	{ .pinIndex = 42, .reserved = 0 }, // DEEP_SCAN_LED
};
const size_t ElectrodeLEDConfigsSize = sizeof(ElectrodeLEDConfigs) / sizeof(ElectrodeLEDConfigs[0]);
uint32_t ElectrodeLED_CurrentState = 0x0001;

COMPILE_TIME_ASSERT(sizeof(ElectrodeLEDConfigs) / sizeof(ElectrodeLEDConfigs[0]) <= 32, ElectrodeLEDConfigs_must_not_exceed_32_for_ElectrodeLED_CurrentState);

static int16_t StudDetectValues[13] = {0};
static bool RecalibrationNeeded = false;
#define STUD_DETECT_THRESHOLD 700
#define STUD_DETECT_HYSTERESIS 100
#define NEGATIVITY_SUM_THRESHOLD -6000

#define INACTIVITY_SHUTDOWN_TIMEOUT_US (45u * 1000u * 1000u)

static void UpdateStudDetectValues(int16_t* frameImage, int16_t* studDetectValues);
static bool WakeButtonState = false;
static void CheckWakeButton();
static void ProcessElectrodeButtons(Gen6_MeasurementResult_t *pResultsArray);
static void SetElectrodeLeds();


void AppLogic_Init(void)
{
    CustomMeas_LoadFromGenerated(&CustomMeasTaskInfo);
    InactivityShutdown_Init(INACTIVITY_SHUTDOWN_TIMEOUT_US);
}

void AppLogic_FrameCallback(CustomMeasTaskInfo_t* pCustomMeasTaskInfo)
{
	(void)pCustomMeasTaskInfo;
    // User-defined end of frame processing can be added here
	UpdateStudDetectValues(pCustomMeasTaskInfo->pResultsArray[0].result, StudDetectValues);
	// button handling
    CheckWakeButton();
	// electrode button handling
    ProcessElectrodeButtons(pCustomMeasTaskInfo->pResultsArray);
    SetElectrodeLeds();
}

void AppLogic_Process(void)
{
    InactivityShutdown_Process();

    // send string every second
    static uint32_t lastDebugTimestamp = 0;
    uint32_t currentTimestamp = Cirque_GetTimestampUs();
    if(currentTimestamp - lastDebugTimestamp >= 1000000)
    {
        lastDebugTimestamp = currentTimestamp;
        DEBUG_PRINTF("Timestamp: %lu\n", currentTimestamp);
    }

}

static void UpdateStudDetectValues(int16_t* frameImage, int16_t* studDetectValues)
{
	// grab indexes that correspond to the stud detect values in the frame image
	static int indexes[13] = {1, 3, 5, 7, 9, 11, 13, 15, 16+1, 16+3, 16+5, 16+7, 16+9};
	int32_t negativitySum = 0;
	for(size_t i = 0; i < 13; ++i)
	{
		studDetectValues[i] = frameImage[indexes[i]];
		if(studDetectValues[i] < 0)
		{
			negativitySum += studDetectValues[i];
		}
	}
	if(negativitySum < NEGATIVITY_SUM_THRESHOLD)
	{
		RecalibrationNeeded = true;
	}
	else
	{
		RecalibrationNeeded = false;
	}
}

static void CheckWakeButton()
{
    // get wakebuttonState from ldo register
    uint32_t ldoReg = GEN6_REG_READ(_SysController.LDO, A_SYS_LDO);
    bool newWakeButtonState = ((ldoReg & A_SYS_LDO__SHTD_REQ) != 0u);
    if (WakeButtonState != newWakeButtonState)
    {
        InactivityShutdown_NotifyActivity();
    }
    WakeButtonState = newWakeButtonState;
}

static void SetElectrodeLeds()
{
    // set electrode leds based on stud detect values
    for (size_t i = 0; i < sizeof(StudDetectValues) / sizeof(StudDetectValues[0]); ++i)
    {
        // Apply hysteresis to avoid LED chattering near threshold.
        const uint32_t ledMask = (1u << i);
        const bool wasOn = (ElectrodeLED_CurrentState & ledMask) != 0u;

        if (wasOn)
        {
            if (StudDetectValues[i] < (STUD_DETECT_THRESHOLD - STUD_DETECT_HYSTERESIS))
            {
                ElectrodeLED_CurrentState &= ~ledMask;
            }
        }
        else
        {
            if (StudDetectValues[i] > (STUD_DETECT_THRESHOLD + STUD_DETECT_HYSTERESIS))
            {
                ElectrodeLED_CurrentState |= ledMask;
            }
        }
    }
    if (RecalibrationNeeded)
    {
        ElectrodeLED_CurrentState |= (1u << 14); // turn on LIVE_WIRE_LED to show a calibration is needed
    }
    else
    {
        ElectrodeLED_CurrentState &= ~(1u << 14); // turn off LIVE_WIRE_LED to show a calibration is not needed
    }
    if (true)
    {
        ElectrodeLED_CurrentState |= (1u << 13); // turn on LOW_POWER_LED to show the system is active
    }
}

static void ProcessElectrodeButtons(Gen6_MeasurementResult_t *pResultsArray)
{
    uint32_t newButtonState = 0;
    for (size_t i = 0; i < sizeof(ElectrodeButtonConfigs) / sizeof(ElectrodeButtonConfigs[0]); ++i)
    {
        // process each electrode button config
        ElectrodeButtonConfig_t *btnConfig = &ElectrodeButtonConfigs[i];
        int16_t rawValue = pResultsArray[btnConfig->measIndex].result[btnConfig->resultIndex];
        if (rawValue > btnConfig->threshold)
        {
            // handle button press
            newButtonState |= (1 << i);
        }
    }
    if (newButtonState != ButtonState)
    {
        // handle button state change - only act on press events
        for (size_t i = 0; i < sizeof(ElectrodeButtonConfigs) / sizeof(ElectrodeButtonConfigs[0]); ++i)
        {
            bool wasPressed = (ButtonState & (1 << i)) != 0;
            bool isPressed = (newButtonState & (1 << i)) != 0;
            if (!wasPressed && isPressed)
            {
                InactivityShutdown_NotifyActivity();
                DEBUG_PRINTF("Button %d pressed\n", i);
                if (i == 0)
                {
                    // AS button: shutdown
                    DEBUG_PRINTF("Shutdown triggered by AS button\n");
                    ShutdownControl_Shutdown();
                }
                if (i == 1)
                {
                    // DS button: force calibration
                    CustomMeasTaskInfo.pGroupInfoArray[0].CalConfig |= GROUP_CALCONFIG_FORCECAL; // Force compensation
                    DEBUG_PRINTF("Force compensation triggered for Group 0\n");
                }
            }
        }
    }
    ButtonState = newButtonState;
}