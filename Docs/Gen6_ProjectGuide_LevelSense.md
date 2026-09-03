# Gen6 Project Guide — Level & Proximity Sensing

> **Reference project:** [`Projects_LongTermSupport/Gen6_LevelSense`](../Projects_LongTermSupport/Gen6_LevelSense)
> **Companion document:** [Gen6 Developer Guide](Gen6_Developer_Guide.md) — this guide assumes familiarity with the peripheral-level concepts (GPIO, AFE, self-capacitance, PowerManager, MeasLog) covered there and cross-references specific sections throughout.

This guide walks through **Gen6_LevelSense** end-to-end: what the product is, how its firmware is organized, why its measurement configuration is set up the way it is, and how its application logic turns raw AFE results into LED feedback. It is meant to be read by an engineer who wants to use this project as the starting point for a similar battery-powered, self-capacitive proximity/level-sensing product.

---

## Table of Contents

- [1. What This Project Is](#ls-1)
- [2. Hardware Reference: PCB 02-001338-00_RevA00](#ls-2)
- [3. Firmware File Map](#ls-3)
- [4. Startup Sequence (`main.c`)](#ls-4)
- [5. Measurement Configuration — Why It's Set Up This Way](#ls-5)
- [6. Application Logic Walkthrough (`AppLogic.c`)](#ls-6)
- [7. Detection Logic: From Raw Counts to a Stud/Level Decision](#ls-7)
- [8. Power Management for a Battery Product](#ls-8)
- [9. MeasLog: Field Data Capture](#ls-9)
- [10. Host/HID Interface](#ls-10)
- [11. Build Configuration](#ls-11)
- [12. Adapting This Project for Your Own Product](#ls-12)

---

<a id="ls-1"></a>
## 1. What This Project Is

Gen6_LevelSense is a **battery-powered capacitive proximity sensor** — the reference firmware is written for a **stud/wood-frame finder** (a handheld device that detects studs behind a wall so a user knows where it's safe to drill or mount something), but the same self-capacitance-behind-a-dielectric architecture applies directly to liquid-level sensing (detecting fluid behind a tank wall) — hence "Level & Proximity Sensing." Everything described in this guide (electrode layout style, gain/offset choices, baseline compensation, hysteresis, power management) is a direct template for either application.

**Behavior loop, at a glance:**

1. User presses the wake button → device powers on (Section 8).
2. Firmware continuously runs 10 ms self-capacitance measurement frames across 26 sensing electrodes arranged in three zones (left/center/right).
3. Each frame's results are converted into 13 "stud detect" values, which drive 16 LEDs through a hysteresis filter (Section 7).
4. Two physical buttons let the user force a recalibration or start a field-debug data capture (Section 6).
5. After 45 seconds without user activity, the device automatically shuts down to conserve battery (Section 8).

**PCB:** 02-001338-00_RevA00 ([AppLogic.h](../Projects_LongTermSupport/Gen6_LevelSense/src/AppLogic.h#L6)). A second `.tt3` TouchTools3 project file, `LevelSense_001338_RevA00_BatteryPowerSignalOptimization.tt3`, exists alongside the primary `LevelSense_001338_RevA00.tt3` in the project root — use the primary file as your starting point when re-tuning measurements in TouchTools3 (Section 2.4/2.8 of the Developer Guide), and diff against the "BatteryPowerSignalOptimization" variant if you need to see what was changed to reduce power draw.

---

<a id="ls-2"></a>
## 2. Hardware Reference: PCB 02-001338-00_RevA00

The electrode map is documented directly in the header comment of [`AppLogic.h`](../Projects_LongTermSupport/Gen6_LevelSense/src/AppLogic.h#L26-L69). Reproduced here because it's the key to understanding every other section of this guide:

### Sensing electrodes (self-capacitance, paired electrode + driven shield)

| Electrode | Role | Electrode | Role |
|---|---|---|---|
| E0 | `MUTUAL_CAP_TX` (unused in self-cap mode) | | |
| E1 | `ELECTRODE_LEFT_6` | E2 | `DRIVEN_SHIELD_LEFT_6` |
| E3 | `ELECTRODE_LEFT_5` | E4 | `DRIVEN_SHIELD_LEFT_5` |
| E5 | `ELECTRODE_LEFT_4` | E6 | `DRIVEN_SHIELD_LEFT_4` |
| E7 | `ELECTRODE_LEFT_3` | E8 | `DRIVEN_SHIELD_LEFT_3` |
| E9 | `ELECTRODE_LEFT_2` | E10 | `DRIVEN_SHIELD_LEFT_2` |
| E11 | `ELECTRODE_LEFT_1` | E12 | `DRIVEN_SHIELD_LEFT_1` |
| E13 | `ELECTRODE_CENTER` | E14 | `DRIVEN_SHIELD_CENTER` |
| E15 | `ELECTRODE_RIGHT_1` | E16 | `DRIVEN_SHIELD_RIGHT_1` |
| E17 | `ELECTRODE_RIGHT_2` | E18 | `DRIVEN_SHIELD_RIGHT_2` |
| E19 | `ELECTRODE_RIGHT_3` | E20 | `DRIVEN_SHIELD_RIGHT_3` |
| E21 | `ELECTRODE_RIGHT_4` | E22 | `DRIVEN_SHIELD_RIGHT_4` |
| E23 | `ELECTRODE_RIGHT_5` | E24 | `DRIVEN_SHIELD_RIGHT_5` |
| E25 | `ELECTRODE_RIGHT_6` | E26 | `DRIVEN_SHIELD_RIGHT_6` |

**Design pattern:** every sensing electrode has its own dedicated, immediately-adjacent driven-shield electrode. This is the standard technique for rejecting parasitic coupling and mains-hum interference in a handheld self-cap device (Developer Guide [Section 12.3](Gen6_Developer_Guide.md#section-12-3)) — copy this 1:1 electrode/shield pairing layout for any similar battery-powered proximity sensor.

### LED electrodes (13 status LEDs, driven via the electrode pins as GPIO outputs)

| Electrode | LED | Electrode | LED |
|---|---|---|---|
| E27 | `SL6` | E34 | `SR1` |
| E28 | `SL5` | E35 | `SR2` |
| E29 | `SL4` | E36 | `SR3` |
| E30 | `SL3` | E37 | `SR4` |
| E31 | `SL2` | E38 | `SR5` |
| E32 | `SL1` | E39 | `SR6` |
| E33 | `S_CENTER` | E40 | `LOW_POWER_LED` |
| | | E41 | `LIVE_WIRE_LED` |
| | | E42 | `DEEP_SCAN_LED` |

These 13 electrodes are driven as GPIO LED outputs, not scanned as sensors — see Developer Guide [Section 3.9 (Electrode Pins as GPIO LED Drivers)](Gen6_Developer_Guide.md#section-3-9) for the underlying mechanism (`ElectrodeLedConfig.h`, `ELECTRODE_LED_ENABLED` build flag).

### Button electrodes (input-only GPI pins, not scanned electrodes)

| Electrode/GPI | Function |
|---|---|
| E43 / `A11` / GPI16 | `AC_SCAN_SWITCH` ("AS" button) |
| E44 / `A12` / GPI15 | `DEEP_SCAN_SWITCH` ("DS" button) |

These map to GPI indices 16 and 15 respectively in firmware ([`AppLogic.c:22-30`](../Projects_LongTermSupport/Gen6_LevelSense/src/AppLogic.c#L22-L30)) — the top two RXTX pins that can be reconfigured as plain digital inputs (Developer Guide [Section 9.1](Gen6_Developer_Guide.md#section-9-1), Appendix B).

---

<a id="ls-3"></a>
## 3. Firmware File Map

| File | Role |
|---|---|
| [`main.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/main.c) | Platform bring-up, one-time AFE warm-up measurement, main loop |
| [`AppLogic.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/AppLogic.c) / `.h` | All application-specific behavior: button handling, stud detection, LED hysteresis |
| [`MeasurementConfigs.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/MeasurementConfigs.c) | TouchTools3-generated measurement/group/noise configuration tables (do not hand-edit — regenerate from the `.tt3` project) |
| [`MeasurementConfigs_Load.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/MeasurementConfigs_Load.c) / `.h` | Loads the generated tables into the running `CustomMeasTaskInfo_t` |
| [`MultiSample_WaveformConfig.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/MultiSample_WaveformConfig.c) / `.h` | Hand-written Miscellaneous Vector table (`Gen6_MiscVector_t[4]`) used by `Waveform = 2` measurements — see Section 5 |
| [`MeasLog.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/MeasLog.c) | On-flash measurement logging (Section 9) |
| [`CrqApi_CustomMeas.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/CrqApi_CustomMeas.c) / `.h` | Small helper: decodes the firmware revision word into an SVN revision/dirty/branch struct |
| [`HidInfo.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/HidInfo.c) / `.h` | HID report descriptor and feature-report handler table (Section 10) |
| [`ProjectConfig.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/ProjectConfig.c) / `.h` | Board bring-up (GPIO/pin mux setup), I²C address, power-transition callback |
| [`BL_header.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/BL_header.c) | Bootloader-visible header block (I²C address, HID descriptor address — consumed by the ROM I²C bootloader, Developer Guide [Section 2.3](Gen6_Developer_Guide.md#section-2-3)) |
| [`docs/MeasLog_Guide.md`](../Projects_LongTermSupport/Gen6_LevelSense/docs/MeasLog_Guide.md) | Standalone MeasLog reference (record format, capacity planning, Python decoder) |
| `LevelSense_001338_RevA00.tt3` | TouchTools3 project — the source of truth for `MeasurementConfigs.c`; open this to change gain/offset/thresholds rather than hand-editing the generated `.c` file |

---

<a id="ls-4"></a>
## 4. Startup Sequence (`main.c`)

The startup sequence follows the general pattern from Developer Guide [Section 2.7](Gen6_Developer_Guide.md#section-2-7), with these project-specific steps ([`main.c:38-124`](../Projects_LongTermSupport/Gen6_LevelSense/src/main.c#L38-L124)):

```c
Interrupts_Setup();
Platform_Setup();
Watchdog_Start(210000);           // 210 ms — longer than PowerManager's 200 ms max sleep
GPIOs_Setup();
GpioIsrManager_Init();
ExtAccess_PeripheralInterfaces_Init(...);
Timestamp_Init();
Power_Init();
Cirque_HostDataReadyApi->Init();
Cirque_HostDataReadyApi->SetMask((1<<0) | (1<<6) | (1<<8));   // HDR on GPIO0/6/8 depending on package variant
Config_Initialize(...);
hHID = InitHidAndReportHandlers(NULL);
DebugPrintf_Init(hHID);
FeedControl__Init(&GlobalConfig_RW.feedControl, I2C_FEED_INTERFACE, PS2_FEED_INTERFACE);

PowerManager_Init(200000, ...);            // 200 ms max suspend duration
PowerManager_SuspendLowPowerUntil(0);      // allow low-power suspend immediately

#if (SHTD_FEATURE_ENABLE == 1)
ShutdownControl_Init();
#endif

// One-time AFE warm-up measurement so electrodes settle into a known state before normal operation:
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

**Why the AFE warm-up measurement matters:** electrodes power up in an undefined state; running one throwaway measurement before entering the main loop drives every electrode to its configured state (GND/HiZ/driven-shield/RX) so the first *real* frame isn't corrupted by leftover charge. Copy this pattern for any project using this AFE initialization style.

**Main loop** ([`main.c:126-165`](../Projects_LongTermSupport/Gen6_LevelSense/src/main.c#L126-L165)):

```c
while (1)
{
    CustomMeas_TaskProcess(&CustomMeasTaskInfo);   // Runs the measurement state machine; invokes AppLogic_FrameCallback() at frame end
    AppLogic_Process();                            // Buttons + periodic debug output
    Config_ProcessCommands();                      // Host command interface (ExtAccess over HID)
    Watchdog_Kick();

#if (HOST_DR_USE_DELAY == 1)
    // Defer the Host-Data-Ready GPIO toggle until I2C is idle, to avoid corrupting an
    // in-progress I2C transaction; force it through after 100 ms regardless (ESD/lockup guard).
    if (((*A_I2C_CTL & A_I2C_CTL__BUSY) == 0) ||
        (HostDRDelayTimestampValid && (Cirque_GetTimestampUs() - HostDRDelayTimestamp) >= 100000))
    {
        HostDRDelayTimestampValid = false;
        HostDataReady_ProcessDelay();
    }
    else if (!HostDRDelayTimestampValid)
    {
        HostDRDelayTimestampValid = true;
        HostDRDelayTimestamp = Cirque_GetTimestampUs();
    }
#endif

    PowerManager_Process();   // Decides whether/how long to sleep before the next iteration
}
```

`Watchdog_Kick()` runs every loop iteration; the 210 ms watchdog timeout is intentionally set just longer than `PowerManager`'s 200 ms max sleep duration so a legitimate sleep cycle never trips the watchdog, but a stalled loop still recovers (Developer Guide [Section 15.3](Gen6_Developer_Guide.md#section-15-3)).

---

<a id="ls-5"></a>
## 5. Measurement Configuration — Why It's Set Up This Way

All measurement parameters live in TouchTools3-generated [`MeasurementConfigs.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/MeasurementConfigs.c). This is a **higher-level configuration API** (`CustomMeasInfo_t` / `CustomMeasGroupInfo_t` / `CustomMeasGlobalInfo_t`, defined in `Includes/CustomMeas_Gen6.h`) that sits on top of the raw AFE descriptor/vector registers described in Developer Guide [Section 9](Gen6_Developer_Guide.md#section-9) — `CustomMeas_Init()` translates these tables into the actual descriptor/electrode/pattern/offset vectors at runtime. Treat `MeasurementConfigs.c` as generated output: change values in the `.tt3` TouchTools3 project and regenerate rather than hand-editing.

### 5.1 Global frame timing

```c
static CustomMeasGlobalInfo_t GlobalInfo = {
    .Enable = 1,
    .FrameMillisLSB = 0x0A, .FrameMillisMSB = 0x00,   // 10 ms frame period (100 Hz)
    .Persist = 0, .Restore = 0, .POR_Enable = 1,
    .LowPowerMode = 1,                                 // enables CustomMeas's own dynamic frame-rate backoff
};
```

`LowPowerMode = 1` is the single biggest firmware-level power lever in this project — when set, the CustomMeas engine can stretch the frame period out during idle periods rather than always sampling at the full 10 ms rate. (Gen6_AppliancePanel, which is mains-powered, sets this to `0` — see the [Appliance Touch Panel guide](Gen6_ProjectGuide_AppliancePanel.md).)

### 5.2 Measurement descriptors (2 physical measurements, self-capacitive V2V)

Both defined measurements use `Mode = 1` (`Self_V2V`, i.e. self-capacitance driven by the AFE's internal voltage reference — see Developer Guide [Section 8.2](Gen6_Developer_Guide.md#section-8-2)):

```c
{ // Measurement 0 — left half of the sensor array
    .Control = 0x80,
    .ElectrodeStates = { 0x96,0x96,0x96,0x96,0x96,0x96,0x96,0x96,
                         0x46,0x46,0x46,0x46,0x46,0x06,0x00,0x00, ... },
    .Gain = 13,
    .GlobalOffset = 0xA8,          // signed 8-bit = -40
    .ToggleFrequency = 19,
    .ApertureLength = 39,
    .Waveform = 2,
    .ADCChannelMaskLSB = 0xAA, .ADCChannelMaskMSB = 0xAA,
},
{ // Measurement 1 — right half of the sensor array (electrode roles swapped vs. Measurement 0)
    .Control = 0x80,
    .ElectrodeStates = { 0x46,0x46,0x46,0x46,0x46,0x46,0x46,0x46,
                         0x96,0x96,0x96,0x96,0x96,0x06,0x00,0x00, ... },
    .Gain = 13, .GlobalOffset = 0xA8, .ToggleFrequency = 19,
    .ApertureLength = 39, .Waveform = 2,
    .ADCChannelMaskLSB = 0xAA, .ADCChannelMaskMSB = 0x02,
}
```

**`ElectrodeStates` decoded:** each byte packs two electrodes' states as nibbles from the `ElectrodeStates` enum in `Includes/CustomMeas_Gen6.h` (`GND=0, HIZ=1, DN=2, DP=3, DS=4, DSM=5, DSP=6, RX=7, RXM=8, RXP=9`). `0x96` = nibble pair `(RXP, DSP)`; `0x46` = nibble pair `(DS, DSP)`. Across the two measurements, every electrode/shield pair takes a turn being the active `RXP` (receive) electrode while its partner is `DSP` (driven shield positive) — this is the firmware expression of the electrode/shield pairing from Section 2.

| Parameter | Value | Why |
|---|---|---|
| `Gain = 13` | Highest usable CC2 gain setting | Self-cap signals from behind drywall/a tank wall are weak; maximizing gain trades off some dynamic range headroom for signal-to-noise ratio, which matters most for a battery product that can't compensate with a faster/higher-power scan. |
| `GlobalOffset = 0xA8` (−40) | DC offset subtracted from every result | Self-cap baseline counts sit near the top of the AFE's usable range at this gain; the negative offset re-centers results so both directions of drift (toward and away from a stud) have headroom before clipping. |
| `ApertureLength = 39` | ~39 AFE clock cycles per sample | Standard acquisition window balancing settling time against frame rate. |
| `Waveform = 2` | Uses the project's own `MultiSample_Misc[4]` Miscellaneous Vector table (`MultiSample_WaveformConfig.c`) rather than a TouchTools3 stock waveform | See 5.3 below. |
| Two measurements, split left/right | Keeps the descriptor/electrode vector table sizes within AFE limits per measurement while covering all 26 sensing electrodes across one 10 ms frame | Developer Guide [Section 11](Gen6_Developer_Guide.md#section-11) covers chaining multiple measurements into one frame. |

### 5.3 `Waveform = 2`: the hand-written Miscellaneous Vector table

[`MultiSample_WaveformConfig.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/MultiSample_WaveformConfig.c) defines a 4-entry `Gen6_MiscVector_t` array, each entry differing only in `WFStart` (0–3):

```c
const Gen6_MiscVector_t MultiSample_Misc[4] = {
    { .BUFSEL_G = 2, .FrameTogExt_EN = 1, .WFStart = 0, /* … */ },
    { .BUFSEL_G = 2, .FrameTogExt_EN = 1, .WFStart = 1, /* … */ },
    { .BUFSEL_G = 2, .FrameTogExt_EN = 1, .WFStart = 2, /* … */ },
    { .BUFSEL_G = 2, .FrameTogExt_EN = 1, .WFStart = 3, /* … */ },
};
```

The in-code comment on `FrameTogExt_EN` notes it is "set different than SpiderMeas so that FEEM and FEEC are used" — i.e. this project deliberately diverges from Cirque's stock example configuration to enable extended frame-toggle behavior. **`[NEEDS ENGINEERING REVIEW]`** — the precise noise-immunity mechanism this buys (beyond "extended frame toggle for noise robustness") isn't documented in-repo beyond that comment; if you're porting this pattern, budget time to read Dev Spec §4.4.7 (AFE Controller) alongside Cirque's MultiSample application note, or reach out to Cirque field applications engineering to confirm the intended behavior before relying on it for a new design.

### 5.4 Background compensation (baseline tracking) — all 5 groups use identical settings

```c
{ //Group 0 (and Groups 1-4 are identical)
    .Mode = 1,                        // Self_V2V
    .Calibration = 0x80,               // SnapShot
    .FrameBetweenCompsLSB = 0xEE, .FrameBetweenCompsMSB = 0x2,   // 750 frames (~7.5 s at 10 ms/frame)
    .NegativeThresholdLSB = 0xB5, .NegativeThresholdMSB = 0xFF, // -75
    .SpeedThresholdLSB    = 0x2C, .SpeedThresholdMSB    = 0x1,  // 300
    .ActivityThresholdLSB = 0x58, .ActivityThresholdMSB = 0x2,  // 600
    .ActivityTimeoutLSB   = 0x96, .ActivityTimeoutMSB   = 0x0,  // 150 ms
},
```

| Field | Value | Effect |
|---|---|---|
| `FrameBetweenComps` | 750 frames (~7.5 s) | Baseline recalibration only runs every 7.5 seconds — long enough that a real stud/level signal (which is quasi-static while the user holds the device against a surface) is never mistaken for drift and "calibrated away" mid-scan. |
| `NegativeThreshold` | -75 | Compensation is gated: it won't fire if the raw result has already dropped 75 counts below baseline (protects against the compensation loop chasing a real signal downward). |
| `SpeedThreshold` | 300 | Rate-limits how fast the baseline is allowed to track, independent of the 7.5 s update period. |
| `ActivityThreshold` / `ActivityTimeout` | 600 / 150 ms | Defines what counts as "activity" for the CustomMeas engine's own internal state tracking, separate from this project's own hysteresis logic in `AppLogic.c` (Section 7). |

If you're tuning this for a different dielectric (e.g., a plastic tank wall instead of drywall) start from these values and adjust `FrameBetweenComps` first — it's the parameter most directly tied to how long you expect a "detect" condition to be held before requiring the baseline to recover.

---

<a id="ls-6"></a>
## 6. Application Logic Walkthrough (`AppLogic.c`)

`AppLogic.c` is a **reactive/polling design**, not a formal state machine — there is no top-level `enum AppState`. Instead, three entry points are called from `main.c`/`CustomMeas_TaskProcess()`, and a handful of `static` variables carry state between calls.

| Function | Called from | Purpose |
|---|---|---|
| `AppLogic_Init()` | `main()`, once | Loads the generated measurement config (`CustomMeas_LoadFromGenerated()`), starts the inactivity-shutdown timer, configures the two button GPIs |
| `AppLogic_FrameCallback()` | `CustomMeas_TaskProcess()`, once per completed 10 ms frame | Extracts the 13 stud-detect values from the frame's result buffer and recomputes LED state |
| `AppLogic_Process()` | Main loop, every iteration | Polls the two physical buttons; prints a 1 Hz debug heartbeat |

### 6.1 Frame callback → stud detect values

```c
void AppLogic_FrameCallback(CustomMeasTaskInfo_t* pCustomMeasTaskInfo)
{
    UpdateStudDetectValues(pCustomMeasTaskInfo->pResultsArray[0].result, StudDetectValues);
    SetElectrodeLeds();
}

static void UpdateStudDetectValues(int16_t* frameImage, int16_t* studDetectValues)
{
    static int indexes[13] = {1, 3, 5, 7, 9, 11, 13, 15, 16+1, 16+3, 16+5, 16+7, 16+9};
    int32_t negativitySum = 0;
    for (size_t i = 0; i < 13; ++i)
    {
        studDetectValues[i] = frameImage[indexes[i]];
        if (studDetectValues[i] < 0) { negativitySum += studDetectValues[i]; }
    }
    RecalibrationNeeded = (negativitySum < NEGATIVITY_SUM_THRESHOLD);   // threshold = -6000
}
```

Only Measurement 0's result array (`pResultsArray[0]`) is read here — every other odd-numbered index (1, 3, 5, …) is a sensing electrode's ADC result (the even indices are the paired driven-shield channels, not independently meaningful). **`[NEEDS ENGINEERING REVIEW]`**: with only 13 values extracted from Measurement 0's 16-entry result array and Measurement 1 covering the other electrode half per Section 5.2, confirm with the electrical/firmware team whether Measurement 1's results are intentionally unused for detection (e.g., only used for symmetry/redundancy) before assuming this is a bug if you're porting the pattern.

**The `-6000` negativity-sum "live wire" heuristic:** if the sum of all *negative* stud-detect values drops below -6000, `RecalibrationNeeded` is set. A large collective negative excursion across many electrodes at once (rather than one electrode going positive, which looks like a real stud) is the signature of an AC mains field disturbing the whole sensor array — hence lighting `LIVE_WIRE_LED` and prompting the user to force a recalibration (Section 6.2) rather than trusting the current reading.

### 6.2 Buttons

```c
static GPI_ButtonConfig_t GPI_ButtonConfigs[2] = {
    { .gpiIndex = 16 },  // AS button (AC_SCAN_SWITCH)
    { .gpiIndex = 15 },  // DS button (DEEP_SCAN_SWITCH)
};
```

Debounced with a triple-read majority vote ([`AppLogic.c:196-211`](../Projects_LongTermSupport/Gen6_LevelSense/src/AppLogic.c#L196-L211)):

```c
static bool CheckButton(GPI_ButtonConfig_t buttonConfig)
{
    bool gpiState  = (_GPIO.DATA_IN & (1u << buttonConfig.gpiIndex)) == 0u;
    bool gpiState2 = (_GPIO.DATA_IN & (1u << buttonConfig.gpiIndex)) == 0u;
    if (gpiState != gpiState2)
    {
        bool gpiState3 = (_GPIO.DATA_IN & (1u << buttonConfig.gpiIndex)) == 0u;
        return gpiState3;   // majority-of-3 on disagreement
    }
    return gpiState;
}
```

Button actions, on the press edge only (`!wasPressed && isPressed`):

| Button | GPI | Action |
|---|---|---|
| AS (index 0) | GPI16 | `MeasLog_Init()` — erases the flash log region and starts a fresh capture window (Section 9) |
| DS (index 1) | GPI15 | `CustomMeasTaskInfo.pGroupInfoArray[0].CalConfig \|= GROUP_CALCONFIG_FORCECAL;` — forces an immediate baseline recompensation for Group 0, bypassing the normal 750-frame cadence from Section 5.4 |

Both button pins are configured input-only with a pull-up in `InitButtons()`, since GPI12–17 (the top 6 RXTX pins) only support pull-ups, not pull-downs (Developer Guide Appendix B):

```c
_GPIO.ALT_FUNCT &= ~(1u << GPI_ButtonConfigs[i].gpiIndex);   // must be cleared to act as GPI, not RXTX electrode
_GPIO.IE        |= (1u << GPI_ButtonConfigs[i].gpiIndex);
_GPIO.PULL_EN    |= (1u << GPI_ButtonConfigs[i].gpiIndex);
_GPIO.PULL_POL    |= (1u << GPI_ButtonConfigs[i].gpiIndex);
```

Every button press edge also calls `InactivityShutdown_NotifyActivity()` — see Section 8.

---

<a id="ls-7"></a>
## 7. Detection Logic: From Raw Counts to a Stud/Level Decision

`SetElectrodeLeds()` applies **asymmetric hysteresis** independently to each of the 13 stud-detect values, and maintains LED state as a 32-bit bitmask (`ElectrodeLED_CurrentState`, initialized to `0x0001`):

```c
#define STUD_DETECT_THRESHOLD   700
#define STUD_DETECT_HYSTERESIS  100

for (size_t i = 0; i < 13; ++i)
{
    const uint32_t ledMask = (1u << i);
    const bool wasOn = (ElectrodeLED_CurrentState & ledMask) != 0u;

    if (wasOn)
    {
        if (StudDetectValues[i] < (STUD_DETECT_THRESHOLD - STUD_DETECT_HYSTERESIS))   // < 600
            ElectrodeLED_CurrentState &= ~ledMask;
    }
    else
    {
        if (StudDetectValues[i] > (STUD_DETECT_THRESHOLD + STUD_DETECT_HYSTERESIS))   // > 800
            ElectrodeLED_CurrentState |= ledMask;
    }
}
```

**Turn-on threshold 800 / turn-off threshold 600, with a 200-count dead band in between.** This is the standard fix for LED flicker: without hysteresis, a signal hovering exactly at 700 counts (thermal/electrical noise) would rapidly toggle the LED; with it, the signal must clearly cross into "detected" (>800) or clearly drop out (<600) before the LED state changes.

Two additional indicator bits are set every frame, independent of the per-electrode loop:

```c
ElectrodeLED_CurrentState = RecalibrationNeeded
    ? (ElectrodeLED_CurrentState | (1u << 14))   // LIVE_WIRE_LED on
    : (ElectrodeLED_CurrentState & ~(1u << 14)); // LIVE_WIRE_LED off
ElectrodeLED_CurrentState |= (1u << 13);         // LOW_POWER_LED always on while active — "device is running" indicator
```

`ElectrodeLED_CurrentState` is consumed by the shared `ElectrodeLedConfig.h` electrode-LED driver mechanism (Developer Guide [Section 3.9](Gen6_Developer_Guide.md#section-3-9)) — each set bit lights the LED wired to the corresponding entry in the `ElectrodeLEDConfigs[16]` table from Section 2.

**Reusable pattern for any detection-with-feedback product:** pick a center threshold and a hysteresis half-width such that `threshold + hysteresis` and `threshold - hysteresis` both sit clearly outside your expected noise floor (measured empirically per Developer Guide [Section 18.3](Gen6_Developer_Guide.md#section-18-3)), and track per-channel LED state as a bitmask rather than per-channel booleans — it keeps `SetElectrodeLeds()` a tight, allocation-free loop suitable for a battery-powered 10 ms frame budget.

---

<a id="ls-8"></a>
## 8. Power Management for a Battery Product

Three power-saving mechanisms work together, layered from firmware-level down to physical shutdown:

### 8.1 CustomMeas `LowPowerMode`

`GlobalInfo.LowPowerMode = 1` (Section 5.1) lets the CustomMeas engine itself stretch the frame period during idle periods rather than always running at the full 10 ms cadence — this is the built-in SDK mechanism, separate from anything `AppLogic.c` does explicitly.

### 8.2 `PowerManager` sleep between frames

```c
PowerManager_Init(200000, (Config_PowerManagement_NonPersist_t *)GlobalConfig_RO.power.configDataHeader.nonPersistData);
PowerManager_SuspendLowPowerUntil(0);
```

`PowerManager_Process()`, called every main-loop iteration (Section 4), decides how long the core can sleep before the next scheduled frame or event — see Developer Guide [Section 16.4](Gen6_Developer_Guide.md#section-16-4) for the underlying API. `DEEP_SLEEP_DISABLE_75M_OSC = 1` ([`ProjectConfig.h`](../Projects_LongTermSupport/Gen6_LevelSense/src/ProjectConfig.h)) additionally turns off the 75 MHz system oscillator during deep sleep, cutting active current further at the cost of a longer wake-up latency (Developer Guide [Section 16.3](Gen6_Developer_Guide.md#section-16-3)).

### 8.3 Wake button and full shutdown

```c
static void CheckWakeButton()
{
    uint32_t ldoReg = GEN6_REG_READ(_SysController.LDO, A_SYS_LDO);
    bool newWakeButtonState = ((ldoReg & A_SYS_LDO__SHTD_REQ) != 0u);
    if (WakeButtonState != newWakeButtonState) { InactivityShutdown_NotifyActivity(); }
    WakeButtonState = newWakeButtonState;
}
```

The wake button's state is read from the system LDO register's `SHTD_REQ` bit, not a plain GPIO — this is the same shutdown-request/wake path used by the `SHTD_FEATURE_ENABLE` build option (`ShutdownControl_Init()` in `main.c`), which requires a physical `SHTD` pin (present on the QFN42/"Timp" and QFN64/"Nebo" variants but *not* pinned out on the QFN64 "Olympus" variant — Developer Guide Appendix C).

### 8.4 Inactivity auto-shutdown

```c
#define INACTIVITY_SHUTDOWN_TIMEOUT_US (45u * 1000u * 1000u)   // 45 seconds
...
InactivityShutdown_Init(INACTIVITY_SHUTDOWN_TIMEOUT_US);
```

`InactivityShutdown_NotifyActivity()` is called on the wake-button edge and on every debounced button press edge ([`AppLogic.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/AppLogic.c)) — any of these resets the 45-second countdown. **Note:** stud/level detection activity itself (an LED turning on) does *not* reset this timer in the current implementation — only explicit button/wake interaction does. If your product needs "stay awake while actively detecting something," add a call to `InactivityShutdown_NotifyActivity()` inside `SetElectrodeLeds()` or `UpdateStudDetectValues()` when a new detection event fires.

**Design takeaway for any battery product:** stack these four mechanisms — CustomMeas-level frame stretching, PowerManager inter-frame sleep, oscillator shutdown in deep sleep, and a hard inactivity-timeout full shutdown — rather than relying on any single one. Each addresses a different power state and they compose without conflict.

---

<a id="ls-9"></a>
## 9. MeasLog: Field Data Capture

This is the one project in the Gen6 reference set that compiles [`src/MeasLog.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/MeasLog.c) and sets `-DMEAS_LOG_ENABLE=1` — see [`docs/MeasLog_Guide.md`](../Projects_LongTermSupport/Gen6_LevelSense/docs/MeasLog_Guide.md) for the full standalone reference and Developer Guide [Section 18.5](Gen6_Developer_Guide.md#section-18-5) for the general mechanism. This section covers only how *this project* wires it in.

**Why a battery product needs this:** a stud finder or level sensor is rarely tethered to a debugger or UART in the field (it's handheld and battery-powered) — MeasLog gives you a way to capture a window of real measurement data during a field failure and read it back later from a flash dump, without a live UART/debug connection.

**Trigger:** pressing the AS button (GPI16) calls `MeasLog_Init()`, which erases the entire log region and restarts capture from offset 0:

```c
void MeasLog_Init(void)
{
    MeasLogWriteOffset = 0;
    MeasLogInitialized = flash__erase(MeasLog_StartAddress(), MeasLog_Size());
}
```

Because `MeasLog_Init()` **erases the whole region**, don't call it on every boot — tie it to an explicit user action (as this project does) or a factory-test command, exactly as flagged in the Developer Guide's MeasLog section.

**Record format** (12-byte header, magic `0x4D4C4F47` = `'MLOG'`, defined in `MeasLog.c`):

| Offset | Size | Field |
|---|---:|---|
| 0 | 4 | `magic` |
| 4 | 4 | `timestampUs` |
| 8 | 2 | `valueCount` |
| 10 | 2 | `payloadBytes` |
| 12 | `payloadBytes` | `int16_t[valueCount]` payload |

Records are padded to 4-byte alignment. `MeasLog_LogCustomMeasFrame()` is called automatically once per frame by the shared CustomMeas SDK layer (not by `AppLogic.c` directly) whenever `MEAS_LOG_ENABLE == 1` — see `build-notes` for the linker/undefined-reference implications if you copy this into a project that doesn't compile `MeasLog.c`.

**Field workflow with this project:** press AS to start a capture window, operate the device normally for however long you need (logging silently stops once the ~16 KB region fills, roughly 25 full 320-value records — see the MeasLog Guide for exact capacity math), then pull a raw flash dump via the bootloader's memory-read command (Developer Guide Section 1.5) and decode it with the Python snippet in Developer Guide [Section 18.5.4](Gen6_Developer_Guide.md#section-18-5).

---

<a id="ls-10"></a>
## 10. Host/HID Interface

[`HidInfo.c`](../Projects_LongTermSupport/Gen6_LevelSense/src/HidInfo.c) assembles the HID report descriptor from two building blocks:

```c
static const uint8_t ReportDescriptors[] = CONCATENATE_HID_REPORTS(
    HID_REPORTS_FW_UPDATE,
    HID_REPORTS_CUSTOMMEAS,
);
```

- **`HID_REPORTS_FW_UPDATE`** — standard firmware-update report, handled by `HidHandler_FwUpdate` (Developer Guide [Section 2.3](Gen6_Developer_Guide.md#section-2-3) for the bootloader side of firmware updates).
- **`HID_REPORTS_CUSTOMMEAS`** — a vendor-defined input report that streams raw measurement results to the host.

Feature-report handlers (`HidHandler_ExtendedAccess`, `HidHandler_ExtendedAccessRaw`, `HidHandler_FwUpdate`) provide the same ExtAccess configuration/debug/measurement/peripheral read-write surface described generically in the Developer Guide — routed through `ExtAccessTopLevelHandlers[]` to `Config_ExtAccessTopLevelHandler`, `ExtAccess_DebugData`, `ExtAccess_MeasInterfaces`, and `ExtAccess_PeripheralInterfaces` respectively.

**Transport:** HID over I²C, client address `0x2C`, HID descriptor register `0x0020` ([`ProjectConfig.h`](../Projects_LongTermSupport/Gen6_LevelSense/src/ProjectConfig.h), mirrored into the bootloader-visible `BL_header.c` block so the ROM bootloader can find the HID descriptor for firmware updates). Fast-Mode Plus I²C is enabled (`-DI2C_FAST_MODE_PLUS=1`).

---

<a id="ls-11"></a>
## 11. Build Configuration

Key defines from [`build-config.ps1`](../Projects_LongTermSupport/Gen6_LevelSense/build-config.ps1):

| Define | Value | Notes |
|---|---|---|
| `MEAS_LOG_ENABLE` | `1` | Compiles `MeasLog.c` (Section 9) — most other Gen6 reference projects set this to `0` |
| `ELECTRODE_LED_ENABLED` | `1` | Enables the electrode-as-LED-driver mechanism (Section 2, Section 7) |
| `SHTD_FEATURE_ENABLE` | `1` | Enables `ShutdownControl_Init()`/physical shutdown pin handling (Section 8.3) |
| `AFE_GEN6_VER` | `102` | AFE hardware revision 1.02 |
| `ANYMEAS_AFE_TYPE` | `4` | AFE type selector for the AnyMeas measurement engine |
| `I2C_FAST_MODE_PLUS` | `1` | I²C Fast-Mode Plus (up to 1 Mbps) |
| `HOST_DR_USE_DELAY` | `1` | Defers Host-Data-Ready GPIO toggling around I²C bus-busy windows (Section 4) |
| `DEEP_SLEEP_DISABLE_75M_OSC` | (in `ProjectConfig.h`) `1` | Turns off the 75 MHz oscillator during deep sleep |

Identity fields also come from `build-config.ps1`: `VendorId = 0x0488`, `ProductId = 0x1015`, `VersionId = 0x0000`, `PcbId = 0x00` (surfaced into firmware as `PROJECT_VID`/`PROJECT_PID`/`PROJECT_ID`/`PCB_ID` via `ProjectConfig.h`'s `ENV_*` macros).

**If you fork this project:** per repo convention (see the build-notes below), copy `build-config.ps1` and update only the identity fields and `ArtifactBase`/`PostBuild.ProjectName` — leave the compiler/linker argument lists alone unless you have a specific reason to diverge from them.

> Any Gen6 project that calls `MeasLog_LogCustomMeasFrame()` transitively through `CustomMeas_Gen6.c` (which every project does, since `Includes/MeasLog.h` defaults `MEAS_LOG_ENABLE` to `1` when undefined) **must** either set `-DMEAS_LOG_ENABLE=1` **and** compile `MeasLog.c` (as this project does), or explicitly set `-DMEAS_LOG_ENABLE=0` (as Gen6_AppliancePanel does) — otherwise the link fails with an undefined reference.

---

<a id="ls-12"></a>
## 12. Adapting This Project for Your Own Product

A checklist for engineers starting a new battery-powered self-capacitance proximity/level-sensing product from this reference:

1. **Copy the electrode/driven-shield pairing layout** (Section 2) — every sensing electrode gets its own adjacent shield electrode, driven in the opposite `RXP`/`DSP` role across your two (or more) measurements.
2. **Start from `Gain = 13`, `GlobalOffset = -40`, `ApertureLength = 39`** (Section 5.2) as your self-cap V2V baseline, then re-tune in TouchTools3 against your actual dielectric and target detection distance.
3. **Start from the 750-frame/-75/300/600/150 background-compensation tuple** (Section 5.4) and adjust `FrameBetweenComps` first if your "object present" condition needs to be held longer or shorter than ~7.5 seconds before baseline drift correction resumes.
4. **Copy the hysteresis pattern** in `SetElectrodeLeds()` (Section 7) — pick threshold ± hysteresis values with a dead band clearly outside your measured noise floor, and track output state as a bitmask.
5. **Layer power management** exactly as in Section 8: CustomMeas `LowPowerMode`, `PowerManager` inter-frame sleep, `DEEP_SLEEP_DISABLE_75M_OSC`, and a hard inactivity-timeout shutdown — don't rely on just one.
6. **Wire a physical trigger to `MeasLog_Init()`** (Section 9) from day one of bring-up, even if you don't think you'll need field data capture — it is inexpensive to include and invaluable once units are in the field.
7. **Keep `MeasurementConfigs.c` as generated output** — make all measurement/gain/threshold changes in the `.tt3` TouchTools3 project and regenerate, never hand-edit the `.c` file (any hand edits will be silently lost on the next regeneration and are easy to lose track of during review).

For anything not covered here — raw AFE register behavior, GPIO/PWM/UART/I²C peripheral setup, interrupts, or the Dev Spec section numbers backing these claims — see the [Gen6 Developer Guide](Gen6_Developer_Guide.md), particularly Sections 8–13 (capacitive sensing) and 15–16 (timers/watchdog/power).
