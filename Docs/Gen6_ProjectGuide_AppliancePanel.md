# Gen6 Project Guide — Appliance Touch Panel

> **Reference project:** [`Projects_LongTermSupport/Gen6_AppliancePanel`](../Projects_LongTermSupport/Gen6_AppliancePanel)
> **Companion document:** [Gen6 Developer Guide](Gen6_Developer_Guide.md) — this guide assumes familiarity with the peripheral-level concepts (GPIO, PWM, I²C Host, self/mutual-capacitance, PowerManager) covered there and cross-references specific sections throughout.

This guide walks through **Gen6_AppliancePanel** end-to-end: what the product is, how its firmware is organized, why its measurement configuration is set up the way it is, and how it drives an external LED backlight and reports button/slider/proximity state. It is meant to be read by an engineer who wants to use this project as the starting point for a similar mains-powered, multi-button capacitive touch panel.

---

## Table of Contents

- [1. What This Project Is](#ap-1)
- [2. Hardware Reference: PCB 02-001225-00_RevA00](#ap-2)
- [3. Firmware File Map](#ap-3)
- [4. Startup Sequence (`main.c`)](#ap-4)
- [5. Measurement Configuration — Why It's Set Up This Way](#ap-5)
- [6. Application Logic Walkthrough (`AppLogic.c`)](#ap-6)
- [7. Detection Logic: Buttons, Slider, and Proximity](#ap-7)
- [8. LED Backlight Control via Cascaded PCA9532 I²C Drivers](#ap-8)
- [9. Idle Behavior and Power Posture (Mains-Powered, Not Battery)](#ap-9)
- [10. Host/HID Interface](#ap-10)
- [11. Build Configuration](#ap-11)
- [12. Adapting This Project for Your Own Product](#ap-12)

---

<a id="ap-1"></a>
## 1. What This Project Is

Gen6_AppliancePanel is a **mains/appliance-powered capacitive touch control panel**: 9 discrete buttons, a 7-point slider, and whole-panel hand-proximity detection, all driving LED feedback through two external I²C LED-driver ICs, with panel state also reported to a host controller. This is the reference to start from for an appliance interface (e.g. a stovetop, washer, or oven control panel) where users expect immediate, rich LED feedback and the device has no battery-life constraint.

**Behavior loop, at a glance** (from the user-story comment in [`AppLogic.h`](../Projects_LongTermSupport/Gen6_AppliancePanel/src/AppLogic.h#L17-L30)):

1. Pressing a button toggles its mapped LED on/off (or, for a group of 6 buttons, selects exactly one LED in that group — Section 7.2).
2. Hand proximity near the panel turns on status LEDs; removing the hand turns them off.
3. Touching the slider progressively illuminates LEDs from a start position up to the touch position.
4. The two buttons flanking the slider act as increment/decrement controls, with press-and-hold auto-repeat.
5. After 30 seconds without any button/slider/proximity activity, most LEDs turn off to save power on the LED driver rail; a heartbeat LED keeps blinking to show the panel is alive; hand proximity immediately restores the previous LED state.

**PCB:** 02-001225-00_RevA00 ([AppLogic.h](../Projects_LongTermSupport/Gen6_AppliancePanel/src/AppLogic.h#L4)).

---

<a id="ap-2"></a>
## 2. Hardware Reference: PCB 02-001225-00_RevA00

The physical LED layout, the LED-driver wiring, and the button/slider electrode-to-measurement mapping are all documented directly in the header comment of [`AppLogic.h`](../Projects_LongTermSupport/Gen6_AppliancePanel/src/AppLogic.h#L6-L16):

### Physical LED label layout (silkscreen)

```
|   B_LED13  |      B_LED14     |                                   |      LED18      |   B_LED17  |
|   B_LED12  |      B_LED11     |     B_LED9      |      LED20      |      LED19      |   B_LED15  |
|   B_LED10  | S_LED4  | S_LED3 | S_LED2 | S_LED1 | S_LED8 | S_LED7 | S_LED6 | S_LED5 |   B_LED16  |
```

### Schematic LED wiring (`<DeviceIndex_LedIndex>`)

```
|   D1_L04   |       D1_L05     |                                   |      D1_L09     |   D1_L08   |
|   D1_L03   |       D1_L02     |     D1_L00      |      D1_L11     |      D1_L10     |   D1_L06   |
|   D1_L01   | D0_L03  | D0_L02 | D0_L01 | D0_L00 | D0_L07 | D0_L06 | D0_L05 | D0_L04 |   D1_L07   |
```

Two PCA9532 devices (`D0` = 8-LED instance at I²C address `0x60`, `D1` = 12-LED instance at address `0x61` — Section 8) share LED duty across the panel: the row of 8 slider LEDs (`S_LED1`–`S_LED8`) is entirely on device 0, while the button-indicator LEDs (`B_LED9`–`B_LED17`) and status LEDs (`LED18`, `LED19`, `LED20`) are on device 1.

### Button/slider measurement-electrode positions

```
|                                                                                     |  M0_ADC08  |
|  M1_ADC07  |     M1_ADC09     |     M1_ADC11    |     M0_ADC02    |    M0_ADC04     |  M0_ADC11  |
|  M1_ADC05  |  M2_A10 |  M2_A12 |  M2_A14 |  M2_A15  |  M2_A01 |  M2_A03 |  M2_A06   |  M0_ADC13  |
```

`M<n>_ADC<k>` means "measurement index `n`, ADC channel `k`" — this is the direct key to the `measIndex`/`adcIndex` pairs in the `ledButtonControls[]` table (Section 6) and the `sliderAdcIndices[]` array (Section 7.2): the bottom row (`M2_*`) is the slider's 7 measurement points, and the top two rows (`M0_*`/`M1_*`) are the 9 discrete buttons, split across two self-capacitance measurements purely to stay within per-measurement electrode-count limits (Developer Guide [Section 11](Gen6_Developer_Guide.md#section-11)).

---

<a id="ap-3"></a>
## 3. Firmware File Map

| File | Role |
|---|---|
| [`main.c`](../Projects_LongTermSupport/Gen6_AppliancePanel/src/main.c) | Platform bring-up, one-time AFE warm-up measurement, main loop |
| [`AppLogic.c`](../Projects_LongTermSupport/Gen6_AppliancePanel/src/AppLogic.c) / `.h` | All application-specific behavior: button/slider/proximity detection, LED driver control, inactivity timeout |
| [`MeasurementConfigs.c`](../Projects_LongTermSupport/Gen6_AppliancePanel/src/MeasurementConfigs.c) | TouchTools3-generated measurement/group/noise configuration tables (regenerate from the `.tt3` project rather than hand-editing) |
| [`MeasurementConfigs_Load.c`](../Projects_LongTermSupport/Gen6_AppliancePanel/src/MeasurementConfigs_Load.c) / `.h` | Loads the generated tables into the running `CustomMeasTaskInfo_t` |
| [`CrqApi_CustomMeas.c`](../Projects_LongTermSupport/Gen6_AppliancePanel/src/CrqApi_CustomMeas.c) / `.h` | Small helper: decodes the firmware revision word into an SVN revision/dirty/branch struct |
| [`HidInfo.c`](../Projects_LongTermSupport/Gen6_AppliancePanel/src/HidInfo.c) / `.h` | HID report descriptor and feature-report handler table (Section 10) |
| [`ProjectConfig.c`](../Projects_LongTermSupport/Gen6_AppliancePanel/src/ProjectConfig.c) / `.h` | Board bring-up (GPIO/pin mux setup, I²C Host pin assignment for the LED drivers), I²C client address, power-transition callback |
| [`BL_header.c`](../Projects_LongTermSupport/Gen6_AppliancePanel/src/BL_header.c) | Bootloader-visible header block (I²C address, HID descriptor address) |
| `appliancePanel_1225_A00.tt3` | TouchTools3 project — the source of truth for `MeasurementConfigs.c` |

**Notably absent compared to Gen6_LevelSense:** no `MeasLog.c` and no `MultiSample_WaveformConfig.c` — this project uses TouchTools3's stock waveform selection (`Waveform = 0` throughout, Section 5.2) and does not compile on-device data logging (Section 11).

---

<a id="ap-4"></a>
## 4. Startup Sequence (`main.c`)

The sequence is nearly identical to Gen6_LevelSense's (Developer Guide [Section 2.7](Gen6_Developer_Guide.md#section-2-7)), with two notable differences: no `ShutdownControl_Init()` call (this project has no physical shutdown-pin feature), and no inactivity-shutdown timer init in `AppLogic_Init()` (Section 9 covers what replaces it):

```c
Interrupts_Setup();
Platform_Setup();
Watchdog_Start(210000);           // 210 ms — same watchdog period as Gen6_LevelSense
GPIOs_Setup();
GpioIsrManager_Init();
ExtAccess_PeripheralInterfaces_Init(...);
Timestamp_Init();
Power_Init();
Cirque_HostDataReadyApi->Init();
Cirque_HostDataReadyApi->SetMask((1<<0) | (1<<6) | (1<<8));
Config_Initialize(...);
hHID = InitHidAndReportHandlers(NULL);
DebugPrintf_Init(hHID);
FeedControl__Init(&GlobalConfig_RW.feedControl, I2C_FEED_INTERFACE, PS2_FEED_INTERFACE);

PowerManager_Init(200000, ...);
PowerManager_SuspendLowPowerUntil(0);

// One-time AFE warm-up measurement, same pattern as Gen6_LevelSense:
AfePwrMgmt_SetPower_Gen6(NULL, AfePwrMgmtStatus_Ready);
MeasEngine_Gen6_Init(CustomMeasTaskInfo.pMeasEngine, CustomMeasTaskInfo.pWFandFilterData);
StartMeasSet_Gen6(CustomMeasTaskInfo.pMeasEngine, CustomMeasTaskInfo.pMeasEngineSet);
while (GetMeasStatus_Gen6(CustomMeasTaskInfo.pMeasEngine) == MeasEngineStatus_Measuring) {}
AfePwrMgmt_SetPower_Gen6(NULL, AfePwrMgmtStatus_LowPower);

CustomMeasTaskInfo.hHID = hHID;
CustomMeas_Init(&CustomMeasTaskInfo);

UpsetRecovery_Init(&UpsetChecksumRegions);
if (!UpsetRecovery_IsKeyValid() || !UpsetRecovery_IsChecksumValid(UpsetRecovery_GenChecksum()))
{
    CustomMeasPersistedInfoInit(&CustomMeasTaskInfo);
    CustomMeas_Restore(&CustomMeasTaskInfo);
    UpsetRecovery_SetUpsetKey();
    UpsetRecovery_SetChecksum(UpsetRecovery_GenChecksum());
}

AppLogic_Init();
```

`UpsetRecovery_Init()`/checksum validation here protects the persisted CustomMeas configuration against corruption from a brownout or ESD event mid-write — standard practice for an appliance that stays powered indefinitely and isn't power-cycled by a user the way a battery device is.

**Main loop** ([`main.c`](../Projects_LongTermSupport/Gen6_AppliancePanel/src/main.c)) is identical in structure to Gen6_LevelSense's (Section 4 of that guide) — `CustomMeas_TaskProcess()`, `AppLogic_Process()`, `Config_ProcessCommands()`, `Watchdog_Kick()`, the deferred Host-Data-Ready handling under `HOST_DR_USE_DELAY`, then `PowerManager_Process()`.

---

<a id="ap-5"></a>
## 5. Measurement Configuration — Why It's Set Up This Way

As with Gen6_LevelSense, [`MeasurementConfigs.c`](../Projects_LongTermSupport/Gen6_AppliancePanel/src/MeasurementConfigs.c) is TouchTools3-generated output sitting on top of the raw AFE descriptor/vector API (Developer Guide [Section 9](Gen6_Developer_Guide.md#section-9)) — treat it as generated and make all changes in the `.tt3` project.

### 5.1 Global frame timing

```c
static CustomMeasGlobalInfo_t GlobalInfo = {
    .Enable = 1,
    .FrameMillisLSB = 0x0A, .FrameMillisMSB = 0x00,   // 10 ms frame period, same as Gen6_LevelSense
    .Persist = 0, .Restore = 0, .POR_Enable = 1,
    .LowPowerMode = 0,     // <-- disabled: this is the key firmware-level difference from Gen6_LevelSense
};
```

`LowPowerMode = 0` is the clearest evidence in the codebase that this is **not** a battery-optimized project: the CustomMeas engine always runs the full 10 ms cadence rather than stretching the frame period during idle. This is the correct choice for a mains-powered appliance panel, where consistent low-latency button response matters more than average power draw.

### 5.2 Four measurement groups, two sensing modes

Five `CustomMeasGroupInfo_t` entries exist, but only four measurement descriptors (`MeasInfoArray[0..3]`) are actually used by this project's electrode map:

| Group | Mode | Calibration | `FrameBetweenComps` | `NegativeThreshold` | `SpeedThreshold` | `ActivityThreshold` | `ActivityTimeout` | Used by |
|---|---|---|---:|---:|---:|---:|---:|---|
| 0 | `Self_V2V` | Background (`0x81`) | 750 | -100 | 300 | 1500 | 150 ms | Buttons, measurement 0 |
| 1 | `Self_V2V` | Background (`0x81`) | 750 | -75 | 300 | 600 | 150 ms | Buttons, measurement 1 |
| 2 | `Self_V2V` | Background (`0x81`) | 500 | -75 | 200 | 700 | 250 ms | Slider, measurement 2 |
| 3 | `Mutual` | SnapShot (`0x80`) | 750 | -75 | 300 | 600 | 150 ms | Proximity, measurement 3 |
| 4 | `Mutual` | SnapShot (`0x80`) | 750 | -75 | 300 | 600 | 150 ms | Defined but not referenced by any `measIndex` in `AppLogic.c` — **`[NEEDS ENGINEERING REVIEW]`**: confirm with the TouchTools3 project/electrical team whether Group 4 is reserved for a populated-but-unused electrode or is simply leftover from an earlier revision before reusing this table as a template |

**Why self-capacitance for buttons/slider but mutual-capacitance for proximity:** self-capacitance gives a strong, direct signal for a finger making contact with a small discrete electrode (buttons, slider segments) and is what Gen6_LevelSense also uses for its stud-detect electrodes (see that guide, Section 8.2). Mutual-capacitance, by contrast, is better suited to sensing a hand's presence over a *broad* area without one specific contact point — exactly proximity/wave detection — which is why Groups 3 and 4 switch modes (Developer Guide [Section 8.2](Gen6_Developer_Guide.md#section-8-2)).

**Why Group 2 (slider) differs from Groups 0/1 (buttons):** shorter `FrameBetweenComps` (500 vs. 750 frames) and tighter `SpeedThreshold`/`ActivityThreshold` (200/700 vs. 300/600) make the slider's baseline compensation react faster and with a lower activity bar than the buttons — consistent with a slider needing to track a continuously moving finger rather than a discrete press/release event.

### 5.3 Measurement descriptors

```c
{ // Measurement 0 — buttons (first half)
    .Control = 0x80,
    .Gain = 4, .GlobalOffset = 0xB0,   // -48
    .ChannelOffsetMultiplier = 1,
    .ToggleFrequency = 0, .ApertureLength = 39, .Waveform = 0,
    .ADCChannelMaskLSB = 0x14, .ADCChannelMaskMSB = 0x29,
},
{ // Measurement 1 — buttons (second half)
    .Control = 0x80,
    .Gain = 4, .GlobalOffset = 0xB0,
    .ChannelOffsetMultiplier = 1,
    .ToggleFrequency = 0, .ApertureLength = 39, .Waveform = 0,
    .ADCChannelMaskLSB = 0xA0, .ADCChannelMaskMSB = 0x0A,
},
{ // Measurement 2 — slider (7 points)
    .Control = 0x81,                   // persistent calibration
    .Gain = 3, .GlobalOffset = 0xB4,   // -52
    .ChannelOffsetMultiplier = 1,
    .ToggleFrequency = 0, .ApertureLength = 39, .Waveform = 0,
    .ADCChannelMaskLSB = 0x4A, .ADCChannelMaskMSB = 0xD4,
},
{ // Measurement 3 — proximity (mutual-cap, all electrodes)
    .Control = 0x82,
    .Gain = 9, .GlobalOffset = 0xB7,   // -55
    .ChannelOffsetMultiplier = 1,
    .ToggleFrequency = 0, .ApertureLength = 39, .Waveform = 0,
    .ADCChannelMaskLSB = 0xFE, /* ... */
},
```

| Parameter | Buttons (Gain 4) | Slider (Gain 3) | Proximity (Gain 9) | Why the difference |
|---|---|---|---|---|
| Gain | 4 | 3 | 9 | Proximity needs the most amplification because a hand hovering near (not touching) the panel produces a much weaker mutual-cap signal than a finger directly on a button/slider electrode; the slider uses slightly *less* gain than the buttons, trading some sensitivity for a cleaner/faster-settling reading appropriate for continuous position tracking. |
| `GlobalOffset` | -48 | -52 | -55 | Each measurement's offset is tuned to re-center that specific signal chain's baseline given its own gain setting — these are not arbitrary; regenerate them from TouchTools3 if you change gain. |
| `ApertureLength` | 39 | 39 | 39 | Same standard acquisition window across all four measurements — this project doesn't vary aperture length by measurement type. |
| `Waveform` | 0 | 0 | 0 | Uses TouchTools3's stock waveform (unlike Gen6_LevelSense's hand-authored `Waveform = 2`) — no custom Miscellaneous Vector table is needed here. |

`Control` values (`0x80`/`0x81`/`0x82`) select the per-measurement calibration/averaging behavior baked into the CustomMeas layer; the proximity measurement's `0x82` corresponds to multi-frame averaging appropriate for a broad, slower-changing signal, while the buttons' `0x80` is the simplest per-frame mode suited to fast discrete press/release detection. **`[NEEDS ENGINEERING REVIEW]`**: the exact bit-level meaning of the `Control` byte isn't broken out in this project's source comments — confirm against `Includes/CustomMeas_Gen6.h`'s `CustomMeasInfo_t.Control` documentation or the TouchTools3 UI before changing these values by hand.

---

<a id="ap-6"></a>
## 6. Application Logic Walkthrough (`AppLogic.c`)

Like Gen6_LevelSense, this is a **reactive/polling design** driven by the same three entry points:

| Function | Called from | Purpose |
|---|---|---|
| `AppLogic_Init()` | `main()`, once | Loads generated config, initializes both PCA9532 LED-driver handles, sets initial LED states, seeds button 8's LED state |
| `AppLogic_FrameCallback()` | `CustomMeas_TaskProcess()`, once per completed 10 ms frame | Runs button, slider, and proximity detection in sequence |
| `AppLogic_Process()` | Main loop, every iteration | 1 Hz heartbeat LED toggle; checks the 30-second inactivity timeout |

```c
void AppLogic_FrameCallback(CustomMeasTaskInfo_t* pCustomMeasTaskInfo)
{
    CheckSensorButtons(pCustomMeasTaskInfo->pResultsArray);
    UpdateSliderState(pCustomMeasTaskInfo->pResultsArray);
    CheckForPresence(pCustomMeasTaskInfo->pResultsArray);
}
```

All three detection paths run **every frame** (every 10 ms) — there's no round-robin or priority ordering; buttons, slider, and proximity are independent and don't interact except through the shared `lastActivityTimestamp` (Section 9).

### 6.1 The button table

Nine buttons are described entirely by one data table, `ledButtonControls[NUM_BUTTONS]`:

```c
typedef struct LedButtonControl_t {
    uint8_t measIndex;    // which of the 4 measurements (0-3)
    uint8_t adcIndex;     // which ADC channel (0-15) within that measurement
    ledAddr_t ledAddr;    // {deviceIndex, ledIndex} - which PCA9532 LED to drive
    bool isPressed;
    bool ledIsOn;
} LedButtonControl_t;

LedButtonControl_t ledButtonControls[NUM_BUTTONS] = {
    {0, 13, {LED_PCA9532_INSTANCE_2,  7}, false, false}, // BTTN_1 (slider increment)
    {1,  5, {LED_PCA9532_INSTANCE_2,  1}, false, false}, // BTTN_2 (slider decrement)
    {0, 11, {LED_PCA9532_INSTANCE_2,  6}, false, false}, // BTTN_3 (radio group)
    {0,  4, {LED_PCA9532_INSTANCE_2, 10}, false, false}, // BTTN_4 (radio group)
    {0,  2, {LED_PCA9532_INSTANCE_2, 11}, false, false}, // BTTN_5 (radio group)
    {1, 11, {LED_PCA9532_INSTANCE_2,  0}, false, false}, // BTTN_6 (radio group)
    {1,  9, {LED_PCA9532_INSTANCE_2,  2}, false, false}, // BTTN_7 (radio group)
    {1,  7, {LED_PCA9532_INSTANCE_2,  3}, false, true }, // BTTN_8 (radio group, starts ON — see AppLogic_Init())
    {0,  8, {LED_PCA9532_INSTANCE_2,  8}, false, false}, // BTTN_9 (simple toggle)
};
#define NUM_RADIO_GROUP_BUTTONS 6
ButtonIndex_t radioGroupButtons[NUM_RADIO_GROUP_BUTTONS] = {BTTN_3, BTTN_4, BTTN_5, BTTN_6, BTTN_7, BTTN_8};
```

This single table is the key extension point: **adding a 10th button to this panel is a one-line addition to `ledButtonControls[]`** plus a `case` in `ProcessButtonState()`'s switch — no other code needs to change. This data-driven structure is the single most reusable pattern in this project (see Section 12).

`AppLogic_Init()` deliberately seeds `BTTN_8` as pressed/LED-on before the first real frame (`ledButtonControls[BTTN_8].isPressed = true;` followed by a synthetic `ProcessButtonState()` call) — since BTTN_8 is part of the radio group, this establishes a valid "exactly one radio LED lit" default state at power-up rather than leaving the panel with no mode selected.

### 6.2 Reading and thresholding button state

```c
#define BUTTON_THRESHOLD 2000

static void CheckSensorButtons(Gen6_MeasurementResult_t *pResultsArray)
{
    for (size_t i = 0; i < NUM_BUTTONS; ++i)
    {
        LedButtonControl_t *buttonControl = &ledButtonControls[i];
        bool previousState = buttonControl->isPressed;
        bool currentState = (pResultsArray[buttonControl->measIndex].result[buttonControl->adcIndex] > BUTTON_THRESHOLD);
        buttonControl->isPressed = currentState;
        ProcessButtonState((ButtonIndex_t)i, currentState, previousState);
    }
}
```

A single fixed threshold (2000 counts) applies to every button — the in-code comment notes "if the sensitivity isn't uniform, we can add this to the button struct," i.e. per-button thresholds are an intentional, documented future extension point rather than an oversight, useful if your electrode sizes/shapes vary across the panel.

### 6.3 Three button behaviors, dispatched by index

```c
static void ProcessButtonState(ButtonIndex_t buttonIndex, bool currentState, bool previousState)
{
    switch (buttonIndex)
    {
        case BTTN_1: case BTTN_2:
            IncDecSliderButtonHandler(buttonIndex, currentState, previousState);
            break;
        case BTTN_3: case BTTN_4: case BTTN_5: case BTTN_6: case BTTN_7: case BTTN_8:
            RadioButtonPressedHandler(buttonIndex, currentState, previousState);
            break;
        case BTTN_9:
            SimpleButtonPressedHandler(buttonControl, currentState, previousState);
            break;
    }
}
```

**Simple toggle (BTTN_9):** flips its own LED on press.

**Radio group (BTTN_3–8):** on press, iterates all 6 group members and sets each one's LED on only if it's the pressed button:

```c
static void RadioButtonPressedHandler(ButtonIndex_t buttonIndex, bool currentState, bool previousState)
{
    if (currentState && !previousState)
    {
        for (size_t i = 0; i < NUM_RADIO_GROUP_BUTTONS; ++i)
        {
            LedButtonControl_t *otherButton = &ledButtonControls[radioGroupButtons[i]];
            SetButtonLed(otherButton, otherButton == &ledButtonControls[buttonIndex]);
        }
    }
}
```

**Increment/decrement (BTTN_1/BTTN_2):** press-and-hold auto-repeat at a fixed 500 ms interval, tracked per-button:

```c
static void IncDecSliderButtonHandler(ButtonIndex_t buttonIndex, bool currentState, bool previousState)
{
    static uint32_t lastRepeatTimestamp[2] = {0, 0};
    uint32_t currentTimestamp = Cirque_GetTimestampUs();
    SetButtonLed(&ledButtonControls[buttonIndex], currentState);   // LED mirrors physical press state directly

    if (currentState && !previousState)                            // press
    {
        IncDecSlider(buttonIndex);
        lastRepeatTimestamp[buttonIndex] = currentTimestamp;
    }
    else if (currentState && previousState)                        // held
    {
        if (currentTimestamp - lastRepeatTimestamp[buttonIndex] >= 500000)   // 500 ms
        {
            lastRepeatTimestamp[buttonIndex] = currentTimestamp;
            IncDecSlider(buttonIndex);
        }
    }
    else if (!currentState && previousState)                       // release
    {
        lastRepeatTimestamp[buttonIndex] = 0;
    }
}
```

Note this button's own LED tracks the raw physical press state (lit while held, off when released) rather than a toggled/latched state — a different LED semantic from both the simple-toggle and radio-group buttons, which is worth calling out explicitly if you're modifying button behaviors, since `SetButtonLed()` itself is generic and doesn't enforce any particular semantic.

---

<a id="ap-7"></a>
## 7. Detection Logic: Buttons, Slider, and Proximity

### 7.1 Buttons — see Section 6.2 (single fixed threshold, 2000 counts, no hysteresis)

Unlike Gen6_LevelSense's stud detection (which uses hysteresis, Section 7 of that guide), buttons here use a single threshold with no separate on/off band — appropriate because a button's self-cap signal swings much further above/below 2000 when touched/released than a proximity-through-drywall signal does, so chatter at the threshold is less of a practical concern. If you observe button chatter when porting this design to a different electrode size, consider adding hysteresis following the Gen6_LevelSense pattern.

### 7.2 Slider — weighted-centroid position estimate

```c
#define SLIDER_THRESHOLD 200
#define NUM_SLIDER_POINTS 7
#define SLIDER_POSITION_FP_BITS 8              // Q8 fixed-point
static const uint8_t sliderMeasIndex = 2;
static const uint8_t sliderAdcIndices[NUM_SLIDER_POINTS] = {10, 12, 14, 15, 1, 3, 6};

static void UpdateSliderState(Gen6_MeasurementResult_t *pResultsArray)
{
    int16_t sliderValues[NUM_SLIDER_POINTS];
    for (size_t i = 0; i < NUM_SLIDER_POINTS; ++i)
    {
        sliderValues[i] = pResultsArray[sliderMeasIndex].result[sliderAdcIndices[i]];
        if (sliderValues[i] < SLIDER_THRESHOLD) { sliderValues[i] = 0; }   // reject noise below threshold
    }

    int32_t weightedSum = 0, totalWeight = 0;
    for (size_t i = 0; i < NUM_SLIDER_POINTS; ++i)
    {
        weightedSum += sliderValues[i] * (int32_t)i;   // weight = point index (0..6)
        totalWeight += sliderValues[i];
    }

    int32_t sliderPosition_Q8 = -1;    // -1 = no valid touch
    if (totalWeight > 0)
    {
        int32_t weightedSumScaled = weightedSum << SLIDER_POSITION_FP_BITS;
        sliderPosition_Q8 = (weightedSumScaled + (totalWeight / 2)) / totalWeight;   // rounded divide
    }
    SetSliderToPosition(sliderPosition_Q8);
}
```

This is a **weighted-centroid / "center of mass"** position estimate: each of the 7 slider electrodes contributes its signal strength as a weight on its own index (0–6), and the result is the weight-averaged index, computed in Q8 fixed-point for sub-electrode resolution. Values below `SLIDER_THRESHOLD` (200) are zeroed first so a barely-coupled neighboring electrode doesn't pull the centroid toward it — this is the standard technique for turning a handful of discrete self-cap electrodes into a smooth analog slider position, and is directly reusable for any linear (or, with a 2D weight scheme, planar) slider design.

`SetSliderToPosition()` then rescales the Q8 slider-point-index position into an 8-LED position (`NUM_SLIDER_LEDS = 8` vs. `NUM_SLIDER_POINTS = 7`) and only updates the LEDs when the rounded position actually changes, to avoid redundant I²C writes to the LED driver every 10 ms frame.

### 7.3 Proximity — top-8-of-16 aggregation with a low-pass filter

```c
#define PRESENCE_THRESHOLD 800

static int32_t CalculatePresenceValue(Gen6_MeasurementResult_t *pResultsArray)
{
    uint8_t presenceMeasIndex = 3;                 // the mutual-cap measurement
    int32_t temp[16];
    for (size_t i = 0; i < 16; ++i) { temp[i] = pResultsArray[presenceMeasIndex].result[i]; }

    // descending sort
    for (size_t i = 0; i < 16 - 1; ++i)
        for (size_t j = i + 1; j < 16; ++j)
            if (temp[j] > temp[i]) { int32_t t = temp[i]; temp[i] = temp[j]; temp[j] = t; }

    int32_t sum = 0;
    for (size_t i = 0; i < 8; ++i) { sum += temp[i]; }   // sum only the 8 strongest channels
    return sum;
}

static void CheckForPresence(Gen6_MeasurementResult_t *pResultsArray)
{
    int32_t presenceValue = CalculatePresenceValue(pResultsArray);

    static int32_t filteredPresenceValue = 0;
    filteredPresenceValue = (filteredPresenceValue * 7 + presenceValue) / 8;   // IIR low-pass, ~1/8 weight on new sample
    presenceValue = filteredPresenceValue;

    static bool lastPresenceDetected = false;
    bool presenceDetected = (presenceValue > PRESENCE_THRESHOLD);
    if (presenceDetected != lastPresenceDetected)
    {
        lastPresenceDetected = presenceDetected;
        SetStatusLed(STATUS_LED_PRESENCE, presenceDetected);
    }
    if (presenceDetected)
    {
        lastActivityTimestamp = Cirque_GetTimestampUs();
        if (ledsTurnedOffDueToInactivity) { /* restore all LEDs — see Section 9 */ }
    }
}
```

**Why sum only the top 8 of 16 channels:** a hand near the panel couples more strongly to whichever mutual-cap electrodes are physically closest to it; summing *all 16* would dilute a localized hand-presence signal with 8+ channels of near-zero, unaffected background, while summing only the strongest 8 keeps the metric responsive regardless of exactly where over the panel the hand is. The `7/8` IIR low-pass filter (equivalent to a single-pole filter with a time constant of roughly 8 frames, ~80 ms at the 10 ms frame rate) then smooths out frame-to-frame noise before the threshold comparison, avoiding presence-LED flicker without needing an explicit hysteresis band. This top-N-of-M aggregation plus IIR smoothing pattern is directly reusable for any "detect a hand somewhere over a broad mutual-cap area" feature.

---

<a id="ap-8"></a>
## 8. LED Backlight Control via Cascaded PCA9532 I²C Drivers

Unlike Gen6_LevelSense (which drives LEDs directly off electrode/GPIO pins, Developer Guide [Section 3.9](Gen6_Developer_Guide.md#section-3-9)), this project offloads all LED driving to **two cascaded Philips/NXP PCA9532 16-bit I²C LED dimmer ICs**, freeing up GPIO/electrode pins and giving independent PWM dimming per LED bank.

```c
#define LED_PCA9532_RST_ICIO 9

static const LedControl_PCA9532_Config_t ledConfig[LED_PCA9532_MAX_INSTANCES] = {
    { .i2cAddress = 0x60, .ledCount = 8,  .pwmBitmask = 0x0000,   .hasResetPin = true, .resetIcio = LED_PCA9532_RST_ICIO, .pulseResetOnInit = true  },
    { .i2cAddress = 0x61, .ledCount = 12, .pwmBitmask = 1 << 4,   .hasResetPin = true, .resetIcio = LED_PCA9532_RST_ICIO, .pulseResetOnInit = false },
};
```

- **Shared reset line** (GPIO/ICIO 9): both devices are wired to the same physical reset pin; only the first instance pulses it during init (`pulseResetOnInit = true`) — pulsing it twice would be redundant and briefly re-glitch the second device's already-initialized state.
- **Device 0** (`0x60`, 8 LEDs, no PWM channels used — `pwmBitmask = 0`) drives the slider LEDs.
- **Device 1** (`0x61`, 12 LEDs, LED 4 is PWM-capable — `pwmBitmask = 1 << 4`) drives the button-indicator and status LEDs; LED 4 specifically is wired to the heartbeat indicator so it can fade smoothly (Section 9) rather than hard-blink.

This requires the Gen6's I²C **Host** (master) peripheral, configured via `ProjectConfig.h`:

```c
#define I2C_MASTER_HW 1
#define I2C_MASTER_SDA_ICIO 0
#define I2C_MASTER_SCL_ICIO 1
```

— see Developer Guide [Section 7](Gen6_Developer_Guide.md#section-7) for the general I²C Host peripheral, and note this project uses I²C Host to talk to the LED drivers *while simultaneously* using I²C Client mode (Section 10) to talk to the appliance's main host controller — the Gen6 supports both roles concurrently on separate pin sets.

**LED update functions**, all going through a common `LED_PCA9532_SetTransitionHandle()`/`LED_PCA9532_SetTransitionWithMaskHandle()` API that accepts a transition duration in microseconds (0 = immediate step, non-zero = a hardware/driver-timed fade):

| Function | Used for | Transition |
|---|---|---|
| `SetButtonLed()` | Any individual button LED | Immediate (0 µs) |
| `SetSliderLedsToPosition()` | All 8 slider LEDs, driven up to the current position | Immediate (0 µs) |
| `SetStatusLedPWM()` | Heartbeat/presence/power-active status LEDs | Caller-specified (heartbeat uses 750 ms — Section 9) |

---

<a id="ap-9"></a>
## 9. Idle Behavior and Power Posture (Mains-Powered, Not Battery)

This project has **no deep-sleep, no CustomMeas `LowPowerMode`, and no `SHTD_FEATURE_ENABLE`** — all consistent with an appliance panel that draws power from the appliance's own mains-derived supply rather than a battery. The only "power-adjacent" behavior is dimming LEDs (which reduces LED-driver rail current, not Gen6 MCU current) after a period of no interaction:

```c
#define INACTIVITY_TIMEOUT_US 15000000   // Note: variable name says 30 seconds in the comment; 15,000,000 us = 15 seconds -- see caution below
```

**`[NEEDS ENGINEERING REVIEW]`**: the in-code comment on this constant reads `// 30 seconds`, but `15000000` microseconds is actually **15 seconds**. This is a real discrepancy between the comment and the value as currently committed — confirm with the firmware owner which is intended (the comment, matching the user-story text in `AppLogic.h`, or the literal value) before relying on either number, and correct whichever one is wrong if you fork this project.

```c
void AppLogic_Process(void)
{
    // 1 Hz heartbeat, 750 ms PWM fade
    if (currentTimestamp - lastDebugTimestamp >= 1000000)
    {
        lastDebugTimestamp = currentTimestamp;
        statusLed1State = !statusLed1State;
        SetStatusLedPWM(STATUS_LED_HEARTBEAT, statusLed1State, 750000);
    }

    // Inactivity dim-down
    if (currentTimestamp - lastActivityTimestamp >= INACTIVITY_TIMEOUT_US && !ledsTurnedOffDueToInactivity)
    {
        LED_PCA9532_SetTransitionWithMaskHandle(ledHandles[0], /* mask covering all 8 LEDs */ 0xFF, 0, 0);
        LED_PCA9532_SetTransitionWithMaskHandle(ledHandles[1], 0xFFFF & ~(1 << 4), 0, 0);   // spare LED 4 = heartbeat
        ledsTurnedOffDueToInactivity = true;
    }
}
```

`lastActivityTimestamp` is updated only from `CheckForPresence()` (Section 7.3) when proximity is currently detected — **not** from button presses or slider touches directly. In practice this still works because touching a button or the slider virtually always also registers as proximity on the broad mutual-cap measurement, but it means the inactivity timer is technically driven by the proximity signal, not button/slider activity directly. **`[NEEDS ENGINEERING REVIEW]`** if you rely on this: confirm proximity detection reliably covers every button/slider touch on your specific electrode layout before assuming the inactivity timer will never fire while a user is actively pressing buttons.

When proximity returns after an inactivity dim-down, `CheckForPresence()` restores every button LED to its last known `ledIsOn` state, the slider LEDs to `SliderLedState`, and turns `STATUS_LED_POWER_ACTIVE` back on — i.e. the dim-down is non-destructive to logical state, only to the physical LED output.

**Comparison with Gen6_LevelSense:** where Gen6_LevelSense stacks four independent power-saving layers because every µA matters on a battery (that guide's Section 8), this project has exactly one idle behavior (LED dimming) because the MCU itself never needs to sleep — the appliance's power budget is not a firmware concern here.

---

<a id="ap-10"></a>
## 10. Host/HID Interface

Structurally identical to Gen6_LevelSense's HID setup (see that guide's Section 10) — `HidInfo.c` concatenates `HID_REPORTS_FW_UPDATE` and `HID_REPORTS_CUSTOMMEAS` into one report descriptor, with the same three feature-report handlers (`HidHandler_ExtendedAccess`, `HidHandler_ExtendedAccessRaw`, `HidHandler_FwUpdate`) providing the generic ExtAccess configuration/debug/measurement/peripheral surface.

**Transport:** HID over I²C, client address `0x2C`, HID descriptor register `0x0020` (`ProjectConfig.h`, mirrored into `BL_header.c` for the ROM bootloader):

```c
#define DEFAULT_I2C_ADDRESS 0x2C
#define DEFAULT_I2C_HID_DESCRIPTOR_ADDRESS 0x0020
#define DEFAULT_I2C_FWUPDATE_REPORT_ID HID_Rep_ID_FWUpdate
```

This is the same address/descriptor scheme as Gen6_LevelSense, which is expected — both projects report to a host over the same standard HID-over-I²C register map (`Includes/HidOverI2c.h`: `HID_ADDR_REPORT_DESCRIPTOR_REGISTER = 0x0002`, `HID_ADDR_INPUT_REGISTER = 0x0003`, `HID_ADDR_OUTPUT_REGISTER = 0x0004`, `HID_ADDR_COMMAND_REGISTER = 0x0005`, `HID_ADDR_DATA_REGISTER = 0x0006`). The appliance's main host controller reads button/slider/proximity state the same way any HID-over-I²C host would, via the standard input report, layered on top of the vendor-defined `HID_REPORTS_CUSTOMMEAS` payload that streams raw measurement results.

**Important distinction from Gen6_LevelSense:** this project's Gen6 is simultaneously an I²C **Client** (to the appliance's host controller, address `0x2C`) and an I²C **Host** (to the two PCA9532 LED drivers, addresses `0x60`/`0x61`) — see Section 8. Confirm your I²C pin/pad assignment doesn't collide between the two roles if you add a third I²C role to a similar design (Developer Guide [Section 7.2](Gen6_Developer_Guide.md#section-7-2) and Appendix B for pin mux constraints).

---

<a id="ap-11"></a>
## 11. Build Configuration

Key defines from [`build-config.ps1`](../Projects_LongTermSupport/Gen6_AppliancePanel/build-config.ps1):

| Define | Value | Notes |
|---|---|---|
| `MEAS_LOG_ENABLE` | `0` | **Required** — `Includes/MeasLog.h` defaults this to `1` when undefined, which would pull in an `extern MeasLog_LogCustomMeasFrame()` reference that this project cannot satisfy since it does not compile `MeasLog.c`. Setting this to `0` is not optional; omitting it breaks the link with an undefined-reference error (see repo build notes). |
| `DELAY_CALLBACK` | `1` | Enables deferred/queued callback support used by the I²C Host driver talking to the PCA9532s |
| `AFE_GEN6_VER` | `102` | Same AFE hardware revision as Gen6_LevelSense |
| `ANYMEAS_AFE_TYPE` | `4` | Same AFE type selector as Gen6_LevelSense |
| `I2C_FAST_MODE_PLUS` | `1` | I²C Fast-Mode Plus on the Client interface |
| `HOST_DR_USE_DELAY` | `1` | Same Host-Data-Ready deferral pattern as Gen6_LevelSense (Section 4) |

Identity fields: `VendorId = 0x0488`, `ProductId = 0x1015`, `VersionId = 0x0000`, `PcbId = 0x00` — identical values to Gen6_LevelSense in the current tree; **update `ProductId`/`VersionId` for your own fork** so a host application can distinguish which reference firmware (or your derived product) it's talking to.

**Absent compared to Gen6_LevelSense:** `MEAS_LOG_ENABLE=1`, `ELECTRODE_LED_ENABLED`, `SHTD_FEATURE_ENABLE` — all omitted because this project doesn't use flash data-logging, electrode-pin LED driving, or a physical shutdown pin (Sections 8 and 9 above cover what replaces electrode LEDs and shutdown here).

---

<a id="ap-12"></a>
## 12. Adapting This Project for Your Own Product

A checklist for engineers starting a new mains-powered multi-button/slider capacitive touch panel from this reference:

1. **Extend `ledButtonControls[]`, not the frame-callback logic** (Section 6.1) — adding, removing, or remapping a button is a data-table change plus one `switch` case; keep new button types in `ProcessButtonState()` rather than special-casing inside `CheckSensorButtons()`.
2. **Split large button counts across multiple self-cap measurements** the way this project splits 9 buttons across Measurements 0 and 1 (Section 5.2) if you exceed one measurement's electrode-count limit (Developer Guide [Section 11](Gen6_Developer_Guide.md#section-11)).
3. **Use mutual-capacitance for broad proximity, self-capacitance for discrete contact points** (Section 5.2) — don't try to get proximity detection out of the same self-cap measurement you use for button presses.
4. **Copy the weighted-centroid slider algorithm verbatim** (Section 7.2) for any linear slider — it's a compact, well-tested pattern requiring only a per-point noise threshold and Q8 fixed-point math.
5. **Copy the top-N-of-M + IIR-filter proximity pattern** (Section 7.3) for any "detect a hand somewhere over an area" feature — tune `N` (currently 8 of 16) to roughly match how many electrodes a hand-sized object typically couples to on your panel.
6. **If your product is battery-powered instead of mains-powered**, do *not* start from this project's power posture — start from [Gen6_LevelSense](Gen6_ProjectGuide_LevelSense.md) instead and back-port only the button/slider/LED-driver patterns you need, adding `LowPowerMode = 1`, `PowerManager` sleep tuning, and an inactivity-driven MCU sleep (not just LED dim) on top.
7. **Fix or confirm the `INACTIVITY_TIMEOUT_US` comment-vs-value discrepancy** (Section 9) before shipping a fork of this project — don't assume the current 15-second literal value is intentional just because it compiles.
8. **Set `MEAS_LOG_ENABLE=0` explicitly** if you don't plan to compile `MeasLog.c` (Section 11) — this is a hard build requirement, not a style preference.

For anything not covered here — raw AFE register behavior, GPIO/PWM/UART/I²C peripheral setup, interrupts, or the Dev Spec section numbers backing these claims — see the [Gen6 Developer Guide](Gen6_Developer_Guide.md), particularly Sections 7 (I²C Host), 8–11 (capacitive sensing), and 4 (PWM, for LED dimming concepts if you move backlight control on-chip instead of through PCA9532s).
