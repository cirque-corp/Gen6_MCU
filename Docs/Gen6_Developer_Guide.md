# Gen6 Capacitive-Sensing Microcontroller — Developer Guide

---

## Section 1: Introduction

### 1.1 What Is the Gen6?

The Gen6 is a purpose-built capacitive-sensing System on a Chip (SoC) designed by Cirque Corporation. It integrates:

- A **32-bit eSi-RISC CPU core** (eSi-3250, 75 MHz main oscillator) running your C firmware directly on-chip
- A **high-resolution analog front-end (AFE)** with sigma-delta ADC, pattern generator, waveform generator, and decimation filter — purpose-built for capacitive measurement
- **On-chip flash** (128 KB main + 2 KB info) and **SRAM** (12 KB + 4 KB QRAM)
- **Digital peripherals**: GPIO, two UARTs, I²C Client (peripheral), I²C Host (controller), two PWM timer blocks, PS/2, DMA, general-purpose timers, and a watchdog
- A **dot-product engine** for hardware-accelerated post-processing of AFE results
- An **I²C bootloader** in ROM for firmware loading — no dedicated programming hardware required

**No external host MCU is required. Your application firmware — measurement scheduling, signal processing, thresholding, output driving — runs entirely on the Gen6.**

### 1.2 Chip Variants

The Gen6 family includes three package variants built on the same silicon. All share the same CPU, AFE, and peripheral set; the differences are pin count, available GPIO, and package-specific features.

| Feature | Gen6 (QFN64 / "Olympus") | Gen6s (QFN42 / "Timp") | Gen6c (QFN64 / "Nebo") |
|---|---|---|---|
| Package | QFN64 | QFN42 | QFN64 |
| GPIO pins | 12 Output, 18 Input | 7 Output, 13 Input | 7 Output, 13 Input |
| RXTX electrode pins | Full set | Reduced set | Reduced set |
| Multi-IC sync (EXT_CLK, SYNC) | Yes | No | No |
| JTAG on electrode pins | Supported | Supported | Supported |
| Shutdown Pin (Optimal for battery solutions) | Not Supported | Supported | Supported |

**The Shutdown Pin is often referred to as SHTDWN in schematics**

Throughout this guide, features that apply only to a specific variant are marked with a label such as **[Gen6 QFN64 only]**.

### 1.3 How to Use This Guide

This guide is a **task-oriented companion** to the *Gen6 Development Specification (IC-DS-260513)*, referred to throughout as the "Dev Spec." The two documents serve different purposes:

| This guide | The Dev Spec |
|---|---|
| Step-by-step how-tos with working code | Authoritative register-level reference |
| Task-first: "To do X, write Y to register Z" | Register-first: tables of every bit field |
| Code examples use real IPS addresses | Complete field descriptions and reset values |

**Use this guide** when you need to accomplish a task — configure a GPIO, start an AFE measurement, set up UART debug output. **Use the Dev Spec** when you need the full bit-field definition of a register or need to verify a default value.

### 1.4 Reference Projects

Two companion project guides are available. Each is a complete, buildable firmware project that targets a different application domain. This guide references them with brief inline callouts wherever a feature is used in practice.

#### Project A: Level Sense (Level & Proximity Sensing)

A battery-powered general capacitive-sensing application that uses the Gen6 as a sensing engine — not a touch interface. Individual electrodes detect changes in capacitance caused by proximity to dielectric or conductive materials through a non-conductive barrier (tank wall, drywall, plastic housing). Uses self-capacitance mode, slow scan rates, sleep between measurements, GPIO-driven LED indicator outputs, and UART for debug.

Full details: *Gen6 Project Guide — Level & Proximity Sensing*

#### Project B: Appliance Control Panel (Touch Panel)

A discrete-button capacitive touch panel (e.g., washing machine, oven, HVAC control) where Gen6 acts as an I²C Host MCU (though easily configurable as both a host and I²C Client). Uses self-capacitance for button scanning, I²C Host mode to drive an external LED driver for PWM backlight control, and firmware logic to interpret measurements for proximity detection, button presses, slider position, and resulting application actions (LED on/off, sleep timers, heartbeat, etc.).

Full details: *Gen6 Project Guide — Appliance Touch Panel*

#### Feature Coverage Matrix

| Feature | Project A (Level Sense) | Project B (Appliance Panel) |
|---|---|---|
| Self-capacitance measurement | ✔ | ✔ |
| Mutual-capacitance measurement | — | ✔ |
| GPIO output (indicator LEDs) | ✔ | — |
| GPIO input (buttons) | ✔ | — |
| PWM output | — | ✔ |
| UART debug output | ✔ | ✔ |
| I²C Client (peripheral mode) | Configurable | Configurable |
| I²C Host (controller mode) | Configurable | ✔ (LED driver) |
| Power management / sleep | ✔ | ✔ |
| Shutdown Pin | ✔ | — |
| Watchdog timer | ✔ | ✔ |
| Inactivity shutdown | ✔ | ✔ |
| Multi-measurement frames | ✔ | ✔ |
| Threshold + hysteresis detection | ✔ | ✔ |
| Electrode-driven LED indicators | ✔ | — |

### 1.5 Key Concepts

Before writing firmware for the Gen6, understand these foundational concepts.

#### IPS Address Space

All Gen6 peripherals are memory-mapped on the **Internal Peripheral Bus (IPS)**. Peripheral registers occupy the address range `0x04B000`–`0x05403F`. You read and write them as ordinary 32-bit memory locations. The SDK header `Gen6_1p3.h` provides pointer-cast macros for every register:

```c
#include "Gen6_1p3.h"

// Example: read the GPIO input register
uint32_t pins = *A_GPIO_DATA_IN;     // reads address 0x052004

// Example: set GPIO0 output high
*A_GPIO_DATA_OUT |= (1u << 0);       // writes address 0x052000
```

The full peripheral address map:

| Block | Address Range |
|---|---|
| Timers (0–1) | `0x04B000`–`0x04B01C` |
| Watchdog | `0x04C000`–`0x04C00C` |
| UART0 | `0x04D000`–`0x04D034` |
| UART1 | `0x04E000`–`0x04E034` |
| I²C Host (Master) | `0x04F000`–`0x04F030` |
| Flash Controller | `0x050000`–`0x050020` |
| System Controller | `0x050800`–`0x0508C8` |
| AFE Controller | `0x051000`–`0x051200` |
| Dot-Product Engine | `0x051800`–`0x05182C` |
| GPIO | `0x052000`–`0x05204C` |
| I²C Client (Slave) | `0x052800`–`0x052824` |
| PWM Timers | `0x053000`–`0x053060` |
| PS/2 | `0x053800`–`0x05382C` |
| Data Flow Controller (DMA) | `0x054000`–`0x05403C` |

#### Memory Map

| Region | Start | End | Size |
|---|---|---|---|
| Flash — DCT (Device Config Table) | `0x01F000` | `0x01F1FF` | 512 B |
| Flash — RED (Redundancy) | `0x01F200` | `0x01F3FF` | 512 B |
| Flash — LDT0 | `0x01F400` | `0x01F5FF` | 512 B |
| Flash — LDT1 | `0x01F600` | `0x01F7FF` | 512 B |
| Flash — Info (interrupt vectors) | `0x01F800` | `0x01FFFF` | 2 KB |
| Flash — Main (application code) | `0x020000` | `0x03FFFF` | 128 KB |
| SRAM | `0x040000` | `0x042FFF` | 12 KB |
| QRAM (Quick RAM) | `0x043000` | `0x043FFF` | 4 KB |

#### Register Read/Write Semantics

Most registers are straightforward read/write. Be aware of these special cases:

- **Write-1-to-clear (W1C):** Some status/flag registers (e.g., `A_GPIO_INT_RAW_FLGS` at `0x052048`, UART status overflow bits, DMA flags at `0x05400C`) clear individual bits when you write a `1` to them. Writing `0` to a bit has no effect. Do not read-modify-write these registers to clear a single flag — write the mask of the bit(s) you want to clear directly.
- **Read-only status bits:** Bits like `A_I2C_CTL__BUSY` (`0x052800` bit 3) and `A_AFE_ADC_CONTROL__WAV_GEN_BUSY` (`0x05103C` bit 10) are hardware-driven; writing to them has no effect.
- **Protection cookies:** The flash protect register (`0x050000`) requires writing the cookie value `0xD89B62C0` before flash erase/write operations will proceed. The system security register (`0x05081C`) uses the protection code `0x7F7E0000` in its upper bits.

#### RXTX Electrode Pin Dual-Use Model

The Gen6 has dedicated **RXTX Electrode pins** that serve double duty:

1. **Electrode function** (default): The pin connects to the AFE for capacitive measurement — acting as a TX (stimulus) pin, RX (receive) pin, driven shield, Hi-Z state, or ground, depending on the measurement descriptor configuration.
2. **GPIO function**: When a pin's bit is cleared in the `ALT_FUNCT` register (`0x052024`), the AFE is disconnected from that pin and it becomes a general-purpose digital I/O. The electrode mask for RXTX pins is `0x0003F000` (bits 12–17 of `ALT_FUNCT`).

GPIOs 0–11 are always GPIO. GPIOs 12–17 can be switched between electrode and GPIO roles. This is relevant when your design uses some RXTX pins as electrodes and others as discrete GPIO for LEDs, buttons, or communication.

**NOTE - Some schematics refer to GPIOs as ICIOs, there is no functional difference between the two naming conventions.**

#### I²C Bootloader and Firmware Loading

The Gen6 ships with a **ROM-resident I²C bootloader** that handles firmware loading over the I²C Client interface. The bootloader:

1. Validates the application image on every power-on using a Fletcher-32 checksum
2. Supports **dual-image mode** — two firmware images in flash with automatic fallback to the most recent valid image
3. Presents a standard HID-over-I²C interface to the programming host (default I²C address and HID descriptor are stored with the image)
4. Accepts commands: `write` (0), `flush` (1), `validate` (2), `reset` (3), `format_image` (4), `invoke_bootloader` (6), `write_memory` (7), `read_memory` (8)

Default IDs:
- Vendor ID (VID): `0x0488` (Cirque Corporation)
- Default Product ID (PID): `0xD0C0` (bootloader), `0xD0C1` (Gen6 application)

**Both VID and PID are configurable at compile-time so you can change them to be specific to your company and project**

The bootloader binary is pre-built and linked into every project from `Environment/Gen6/Bootloader/Exports/bl_flash.bin`. Your application firmware is loaded into the main flash region starting at `0x020000`. The first two 32-bit words of the image must be the stack pointer (unused but required) and the entry point address, which the linker script handles automatically.

For full register details on the bootloader interface, see Dev Spec sections covering the I²C Client and flash controller.

**NOTE - For further details on the Cirque Bootloader and integrating an in-system firmware updater into your project, please see IC-AP-200415 Gen6 Bootloader App Note** 

#### Interrupt Vectors

The Gen6 supports 17 interrupt sources, mapped to fixed vector numbers:

| Vector | Source |
|---|---|
| 0 | Timer 0 |
| 1 | Timer 1 |
| 2 | UART0 |
| 3 | UART1 |
| 4 | AFE (measurement complete) |
| 5 | Dot-Product Engine |
| 6 | DMA UART0 |
| 7 | DMA UART1 |
| 8 | DMA I²C |
| 9 | GPIO |
| 10 | PWM0 |
| 11 | PWM1/2/3/4 |
| 12 | I²C Client (Slave) |
| 13 | Shutdown |
| 14 | PS/2 Client |
| 15 | PS/2 Host |
| 16 | I²C Host (Master) |

---

## Section 2: Getting Started

### 2.1 Minimum Hardware Setup

To run firmware on the Gen6, you need:

- **Gen6 evaluation board (often referred to as the breakout boards)** or custom PCB with the Gen6 SoC mounted
- **3.3V supply** for **VDD** and **1.5V - 3.3V** for **VDDIO** (It is common and acceptable for customers to tie VDD and VDDIO together on Host Connector/Power Supply)
- **Bypass capacitors**: Place 100 nF ceramic caps as close as possible to each VDD and VSS pin pair. A 1 µF bulk cap on the 3.3V rail is recommended.
- **I²C pull-ups**: 4.7 kΩ (standard/fast mode) or 2.2 kΩ (fast-mode plus) on SDA and SCL lines connected to the I²C Client pins, pulled up to 3.3V
- **I²C programming host**: A USB-to-I²C adapter/bridge or host MCU that can speak HID-over-I²C to load firmware via the bootloader (Most customers typically use an Arduino-based Cirque Dev Kit for intial prototyping and integration)
- **Optional**: UART-to-USB adapter on a UART0 GPIO pin for debug output; JTAG adapter connected to TDI/TCK/TDO/TMS pins for programming

### 2.2 Firmware Project Structure and Toolchain

Every Gen6 firmware project follows a standard layout. The reference starting point is `Projects_LongTermSupport/Gen6_CustomMeas/`:

```
Gen6_CustomMeas/
├── src/
│   ├── main.c               Application entry point
│   ├── ProjectConfig.c       CRQ hardware callbacks + CustomMeas task setup
│   ├── ProjectConfig.h       Project-specific measurement defines
│   ├── HidInfo.c             HID descriptor and report definitions
│   ├── BL_header.c           Bootloader image header (VID/PID/VER)
│   └── MeasurementConfigs.c  Project-specific Cap-Sense measurement configurations
├── build-config.ps1          Project identity (VID, PID, artifact name, compiler defines)
├── build-sources.lst         Source files compiled into the project
├── build.bat                 Top-level build entry point
├── linker.ld                 GNU linker script (memory layout, persistent storage)
├── preBuild.bat              Pre-build hook (version stamp, etc.)
└── postBuild.bat             Post-build hook (hex/bin generation)
```

**Key SDK directories** (outside the project folder):

| Directory | Contents |
|---|---|
| `Environment/Gen6/Platform/` | Hardware abstraction: GPIO, UART, I²C, PWM, Timer, Power drivers |
| `Environment/Gen6/Platform/Includes/Gen6_1p3.h` | Complete register address map and bit-field definitions |
| `Environment/Gen6/Bootloader/Exports/` | Pre-built bootloader binary linked into every image |
| `Generic/` | Sensor algorithms, middleware (CustomMeas, FeedControl, Config, HID, etc.) |
| `Includes/` | Shared public headers for the entire SDK |
| `Bootloader/` | Bootloader API headers (`BL.h`, `BL_interface.h`, `BL_status.h`) |

#### Toolchain

The bundled toolchain is the **eSi-RISC GNU GCC 8.2.0** cross-compiler targeting `esirisc-elf`. After installation it lives at:

```
Tools/esi-risc/gnu/bin/esirisc-elf-gcc.exe
```

No Eclipse, Cygwin, or external IDE installation is required. The build system is entirely PowerShell + batch scripts.

#### First-Time Setup

For initial setup, see the README.md at https://github.com/cirque-corp/Gen6_MCU or use the Quick Start Guide (GP-AN-260715 Gen6 MCU Quick Start Guide) at https://www.cirque.com/documentation.

### 2.3 How to Load Firmware via the I²C Bootloader

**Please see the How to Program Gen6 via Software Tools Document for non-MCU programming**

The Gen6 bootloader accepts firmware images over I²C using the HID-over-I²C protocol. The typical flow:

1. **Power on the Gen6.** The bootloader validates the stored image checksum. If no valid image exists, the bootloader remains active and waits for I²C commands.
2. **Connect your I²C programming host** to the Gen6 I²C Client pins (SDA/SCL). The default I²C address (typically 0x2C) is stored in the image header (or defaults to the value configured in the bootloader).
3. **Send firmware data** using the bootloader write command (`BL_cmd_write = 0`). Data is written to flash in page-sized (512-byte) chunks.
4. **Flush** (`BL_cmd_flush = 1`) to commit any remaining buffered data.
5. **Validate** (`BL_cmd_validate = 2`) to have the bootloader verify the Fletcher-32 checksum of the written image.
6. **Reset** (`BL_cmd_reset = 3`) to reboot. The bootloader re-validates the image and jumps to the application entry point.

To re-enter the bootloader from running application firmware, issue the `BL_cmd_invoke_bootloader` (6) command over I²C.

**Cirque provides host-side tools (TouchTools3) for easily loading firmware via software for quicker iterations and development. For custom host-side implementations, the I²C transaction format follows the HID-over-I²C specification with the report ID and command byte defined in `BL.h`. For further details on the Cirque Bootloader and integrating an in-system firmware updater into your project, please see IC-AP-200415 Gen6 Bootloader App**

### 2.4 TouchTools3 Workflow for CustomMeas (Recommended)

For software download and detailed usage documentation, start here:

- https://www.cirque.com/touchtools-3
- https://www.cirque.com/documentation

For deep technical detail on CustomMeas firmware behavior and host interaction, see **GP-AN-191113 Interfacing to CustomMeas**.

The typical CustomMeas workflow is intentionally simple and highly iterative:

1. Flash CustomMeas firmware to your Gen6 device.
2. Generate measurement configurations in TouchTools3.
3. Stream live data from the target.
4. Dynamically tune measurement configurations at runtime and observe results change in real time.
5. When finalized, use **Tools -> Export Source to Clipboard** in TouchTools3.
6. Paste the exported source into your project's `MeasurementConfigs.c`.
7. Rebuild firmware so the finalized configurations are compiled into the image.

After recompiling, those measurement configurations are built into firmware by default, while still supporting runtime changes (enable/disable/tuning) during development and validation.

### 2.5 Building Firmware

From the project directory:

| Command | Effect |
|---|---|
| `build.bat build` | Incremental compile + link |
| `build.bat rebuild` | Clean, then full compile + link |
| `build.bat clean` | Remove all build outputs |
| `build.bat sources` | Print the compiled source file list |
| `build.bat dry-run` | Print every compiler/linker command without executing |

A successful build (exit code `0`) produces artifacts in `Debug/` and `Binary/`:

```
Debug/
    <ArtifactBase>.elf      — ELF binary (for JTAG loading)
    <ArtifactBase>.hex      — Intel HEX (for bootloader loading)
    <ArtifactBase>.bin      — Raw binary
    <ArtifactBase>.map      — Linker map (symbol addresses, section sizes)
    <ArtifactBase>.dis      — Disassembly listing

Binary/<ArtifactBase>/
    <ArtifactBase>.elf      — ELF binary (for JTAG loading)
    <ArtifactBase>.hex      — Intel HEX (for bootloader loading)
    <ArtifactBase>.bin      — Raw binary
    <ArtifactBase>.map      — Linker map (symbol addresses, section sizes)
    <ArtifactBase>.dis      — Disassembly listing    
```

In **VS Code**, the default build task (`Ctrl+Shift+B`) runs the incremental build. Additional tasks are available under *Terminal → Run Task*.

#### Creating a New Project

To create a new project from the reference template:

```powershell
.\copyProject.ps1 Gen6_CustomMeas MyProject
```

Then edit `MyProject/build-config.ps1` to set your project's identity:

| Field | Purpose |
|---|---|
| `ArtifactBase` | Output file base name |
| `VendorId` | Your company's Vendor ID (e.g., Cirque has a register Vendor ID of `0x0488`) |
| `ProductId` | Product-specific ID (e.g., `0x1015`) |
| `VersionId` | Firmware version (e.g., `0x0103` for v1.03) |

### 2.6 "Hello World" — Toggle a GPIO Pin

This minimal example proves your toolchain, build system, and hardware are working. It toggles GPIO10 high and low in the main loop with a visible delay.

**Goal:** Confirm that firmware is loaded, running, and can control hardware.

**Hardware required:** Connect an LED with a current-limiting resistor (330 Ω–1 kΩ) between GPIO10 and GND.

**Code** (replace the main loop in `src/main.c`):

```c
#include "Gen6_1p3.h"
#include "PlatformFunctions.h"

/* Register access helper — writes a 32-bit value to an IPS address */
#define MEM_WRITE(addr, val)  (*(addr) = (val))
#define MEM_READ(addr)        (*(addr))

int main(void)
{
    Platform_Setup();

    /* Configure GPIO10 as a push-pull output */
    /* 1. Disable alternate function (ensure it's GPIO, not electrode) */
    uint32_t alt = MEM_READ(A_GPIO_ALT_FUNCT);
    alt &= ~(1u << 10);
    MEM_WRITE(A_GPIO_ALT_FUNCT, alt);

    /* 2. Enable output driver on GPIO10 */
    uint32_t oe = MEM_READ(A_GPIO_OE);
    oe |= (1u << 10);
    MEM_WRITE(A_GPIO_OE, oe);                /* OE register at 0x05200C */

    /* 3. Start with output low */
    uint32_t data = MEM_READ(A_GPIO_DATA_OUT);
    data &= ~(1u << 10);
    MEM_WRITE(A_GPIO_DATA_OUT, data);         /* DATA_OUT register at 0x052000 */

    while (1)
    {
        /* Toggle GPIO10 */
        uint32_t current = MEM_READ(A_GPIO_DATA_OUT);
        current ^= (1u << 10);
        MEM_WRITE(A_GPIO_DATA_OUT, current);

        /* Visible delay (~500 ms) */
        Platform_SpinWait(500);
    }

    return 0;
}
```

**What this does, register by register:**

| Step | Register | Address | Value Written | Effect |
|---|---|---|---|---|
| Clear alt function | `GPIO_ALT_FUNCT` | `0x052024` | Bit 10 = 0 | GPIO 10 |
| Enable output | `GPIO_OE` | `0x05200C` | Bit 0 = 1 | Output driver enabled |
| Set output low | `GPIO_DATA_OUT` | `0x052000` | Bit 0 = 0 | Pin driven low |
| Toggle output | `GPIO_DATA_OUT` | `0x052000` | Bit 0 XOR | Pin toggles high/low |

Build, load via the bootloader, and verify the LED blinks. If it does, your development environment is fully operational.

### 2.7 Initialization Sequence

The reference projects follow a standard initialization order. Understanding this sequence is essential before customizing:

```c
int main(void)
{
    /* 1. CPU interrupt setup (vector table, priorities) */
    Interrupts_Setup();

    /* 2. Platform hardware init (clocks, oscillator trim, LDO) */
    Platform_Setup();

    /* 3. Watchdog — start early to catch init hangs */
    Watchdog_Start(210000);             // 210 ms timeout

    /* 4. GPIO pin configuration */
    GPIOs_Setup();
    GpioIsrManager_Init();

    /* 5. Timestamp timer (microsecond counter) */
    Timestamp_Init();

    /* 6. Power subsystem */
    Power_Init();

    /* 7. Host Data Ready pin (I²C Client handshake) */
    Cirque_HostDataReadyApi->Init();
    Cirque_HostDataReadyApi->SetMask(
        (1 << 0)   // GPIO0 - Data Ready Interrupt
    );

    /* 8. Configuration system (RO/RW/Factory config sets) */
    Config_Initialize(&GlobalConfig_RO.setHeader,
                      &GlobalConfig_RW.setHeader,
                      &GlobalConfig_RW_FactoryDefault.setHeader,
                      &GlobalConfig_RO.sysInfo);

    /* 9. HID interface + report handlers */
    hHID = InitHidAndReportHandlers(NULL);
    DebugPrintf_Init(hHID);

    /* 10. Feed control (I²C / PS2 output selection) */
    FeedControl__Init(&GlobalConfig_RW.feedControl,
                      I2C_FEED_INTERFACE, PS2_FEED_INTERFACE);

    /* 11. Power manager (max sleep time, config) */
    PowerManager_Init(200000, (Config_PowerManagement_NonPersist_t *)GlobalConfig_RO.power.configDataHeader.nonPersistData);

    /* 12. AFE power-up + first measurement */
    AfePwrMgmt_SetPower_Gen6(NULL, AfePwrMgmtStatus_Ready);
    MeasEngine_Gen6_Init(pMeasEngine, pWFandFilterData);
    StartMeasSet_Gen6(pMeasEngine, pMeasEngineSet);
    while (GetMeasStatus_Gen6(pMeasEngine) == MeasEngineStatus_Measuring) {}
    AfePwrMgmt_SetPower_Gen6(NULL, AfePwrMgmtStatus_LowPower);

    /* 13. CustomMeas task init */
    CustomMeas_Init(&CustomMeasTaskInfo);

    /* 14. Application-specific init */
    AppLogic_Init();

    /* Main loop */
    while (1)
    {
        CustomMeas_TaskProcess(&CustomMeasTaskInfo);
        AppLogic_Process();
        Config_ProcessCommands();
        Watchdog_Kick();
        PowerManager_Process();
    }
}
```

The key ordering constraints:
- `Platform_Setup()` must run before anything that accesses clocks or peripherals
- `Watchdog_Start()` should run early so init hangs are caught
- **The AFE must be powered up and one dummy measurement completed before entering the main loop (this puts the electrode pins in known states)**
- `Watchdog_Kick()` must be called regularly in the main loop — the reference projects use a 210 ms timeout

> 💡 **See also:** [Project A — Level & Proximity Sensing] uses this exact initialization sequence, then adds `AppLogic_Init()` to configure electrode LEDs, stud-detect thresholds, and GPIO-based push buttons. Refer to the project guide for a complete implementation example.

For full register details on system controller, clock configuration, and LDO registers, see Dev Spec Section covering the System Controller (base `0x050800`).

---

## Section 3: GPIO

### 3.1 Overview

The Gen6 GPIO block (base address `0x052000`) provides general-purpose digital I/O. Pin availability depends on the chip variant:

| | Gen6 (QFN64) | Gen6s (QFN42) | Gen6c (QFN64 / Nebo) |
|---|---|---|---|
| Output-capable pins | GPIO0–GPIO11 <br>(12 total) | GPIO0, GPIO4, GPIO5, GPIO8, GPIO9, GPIO10, GPIO11 <br>(7 total) | GPIO0, GPIO4, GPIO5, GPIO8, GPIO9, GPIO10, GPIO11 <br>(7 total) |
| Input-capable pins | GPIO0–GPI17 <br>(18 total) | GPIO0, GPIO4, GPIO5, GPIO8, GPIO9, GPIO10, GPIO11, GPI12, GPI13, GPI14, GPI15, GPI16, GPI17 (13 total) | GPIO0, GPIO4, GPIO5, GPIO8, GPIO9, GPIO10, GPIO11, GPI12, GPI13, GPI14, GPI15, GPI16, GPI17 (13 total)

**Pin numbering:** This guide uses the **v1.3 numbering** from `Gen6_1p3.h`. GPIO0 is bit 0, GPIO11 is bit 11, etc. **Some schematics label these pins as "ICIO" — there is no functional difference.**

**Special pins:**
- **GPIO10** — shared with JTAG TDO
- **GPIO11** — shared with JTAG nRSTB (active-low reset)
- **GPI12–GPI17** — shared with RXTX electrode pins (E47–E42). These are electrode pins by default; clear the corresponding bit in `ALT_FUNCT` to use as GPI. **Please note that they are input only**

#### GPIO Register Summary

| Register | Address | Description |
|---|---|---|
| `DATA_OUT` | `0x052000` | Output data (bits 0–11 writable) |
| `DATA_IN` | `0x052004` | Input data (bits 0–17 readable) |
| `IE` | `0x052008` | Input enable (1 = input buffer on) |
| `OE` | `0x05200C` | Output enable (1 = output driver on) |
| `OD` | `0x052010` | Open-drain enable (1 = open-drain mode) |
| `PULL_EN` | `0x052014` | Pull resistor enable (1 = pull active) |
| `PULL_POL` | `0x052018` | Pull polarity (1 = pull-up, 0 = pull-down) |
| `DIO_DS0` | `0x05201C` | Drive strength bit 0 |
| `DIO_DS1` | `0x052020` | Drive strength bit 1 |
| `ALT_FUNCT` | `0x052024` | Alternate function (1 = electrode/peripheral, 0 = GPIO) |
| `INT_EN` | `0x052030` | Interrupt enable |
| `INT_MASK` | `0x052034` | Interrupt mask (1 = masked/disabled) |
| `INT_TYPE` | `0x052038` | Interrupt type (0 = level, 1 = edge) |
| `INT_BOTH_EDGE` | `0x05203C` | Both-edge trigger (1 = both edges) |
| `INT_POL` | `0x052040` | Interrupt polarity (0 = active-low/falling, 1 = active-high/rising) |
| `INT_MSK_FLGS` | `0x052044` | Masked interrupt flags (read-only) |
| `INT_RAW_FLGS` | `0x052048` | Raw interrupt flags (W1C — write 1 to clear) |
| `SYNC_EN` | `0x05204C` | Synchronization enable for input sampling |

### 3.2 Configure a Pin as Output and Drive It

To drive a GPIO pin as a push-pull output, you need to: disable its alternate function, enable the output driver, and write the desired level.

**Example: Drive GPIO3 high.**

**Using the structure-based access (preferred method):**

The SDK provides a `_GPIO` struct that maps directly to the register block. The struct fields are `volatile`, so each access is a real bus transaction:

```c
_GPIO.ALT_FUNCT &= ~(1u << 3);   // GPIO mode
_GPIO.OE |= (1u << 3);           // Output enable
_GPIO.DATA_OUT |= (1u << 3);     // Drive high
```
**Using direct-addressing method:**

```c
#include "Gen6_1p3.h"

#define MEM_WRITE(addr, val)  (*(addr) = (val))
#define MEM_READ(addr)        (*(addr))

void configure_gpio3_output_high(void)
{
    /* 1. Ensure pin is in GPIO mode (not electrode/peripheral) */
    uint32_t alt = MEM_READ(A_GPIO_ALT_FUNCT);  // 0x052024
    alt &= ~(1u << 3);
    MEM_WRITE(A_GPIO_ALT_FUNCT, alt);

    /* 2. Enable output driver */
    uint32_t oe = MEM_READ(A_GPIO_OE);           // 0x05200C
    oe |= (1u << 3);
    MEM_WRITE(A_GPIO_OE, oe);

    /* 3. Drive high */
    uint32_t data = MEM_READ(A_GPIO_DATA_OUT);    // 0x052000
    data |= (1u << 3);
    MEM_WRITE(A_GPIO_DATA_OUT, data);
}
```

To drive low, clear the bit in step 3 instead: `data &= ~(1u << 3)`.


Both access styles — pointer macros (`*A_GPIO_OE`) and struct fields (`_GPIO.OE`) — hit the same hardware addresses.
<br>

**Best practice for unused pins:** Drive unused GPIO pins to ground to reduce noise and leakage. The reference projects do this during initialization:

```c
const uint32_t UnusedGPIOs = (1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) |
                             (1 << 6) | (1 << 7) | (1 << 8) | (1 << 9);

*A_GPIO_OE |= UnusedGPIOs;          // Enable output on unused pins
*A_GPIO_DATA_OUT &= ~UnusedGPIOs;   // Drive to ground
```

### 3.3 Configure a Pin as Input and Read Its State

To read a digital input, enable the input buffer and then read `DATA_IN`.

**Example: Read GPIO16 (an electrode pin used as a button input).**

```c
void configure_gpio16_input(void)
{
    /* 1. Disconnect from AFE — switch to GPIO mode */
    _GPIO.ALT_FUNCT &= ~(1u << 16);    // 0x052024

    /* 2. Enable input buffer */
    _GPIO.IE |= (1u << 16);             // 0x052008

    /* 3. Enable internal pull-up */
    _GPIO.PULL_EN |= (1u << 16);        // 0x052014
    _GPIO.PULL_POL |= (1u << 16);       // 0x052018 — bit=1 → pull-up
}

bool read_gpio16(void)
{
    return (_GPIO.DATA_IN & (1u << 16)) != 0;  // 0x052004
}
```

This pattern is used by the Level Sense project for its physical push buttons on electrode pins GPIO15 and GPIO16.

> 💡 **See also:** [Project A — Level & Proximity Sensing] uses GPIO15 and GPIO16 as discrete push-button inputs with pull-ups for its "AC Scan" and "Deep Scan" buttons. Refer to the project guide for the complete button-handling implementation.

### 3.4 Pull-Up and Pull-Down Resistors

Each GPIO pin has a configurable internal pull resistor. Two registers control it:

| Register | Address | Definition |
|---|---|---|
| `PULL_EN` | `0x052014` | Pull resistor (1 == enabled, 0 == disabled) |
| `PULL_POL` | `0x052018` | Polarity (1 == Pullup, 0 == Pulldown)|

```c
/* Enable pull-up on GPIO5 */
_GPIO.PULL_EN  |= (1u << 5);    // Enable pull resistor
_GPIO.PULL_POL |= (1u << 5);    // Select pull-up

/* Enable pull-down on GPIO7 */
_GPIO.PULL_EN  |= (1u << 7);    // Enable pull resistor
_GPIO.PULL_POL &= ~(1u << 7);   // Select pull-down
```

**Note:** On some electrode pins (GPII12–GPII17), only pull-ups are available — the pull-down option may not be functional depending on the variant. Verify with the Dev Spec pin table for your package.

### 3.5 Drive Strength

Two registers (`DIO_DS0` at `0x05201C` and `DIO_DS1` at `0x052020`) combine to select one of four drive-strength levels per pin. Each pin's strength is encoded as a 2-bit value: {`DIO_DS1[n]`, `DIO_DS0[n]`}.

```c
/* Set GPIO0 to lowest drive strength (both bits 0) */
_GPIO.DIO_DS0 &= ~(1u << 0);
_GPIO.DIO_DS1 &= ~(1u << 0);
```

The Host Data Ready pin is configured to the lowest drive strength in the reference projects to avoid disturbing the I²C bus:

```c
_GPIO.DIO_DS0 &= ~HOST_DR_GPIO_MASK;
_GPIO.DIO_DS1 &= ~HOST_DR_GPIO_MASK;
```

### 3.6 Open-Drain Mode

Setting a bit in the `OD` register (`0x052010`) configures that pin as open-drain rather than push-pull. This is useful for wired-OR buses or bidirectional signal lines. When in open-drain mode, the pin can only pull low; an external or internal pull-up provides the high level.

```c
/* Configure GPIO0 as open-drain with pull-up */
_GPIO.OD      |= (1u << 0);     // Open drain enable
_GPIO.PULL_EN |= (1u << 0);     // Enable pull resistor
_GPIO.PULL_POL|= (1u << 0);     // Pull-up
_GPIO.OE      |= (1u << 0);     // Output enable
```

### 3.7 GPIO Interrupts

The Gen6 supports per-pin GPIO interrupts with configurable trigger mode. All GPIO interrupts share a single interrupt vector (`VectorNumber_Vgpio = 9`). The SDK provides a `GpioIsrManager` that dispatches to per-pin callbacks.

#### Interrupt Configuration Registers

| Register | Address | Purpose |
|---|---|---|
| `INT_EN` | `0x052030` | Enable interrupt generation for this pin |
| `INT_MASK` | `0x052034` | Mask (suppress) individual pin interrupts (1 = masked) |
| `INT_TYPE` | `0x052038` | Trigger type: 0 = level, 1 = edge |
| `INT_BOTH_EDGE` | `0x05203C` | If edge mode: 1 = trigger on both edges |
| `INT_POL` | `0x052040` | Polarity: 0 = active-low/falling, 1 = active-high/rising |
| `INT_RAW_FLGS` | `0x052048` | Raw pending flags — write 1 to clear |

#### Step-by-Step: Configure a Rising-Edge Interrupt on GPIO2

```c
#include "Gen6_1p3.h"
#include "GpioIsrManager.h"
#include <esirisc/interrupt.h>

/* 1. Define your callback */
void my_gpio2_handler(void *ctx)
{
    /* Handle the interrupt — read data, set a flag, etc. */
    /* Clear the raw flag for this pin */
    _GPIO.INT_RAW_FLGS = (1u << 2);  // W1C: write 1 to clear
}

/* 2. Configure and register */
void setup_gpio2_interrupt(void)
{
    /* Pin configuration: input with pull-down */
    _GPIO.ALT_FUNCT &= ~(1u << 2);
    _GPIO.IE |= (1u << 2);
    _GPIO.PULL_EN |= (1u << 2);
    _GPIO.PULL_POL &= ~(1u << 2);     // Pull-down

    /* Interrupt configuration: rising edge */
    _GPIO.INT_TYPE |= (1u << 2);      // Edge-triggered
    _GPIO.INT_BOTH_EDGE &= ~(1u << 2);// Single edge only
    _GPIO.INT_POL |= (1u << 2);       // Rising edge

    /* Clear any stale flag, then enable */
    _GPIO.INT_RAW_FLGS = (1u << 2);   // Clear pending
    _GPIO.INT_EN |= (1u << 2);        // Enable interrupt
    _GPIO.INT_MASK &= ~(1u << 2);     // Unmask

    /* 3. Register with the GPIO ISR manager */
    GpioIsrData isrData = {
        .Callback = my_gpio2_handler,
        .pCallbackData = NULL
    };
    GpioIsrManager_RegisterIsrCallback(GPIO2_ISR_SLOT, &isrData);
}
```

The `GpioIsrManager` ISR handler reads `INT_MSK_FLGS`, iterates over set bits, and calls the registered callback for each. If no callback is registered for a firing pin, the manager automatically masks that pin's interrupt to prevent runaway interrupts.

#### Synchronization

For noisy or asynchronous signals, enable the input synchronizer by setting the corresponding bit in `SYNC_EN` (`0x05204C`). This adds a two-cycle synchronization delay but prevents metastability issues:

```c
_GPIO.SYNC_EN |= (1u << 2);  // Synchronize GPIO2 input
```

### 3.8 Alternate Function Mux

GPIO pins can be reassigned to peripheral functions (UART, I²C, PWM, PS/2) via the system controller's GPIO MUX registers. This is a two-step process:

1. **Set the `ALT_FUNCT` bit** for the pin — this connects the pin to the peripheral mux instead of the GPIO controller.
2. **Write the GPIO number** into the appropriate MUX register field — this tells the peripheral which physical pin to use.

#### MUX Register Map

| Register | Address | Controls | Field Width |
|---|---|---|---|
| `GPIO_MUX0` | `0x050810` | PWM0–PWM4 pin selection | 4 bits each |
| `GPIO_MUX1` | `0x050814` | UART0 Tx/Rx, UART1 Tx/Rx, I²C Client SCL/SDA, I²C Host SCL/SDA | 4 bits each |
| `GPIO_MUX2` | `0x050818` | PS/2 Client CLK/DAT, PS/2 Host CLK/DAT, SYNC, EXT_CLK | 4 bits each |

Each 4-bit field holds the GPIO number (0–11) that should carry that peripheral signal.

#### Example: Assign UART0 TX to GPIO9, UART0 RX to GPIO8

```c
/* 1. Enable alternate function on both pins */
_GPIO.ALT_FUNCT |= (1u << 9) | (1u << 8);

/* 2. Write GPIO numbers into MUX1 fields */
uint32_t mux1 = _SysController.GPIO_MUX1;                       // 0x050814
mux1 &= ~(0xFu << A_SYS_GPIO_MUX1__UART0Tx_SEL_SHIFT);         // Clear Tx field (bits 0–3)
mux1 |=  (9u   << A_SYS_GPIO_MUX1__UART0Tx_SEL_SHIFT);         // Tx → GPIO9
mux1 &= ~(0xFu << A_SYS_GPIO_MUX1__UART0Rx_SEL_SHIFT);         // Clear Rx field (bits 4–7)
mux1 |=  (8u   << A_SYS_GPIO_MUX1__UART0Rx_SEL_SHIFT);         // Rx → GPIO8
_SysController.GPIO_MUX1 = mux1;
```

#### Example: Assign I²C Client SCL to GPIO4, SDA to GPIO5

```c
_GPIO.ALT_FUNCT |= (1u << 4) | (1u << 5);

uint32_t mux1 = _SysController.GPIO_MUX1;
mux1 &= ~(0xFu << A_SYS_GPIO_MUX1__I2Cs_SCL_SEL_SHIFT);        // Clear I2C SCL client bits (16-19)
mux1 |=  (4u   << A_SYS_GPIO_MUX1__I2Cs_SCL_SEL_SHIFT);        // Client SCL -> GPIO4
mux1 &= ~(0xFu << A_SYS_GPIO_MUX1__I2Cs_SDA_SEL_SHIFT);        // Clear I2C SDA client bits (20-23)
mux1 |=  (5u   << A_SYS_GPIO_MUX1__I2Cs_SDA_SEL_SHIFT);        // Client SDA -> GPIO5
_SysController.GPIO_MUX1 = mux1;
```

#### GPIO MUX0 Field Layout (PWM)

| Bits | Field | Peripheral Signal |
|---|---|---|
| 3:0 | `PWM0_SEL` | PWM Timer 0 output |
| 7:4 | `PWM1_SEL` | PWM Timer 1 output |
| 11:8 | `PWM2_SEL` | PWM234 channel 2 output |
| 15:12 | `PWM3_SEL` | PWM234 channel 3 output |
| 19:16 | `PWM4_SEL` | PWM234 channel 4 output |

#### GPIO MUX1 Field Layout (UART, I²C)

| Bits | Field | Peripheral Signal |
|---|---|---|
| 3:0 | `UART0Tx_SEL` | UART0 transmit |
| 7:4 | `UART0Rx_SEL` | UART0 receive |
| 11:8 | `UART1Tx_SEL` | UART1 transmit |
| 15:12 | `UART1Rx_SEL` | UART1 receive |
| 19:16 | `I2Cs_SCL_SEL` | I²C Client clock |
| 23:20 | `I2Cs_SDA_SEL` | I²C Client data |
| 27:24 | `I2Cm_SCL_SEL` | I²C Host clock |
| 31:28 | `I2Cm_SDA_SEL` | I²C Host data |

#### GPIO MUX2 Field Layout (PS/2, Sync) **[Gen6 QFN64 only for SYNC/EXT_CLK]**

| Bits | Field | Peripheral Signal |
|---|---|---|
| 3:0 | `PS2C_CLK_SEL` | PS/2 Client clock |
| 7:4 | `PS2C_DAT_SEL` | PS/2 Client data |
| 11:8 | `PS2H_CLK_SEL` | PS/2 Host clock |
| 15:12 | `PS2H_DAT_SEL` | PS/2 Host data |
| 19:16 | `SYNC_SEL` | Multi-IC sync pin |
| 20 | `EXT_CLK_EN` | External clock enable |

### 3.9 Electrode Pins as GPIO LED Drivers

On designs that don't use all RXTX electrode pins for capacitive sensing, the unused electrode pins (GPI12–GPI17) can drive LEDs directly. This is the "Electrode LED" pattern used in the Level Sense project.

The configuration is simple: clear the pin's `ALT_FUNCT` bit (switching it from electrode to GPIO), enable the output driver, and set the data bit. The SDK provides a lightweight config structure:

```c
/* From ElectrodeLedConfig.h */
typedef struct {
    uint8_t pinIndex : 6;   // GPIO pin number
    uint8_t reserved : 2;
} ElectrodeLEDConfig_t;
```

The Level Sense project defines 16 electrode LEDs mapped to pins 27–42:

```c
const ElectrodeLEDConfig_t ElectrodeLEDConfigs[16] = {
    { .pinIndex = 27 }, // LEVEL6_LED indicator
    { .pinIndex = 28 }, // LEVEL5_LED indicator
    /* ... */
    { .pinIndex = 40 }, // LOW_POWER_LED
    { .pinIndex = 41 }, // LIVE_WIRE_LED
    { .pinIndex = 42 }, // DEEP_SCAN_LED
};
```

LED state is managed via a bitmask (`ElectrodeLED_CurrentState`) — each bit corresponds to one LED. The platform driver handles the actual GPIO register writes.

> 💡 **See also:** [Project A — Level & Proximity Sensing] uses 13 electrode pins as LED outputs to display liquid level or stud proximity as a bar-graph indicator, plus 3 status LEDs. Refer to the project guide for the full electrode LED mapping and threshold-to-LED logic.

### 3.10 Disabling JTAG to Free GPIO10/GPIO11

GPIO10 (TDO) and GPIO11 (nRSTB) are shared with the JTAG debug port. If your design uses these pins for GPIO (e.g., driving LEDs), you must disable JTAG first by writing to the `SECURITY` register:

```c
/* Disable JTAG — frees GPIO10 and GPIO11 for general use */
_SysController.SECURITY = A_SYS_PROT_CODE | (1u << A_SYS_SECURITY_JTAG_DIS_SHIFT);
// A_SYS_PROT_CODE = 0x7F7E0000, JTAG_DIS_SHIFT = 10
// Writes 0x7F7E0400 to address 0x05081C
```

**Warning:** Once JTAG is disabled, you cannot use a JTAG debugger until the next power cycle (or firmware reset that re-enables it). The debug GPIO macros in `DebugGpio.h` provide a convenience macro: `GPIO_DEBUG_DISABLE_JTAG`.

For full GPIO register details, see the Dev Spec sections covering the GPIO Controller (base `0x052000`) and the System Controller GPIO MUX registers (base `0x050810`).

---

## Section 4: PWM

### 4.1 Overview

The Gen6 provides two independent PWM subsystems:

| Block | Timers | Registers | Clock Source | Key Use |
|---|---|---|---|---|
| **PWM0, PWM1** | Two 32-bit timers | `0x053000`–`0x053034` | CPU clock (75 MHz) | General-purpose PWM output |
| **PWM2, PWM3, PWM4** | Three shared channels | `0x053040`–`0x053060` | CPU clock (75 MHz) | Multi-channel LED control, step/ramp |

Each PWM timer output is routed to a GPIO pin via the `GPIO_MUX0` register. Any GPIO0–GPIO11 can carry a PWM signal.

#### PWM Timer 0/1 Register Summary

| Register | PWM0 Address | PWM1 Address | Description |
|---|---|---|---|
| `VAL0` | `0x053000` | `0x053020` | Low-time count (cycles pin is low) |
| `VAL1` | `0x053004` | `0x053024` | High-time count (cycles pin is high) |
| `COUNT` | `0x053008` | `0x053028` | Current counter value (read-only) |
| `CTL` | `0x05300C` | `0x05302C` | Control register |
| `EOI` | `0x053010` | `0x053030` | End-of-interrupt (read to clear) |
| `IS` | `0x053014` | `0x053034` | Interrupt status |

#### PWM Control Register (CTL) Bits

| Bit | Name | Description |
|---|---|---|
| 0 | `ENABLE` | Timer enable (1 = running) |
| 1 | `ITR_MASK` | Interrupt mask (1 = interrupt suppressed) |
| 2 | `PWM_EN` | PWM mode enable (1 = PWM output on GPIO, 0 = timer-only mode) |

#### PWM234 Register Summary

| Register | Address | Description |
|---|---|---|
| `PWM234_CTL` | `0x053040` | Control for channels 2/3/4 |
| `PWM234_IRQ_FLAG` | `0x053044` | Interrupt flags |
| `PWM234_CNTR_VAL` | `0x053048` | Current counter value |
| `PWM234_CNTR_SET` | `0x05304C` | Counter maximum (period) |
| `PWM234_HI2` | `0x053050` | Channel 2 high-time |
| `PWM234_HI3` | `0x053054` | Channel 3 high-time |
| `PWM234_HI4` | `0x053058` | Channel 4 high-time |
| `PWM234_STEP` | `0x05305C` | Step size for ramping |
| `PWM234_THRESH` | `0x053060` | Threshold for step events |

### 4.2 Configure a GPIO Pin as PWM Output

Routing a PWM signal to a GPIO pin requires three steps:

1. **Enable the output driver** and **set alternate function** on the target GPIO
2. **Select the GPIO number** in the `GPIO_MUX0` register
3. **Configure the PWM timer** registers and enable

```c
/* Route PWM0 output to GPIO3 */

/* Step 1: GPIO — output enable + alternate function */
_GPIO.OE |= (1u << 3);                                   // 0x05200C
_GPIO.ALT_FUNCT |= (1u << 3);                            // 0x052024

/* Step 2: MUX — tell PWM0 to use GPIO3 */
uint32_t mux0 = _SysController.GPIO_MUX0;                // 0x050810
mux0 &= ~(0xFu << A_SYS_GPIO_MUX0__PWM0_SEL_SHIFT);     // Clear PWM0 field (bits 0–3)
mux0 |= (3u << A_SYS_GPIO_MUX0__PWM0_SEL_SHIFT);        // Select GPIO3
_SysController.GPIO_MUX0 = mux0;
```

The `PwmGpio.h` header provides an enumeration for valid PWM GPIO assignments:

```c
typedef enum PWMGpio_t
{
	PwmGpioShift = 0,
	PwmGpioMask = 0x0F,
	PwmNumShift = 4,
	PwmNumMask = 0xF0,

	PWM0_Gpio0  = ( 0 << PwmNumShift ) | ( 0 << PwmGpioShift ),
	PWM0_Gpio1  = ( 0 << PwmNumShift ) | ( 1 << PwmGpioShift ),
	PWM0_Gpio2  = ( 0 << PwmNumShift ) | ( 2 << PwmGpioShift ),
	PWM0_Gpio3  = ( 0 << PwmNumShift ) | ( 3 << PwmGpioShift ),
	PWM0_Gpio4  = ( 0 << PwmNumShift ) | ( 4 << PwmGpioShift ),
	PWM0_Gpio5  = ( 0 << PwmNumShift ) | ( 5 << PwmGpioShift ),
	PWM0_Gpio6  = ( 0 << PwmNumShift ) | ( 6 << PwmGpioShift ),
	PWM0_Gpio7  = ( 0 << PwmNumShift ) | ( 7 << PwmGpioShift ),
	PWM0_Gpio8  = ( 0 << PwmNumShift ) | ( 8 << PwmGpioShift ),
	PWM0_Gpio9  = ( 0 << PwmNumShift ) | ( 9 << PwmGpioShift ),
	PWM0_Gpio10 = ( 0 << PwmNumShift ) | ( 10 << PwmGpioShift ),
	PWM0_Gpio11 = ( 0 << PwmNumShift ) | ( 11 << PwmGpioShift ),
    ...
} PWMGpio_t;
```

### 4.3 Set Frequency and Duty Cycle

PWM Timer 0 and 1 generate a square wave where:
- **`VAL0`** = number of CPU clock cycles the output is **low**
- **`VAL1`** = number of CPU clock cycles the output is **high**
- **Period** = `VAL0 + VAL1` cycles
- **Frequency** = CPU_CLK / (VAL0 + VAL1)
- **Duty cycle** = VAL1 / (VAL0 + VAL1)

With a 75 MHz CPU clock:

| Desired Frequency | Period (cycles) | VAL0 (50% duty) | VAL1 (50% duty) |
|---|---|---|---|
| 1 kHz | 75,000 | 37,500 | 37,500 |
| 10 kHz | 7,500 | 3,750 | 3,750 |
| 100 kHz | 750 | 375 | 375 |
| 1 MHz | 75 | 37 | 38 |

### 4.4 Enable the PWM Timer and Start Output

```c
/* Configure and start PWM Timer 0 */
_PwmTimer0.VAL0 = low_cycles;   // 0x053000
_PwmTimer0.VAL1 = high_cycles;  // 0x053004
_PwmTimer0.CTL  = A_PWM_TMR_CTL__PWM_EN | A_PWM_TMR_CTL__ENABLE;
// CTL = 0x05 → bits 2 (PWM_EN) and 0 (ENABLE) set
```

To **stop** the PWM output:

```c
_PwmTimer0.CTL &= ~(A_PWM_TMR_CTL__PWM_EN | A_PWM_TMR_CTL__ENABLE);
// Clears bits 2 and 0 — timer stops, PWM output goes inactive
```

### 4.5 Code Example: 1 kHz 50% Duty Cycle on GPIO3

This complete example generates a 1 kHz square wave on GPIO3 using PWM Timer 0.

```c
#include "Gen6_1p3.h"

#define CPU_CLK_HZ      75000000u
#define TARGET_FREQ_HZ   1000u
#define DUTY_PERCENT       50u

void pwm_1khz_gpio3(void)
{
    uint32_t period_cycles = CPU_CLK_HZ / TARGET_FREQ_HZ;     // 75,000
    uint32_t high_cycles   = period_cycles * DUTY_PERCENT / 100; // 37,500
    uint32_t low_cycles    = period_cycles - high_cycles;        // 37,500

    /* 1. Configure GPIO3 as PWM output */
    _GPIO.DATA_OUT &= ~(1u << 3);          // Start low
    _GPIO.OE |= (1u << 3);                 // Output enable
    _GPIO.ALT_FUNCT |= (1u << 3);          // Alternate function

    /* 2. Route PWM0 to GPIO3 via MUX */
    _SysController.GPIO_MUX0 =
        (_SysController.GPIO_MUX0 & ~(0xFu << A_SYS_GPIO_MUX0__PWM0_SEL_SHIFT))
        | (3u << A_SYS_GPIO_MUX0__PWM0_SEL_SHIFT);

    /* 3. Set timing and start */
    _PwmTimer0.VAL0 = low_cycles;          // Low time:  37,500 cycles
    _PwmTimer0.VAL1 = high_cycles;         // High time: 37,500 cycles
    _PwmTimer0.CTL  = A_PWM_TMR_CTL__PWM_EN | A_PWM_TMR_CTL__ENABLE;
}
```

### 4.6 PWM Sequences (Animated Transitions)

The SDK's `PWM.h` API provides a higher-level abstraction for animated PWM transitions — useful for LED fade-in/fade-out effects. A `PWM_Sequence_t` defines a starting duty cycle, ending duty cycle, and how quickly to ramp between them:

```c
typedef struct PWM_Sequence_t {
    uint32_t fullCycleCount;       // Total clocks per PWM cycle (sets frequency)
    uint32_t startHighCycleCount;  // Starting high-time (duty cycle at start)
    uint32_t stopHighCycleCount;   // Ending high-time (duty cycle at end)
    uint32_t cyclesPerIteration;   // PWM cycles between each duty-cycle step
    int32_t  iterationDelta;       // Clock-cycle change per step
} PWM_Sequence_t;
```

**Example: Fade an LED from 0% to 100% over ~1 second on GPIO6:**

```c
#include "PWM.h"
#include "PwmGpio.h"

#define CPU_CLK_HZ  75000000u

/* 1 kHz base frequency, ramp from 0 to full over ~1000 steps */
static const PWM_Sequence_t fade_in = {
    .fullCycleCount      = 75000,   // 1 kHz period
    .startHighCycleCount = 0,       // Start at 0% duty
    .stopHighCycleCount  = 75000,   // End at 100% duty
    .cyclesPerIteration  = 1,       // Adjust every PWM cycle
    .iterationDelta      = 75,      // +75 clocks per step → ~1000 steps total
};

void start_led_fade_in(void)
{
    PWM_StartSequence(&fade_in, PWM0_Gpio6, false);
}

/* To fade out, call with runInReverse = true: */
void start_led_fade_out(void)
{
    PWM_StartSequence(&fade_in, PWM0_Gpio6, true);
}
```

`PWM_StartSequence()` configures the GPIO, sets up the MUX, loads the timer, and enables the PWM interrupt. The ISR (`PwmTimerIsr0`) adjusts `VAL0`/`VAL1` each iteration to ramp the duty cycle. Call `PWM_IsSequenceDone()` to check completion.

> 💡 **See also:** [Project B — Appliance Touch Panel] uses PWM sequences for LED backlight fade-in/fade-out transitions when the panel wakes on proximity detection and sleeps on inactivity. Refer to the project guide for the complete LED brightness control implementation.

**Please note that the PWM_StartSequence implementation is currently only configured for PWM0 and does not use the built-in step/ramp functionality found in PWM2, PWM3, and PWM4.**

### 4.7 Power Considerations

When the PWM timer is idle (no active sequence), you can gate its clock to save power:

```c
/* Disable PWM clock domain */
*A_SYS_CLKS_DISABLE |= A_SYS_CLKS_DISABLE__PWM;   // 0x0508C8, bit 6

/* Re-enable before starting PWM */
*A_SYS_CLKS_DISABLE &= ~A_SYS_CLKS_DISABLE__PWM;
```

The `PWM_IsPwmActive()` function returns `false` when no PWM output is running, which the power manager can use to decide whether to gate the PWM clock.

For full register details on the PWM timers, see Dev Spec sections covering the PWM Controller (base `0x053000`) and the System Controller GPIO MUX0 register (`0x050810`).

---

## Section 5: UART

### 5.1 Overview

The Gen6 provides two independent UART peripherals — UART0 and UART1 — with identical register layouts. Both support:

- Baud rates from a few hundred bps up to several Mbps (limited by CPU clock and GPIO drive strength)
- 7 or 8 data bits, 1 or 2 stop bits, none/even/odd parity
- Independent TX and RX 4-byte-deep hardware FIFOs with almost-empty / almost-full threshold interrupts
- DMA transfer via the Data Flow Controller (base `0x054000`)

| | UART0 | UART1 |
|---|---|---|
| Base address | `0x04D000` | `0x04E000` |
| Interrupt vector | 2 | 3 |
| DMA vector | 6 | 7 |
| Typical use | Primary debug / host comms | Secondary / application |

The TX and RX lines are routed to GPIO pins via `GPIO_MUX1`. Any GPIO0–GPIO9 can carry a UART signal (TX is output-capable; RX is input-capable on GPIO0–GPIO17).

#### UART Register Summary

The offset layout is identical for UART0 and UART1; only the base address differs.

| Register | UART0 Address | UART1 Address | Description |
|---|---|---|---|
| `TXDATA` | `0x04D000` | `0x04E000` | Write byte to TX FIFO |
| `RXDATA` | `0x04D004` | `0x04E004` | Read byte from RX FIFO |
| `STATUS` | `0x04D008` | `0x04E008` | TX/RX FIFO status flags |
| `CONTROL` | `0x04D00C` | `0x04E00C` | Baud, framing, interrupt enables |
| `CYCPERBIT` | `0x04D010` | `0x04E010` | Clock cycles per bit (sets baud rate) |
| `TXAE_THRESH` | `0x04D018` | `0x04E018` | TX almost-empty threshold |
| `RXAF_THRESH` | `0x04D01C` | `0x04E01C` | RX almost-full threshold |
| `TX_COUNT` | `0x04D030` | `0x04E030` | TX FIFO byte count |
| `RX_COUNT` | `0x04D034` | `0x04E034` | RX FIFO byte count |

#### STATUS Register Bits (`0x04D008` / `0x04E008`)

| Bit mask | Name | Meaning |
|---|---|---|
| `0x0001` | `TXE` | TX FIFO empty |
| `0x0002` | `TXF` | TX FIFO full |
| `0x0004` | `TXO` | TX FIFO overflow — **W1C** |
| `0x0008` | `RXE` | RX FIFO empty |
| `0x0010` | `RXF` | RX FIFO full |
| `0x0020` | `RXO` | RX FIFO overflow — **W1C** |
| `0x0040` | `RXP` | Received parity bit value |
| `0x0080` | `RXB` | Receive break detected — **W1C** |
| `0x0100` | `FE` | Framing error — **W1C** |
| `0x0200` | `PE` | Parity error — **W1C** |
| `0x4000` | `TXAE` | TX almost empty (at/below threshold) |
| `0x8000` | `RXAF` | RX almost full (at/above threshold) |

#### CONTROL Register Bits (`0x04D00C` / `0x04E00C`)

| Bit mask | Name | Description |
|---|---|---|
| `0x0001` | `E` | UART enable |
| `0x0002` | `SB` | Stop bits: 0 = 1 stop bit, 1 = 2 stop bits |
| `0x0004` | `DB` | Data bits: 0 = 8 bits, 1 = 7 bits |
| `0x0038` | `PB` | Parity: `0x00` = none, `0x08` = even, `0x10` = odd |
| `0x0040` | `FC` | Flow control: 0 = none, 1 = RTS/CTS |
| `0x0080` | `TXB` | Transmit break |
| `0x0100` | `TXIE` | TX FIFO interrupt enable |
| `0x0200` | `RXIE` | RX FIFO interrupt enable |
| `0x0400` | `RXBIE` | Receive-break interrupt enable |
| `0x2000` | `RF` | Reset both FIFOs |

### 5.2 Configure Baud Rate

The `CYCPERBIT` register sets the number of CPU clock cycles per serial bit. The formula is:

`CYCPERBIT = f_CPU / Baud rate`

Where `f_CPU` is the current CPU clock frequency. At the default 75 MHz:

| Baud Rate | CYCPERBIT Value | Actual Rate | Error |
|---|---|---|---|
| 9,600 | 7,812 | 9,600.6 | < 0.01% |
| 19,200 | 3,906 | 19,201 | < 0.01% |
| 57,600 | 1,302 | 57,604 | < 0.01% |
| 115,200 | 651 | 115,207 | < 0.01% |
| 230,400 | 326 | 229,938 | 0.2% |
| 460,800 | 163 | 460,123 | 0.15% |
| 1,000,000 | 75 | 1,000,000 | 0% |

**If the CPU clock is divided down** (via `A_SYS_CPUCLK`), recalculate accordingly. The `UartLib` driver does this automatically:

```c
uint32_t systemClock = 75000000u / (_SysController.CPUCLK & A_SYS_CPUCLK__CPUCLK_CFG_MASK);
ctx->hw->cycles_per_bit = systemClock / targetBaudRate;
```

### 5.3 Initialize UART with the UartLib Driver

The `UartLib` driver (in `Environment/Gen6/Platform/`) handles MUX configuration, GPIO setup, baud rate calculation, and ring-buffer-backed ISR operation. **Using it is the recommended approach.**

**Example: Initialize UART0 at 115,200 baud on GPIO9 (TX) and GPIO8 (RX).**

```c
#include "UartLib.h"
#include "GenericRingBuffer.h"

/* Allocate ring buffers for TX and RX */
static uint8_t txBuf[128];
static uint8_t rxBuf[128];
static RingBuffer txRingBuf;
static RingBuffer rxRingBuf;

static UartInstance uart0;

void uart_init(void)
{
    rb_init(&txRingBuf, txBuf, sizeof(txBuf));
    rb_init(&rxRingBuf, rxBuf, sizeof(rxBuf));

    UartSetup_t setup = {
        .targetBaudRate = 115200,
        .bitsPerByte    = Bits_8,
        .stopBits       = StopBits_1,
        .parity         = Parity_None,
    };

    uart0 = UartInit(
        0,              // UART0
        9,              // TX → GPIO9
        8,              // RX → GPIO8
        &txRingBuf,
        &rxRingBuf,
        &setup
    );
}
```

`UartInit` performs all of the following internally:
1. Sets GPIO9 as output and GPIO8 as input
2. Sets the `ALT_FUNCT` bit on both pins
3. Writes the GPIO numbers into `GPIO_MUX1` (bits 0–7 for UART0 Tx/Rx)
4. Calculates and writes `CYCPERBIT`
5. Writes the `CONTROL` register (enable + framing + RX interrupt)

### 5.4 Transmit a Byte / Transmit a Buffer

```c
/* Send a single byte */
UartSendByte(uart0, 'A');

/* Send a buffer */
uint8_t msg[] = "Hello Gen6!\r\n";
UartSendBuffer(uart0, msg, sizeof(msg) - 1);
```

When a TX ring buffer is provided to `UartInit`, `UartSendByte` writes to the ring buffer and enables the TX interrupt. The ISR drains the ring buffer into the hardware FIFO as space becomes available. `UartSendBufferNoBlock` returns `false` (without sending anything) if there is not enough ring buffer space for the entire payload — useful in time-critical contexts.

**Polling transmit (no ring buffer):** Pass `NULL` for `txBuffer` in `UartInit`. `UartSendByte` then spins on the TX FIFO full flag:

```c
/* Polling transmit — blocks until FIFO accepts the byte */
while (_uart0.status & A_UART_STATUS__TXF);  // 0x04D008, bit 1
_uart0.tx_data = byte;                        // 0x04D000
```

### 5.5 Receive a Byte

**Polling:**

```c
/* Wait until RX FIFO has data, then read */
while (_uart0.status & A_UART_STATUS__RXE);   // 0x04D008, bit 3 — wait until not empty
uint8_t data = (uint8_t)_uart0.rx_data;       // 0x04D004
```

**Interrupt-driven (via ring buffer):** When `UartInit` is called with a non-NULL `rxBuffer`, received bytes are automatically stored in the ring buffer by the UART ISR. Read them out at any time:

```c
uint8_t data;
if (!rb_is_empty(&rxRingBuf))
{
    rb_read(&rxRingBuf, &data, 1, true);
    /* process data */
}
```

### 5.6 FIFO Management

Each UART has a 4-byte deep TX FIFO and a 4-byte deep RX FIFO. The almost-empty / almost-full thresholds trigger interrupt flags to help manage throughput:

```c
/* Set TX almost-empty threshold (interrupt when ≤ 1 byte remains in TX FIFO) */
_uart0.txae_thresh = 1;     // A_UART0_TXAE_THRESH at 0x04D018

/* Set RX almost-full threshold (interrupt when ≥ 3 bytes in RX FIFO) */
_uart0.rxaf_thresh = 3;     // A_UART0_RXAF_THRESH at 0x04D01C
```

To clear sticky error flags after an overflow or framing error (all are W1C):

```c
/* Clear all error/overflow bits — write 1 to each error bit position */
_uart0.status = A_UART_STATUS__TXO | A_UART_STATUS__RXO |
                A_UART_STATUS__RXB | A_UART_STATUS__FE | A_UART_STATUS__PE;
```

**Reset FIFOs** (e.g., after an overflow condition):

```c
_uart0.control |= A_UART_CONTROL__RF;   // 0x04D00C, bit 13 — clears both FIFOs
```

### 5.7 Code Example: printf-Style Debug Output

The SDK provides a `DebugPrintf` facility that routes formatted output over both UART and HID serial simultaneously. This is the standard debug output mechanism used in the reference projects.

**Setup in `main.c`:**

```c
#include "DebugPrintf.h"

/* After HID init: */
hHID = InitHidAndReportHandlers(NULL);
DebugPrintf_Init(hHID);
```

**Usage anywhere in application code:**

```c
#include "DebugPrintf.h"

DEBUG_PRINTF("Timestamp: %lu\n", Cirque_GetTimestampUs());
DEBUG_PRINTF("ADC result[0] = %d\n", (int16_t)_AFE.ADC_RESULT[0]);
```

`DEBUG_PRINTF` compiles to a no-op when `DEBUG_PRINTF_ENABLED = 0` (the default when `NDEBUG` is defined), so it imposes zero overhead in release builds.

**Direct register-level transmit (no SDK dependencies):**

If you need raw UART output without the SDK overhead — for example during early bring-up before HID is initialized — write directly to the UART registers:

```c
#include "Gen6_1p3.h"

#define MEM_WRITE(addr, val)  (*(addr) = (val))
#define MEM_READ(addr)        (*(addr))

static void uart_send_char(char c)
{
    while (MEM_READ(A_UART0_STATUS) & A_UART_STATUS__TXF); // wait for TX FIFO space
    MEM_WRITE(A_UART0_TXDATA, (uint8_t)c);
}

static void uart_send_string(const char *s)
{
    while (*s) uart_send_char(*s++);
}

void uart_early_init_115200(void)
{
    /* GPIO9=TX, GPIO8=RX; MUX already set by UartInit or manually */
    MEM_WRITE(A_UART0_CYCPERBIT, 651);                                   // 115,200 baud @ 75 MHz
    MEM_WRITE(A_UART0_CONTROL, A_UART_CONTROL__E | A_UART_CONTROL__PB_NONE); // Enable, 8N1
}
```

> 💡 **See also:** [Project A — Level & Proximity Sensing] uses `DEBUG_PRINTF` to stream raw electrode measurement values and status strings over UART0, visible in any serial terminal at 115,200 baud. Refer to the project guide for the complete debug output configuration.

For full register details on the UART peripherals, see Dev Spec sections covering UART0 (base `0x04D000`) and UART1 (base `0x04E000`).

---

## Section 6: I²C — Client (Peripheral) Mode

### 6.1 Overview

The Gen6 I²C Client block (base `0x052800`) implements the peripheral (slave) side of the I²C bus. The Gen6 uses this block as its primary interface to a host MCU — the host sends commands and reads touch or sensor data over I²C, with the Gen6 acting as the peripheral device.

Capabilities:
- Standard-mode (100 kHz), Fast-mode (400 kHz), and Fast-mode Plus (1 MHz)
- 7-bit slave address, configurable at runtime
- Optional **alternate address** (second address that the peripheral responds to)
- Interrupt-driven operation — the hardware stretches SCL while the ISR runs
- Integrated with the DMA controller for large transfers

The I²C Client uses separate GPIO pins from the I²C Host. The SCL and SDA lines are assigned via `GPIO_MUX1` (bits 16–23) and must be configured as open-drain inputs with alternate function enabled.

#### I²C Client Register Summary

| Register | Address | Description |
|---|---|---|
| `CTL` | `0x052800` | Control: enable, reset, bus state, filter |
| `SLV_ADDR` | `0x052804` | 7-bit slave address (bits 6:0) |
| `RXD` | `0x052808` | Received data byte (read after `RX_DATA` flag) |
| `TXD` | `0x05280C` | Transmit data byte (write before releasing clock stretch) |
| `FLAG` | `0x052810` | Event flags (read to check; write to clear) |
| `IRQ_MASK` | `0x052814` | Interrupt enable mask |
| `FLAG_CLR` | `0x052818` | Write any value to clear all flags |
| `MODE` | `0x05281C` | Fast-mode Plus enable |
| `ALT_ADDR` | `0x052820` | Alternate slave address and enable |
| `IRQ_QUEUE` | `0x052824` | History of interrupt sources (diagnostic) |

#### CTL Register Bits (`0x052800`)

| Bit mask | Name | Description |
|---|---|---|
| `0x0001` | `EN` | I²C Client enable |
| `0x0002` | `RST` | Reset I²C state machine |
| `0x0004` | `IRQ` | Interrupt pending (read-only) |
| `0x0008` | `BUSY` | Bus is busy (read-only) |
| `0x0010` | `SDA_man_lo` | Manually force SDA low |
| `0x0020` | `SDA_VAL` | Current SDA line state (read-only) |
| `0x0040` | `SCL_man_lo` | Manually force SCL low |
| `0x0080` | `SCL_VAL` | Current SCL line state (read-only) |
| `0x0100` | `SDA_dly_out_en` | Enable SDA output delay |
| `0x0200–0x0600` | `SCL_filter_sel` | SCL glitch filter: 0/50/100/150 ns |
| `0x0800–0x1800` | `SDA_filter_sel` | SDA glitch filter: 0/50/100/150 ns |

#### FLAG Register Bits (`0x052810`)

The hardware sets these bits and holds SCL low (clock stretch) for flags marked with ⏸. Your ISR must write back the received `FLAG` value to release the clock stretch and allow the transaction to continue.

| Bit mask | Name | SCL stretch? | Description |
|---|---|---|---|
| `0x0001` | `NACK` | No | Master sent NACK to last TX byte |
| `0x0002` | `START` | No | START or repeated START condition |
| `0x0004` | `ADDR` | ⏸ Yes | Address match — byte in `RXD` is address + R/W bit |
| `0x0008` | `RX_DATA` | ⏸ Yes | Byte received — byte in `RXD` |
| `0x0010` | `TX_DATA` | ⏸ Yes | Master wants next TX byte — load `TXD` |
| `0x0020` | `STOP` | No | STOP condition |
| `0x0040` | `ALT_ADDR` | ⏸ Yes | Alternate address match |

**Critical:** For flags that stretch SCL (`ADDR`, `RX_DATA`, `TX_DATA`, `ALT_ADDR`), you must write the `FLAG` register value back before the ISR exits. Writing clears the handled flags and releases the clock stretch. Do not use `FLAG_CLR` for these — it clears all flags atomically and may lose concurrent events.

### 6.2 Set the Device I²C Address

Write the 7-bit address to bits 6:0 of `SLV_ADDR`. The hardware will respond to any I²C transaction addressed to this value.

```c
/* Set I²C address to 0x2C */
_I2cSlave.SLV_ADDR = 0x2C;    // 0x052804, bits 6:0
```

The default I²C address used by the Gen6 bootloader and reference projects is `0x2C`. You configure your project's address in `build-config.ps1` and `BL_header.c`, where it is stored in the image header and retrieved by `BL_get_I2C_config()` at startup.

**IMPORTANT - Cirque's software and hardware tools assume address 0x2C by default, customers should highly consider using ALT_ADDR (see Section 6.7) if they desire a different I2C address**

### 6.3 Enable the I²C Client Peripheral

```c
/* Assign I²C pins via GPIO MUX — SCL → GPIO4, SDA → GPIO5 */
_GPIO.ALT_FUNCT |= (1u << 4) | (1u << 5);
_GPIO.IE        |= (1u << 4) | (1u << 5);   // Input enable
_GPIO.OD        |= (1u << 4) | (1u << 5);   // Open-drain

uint32_t mux1 = _SysController.GPIO_MUX1;
mux1 &= ~((0xFu << A_SYS_GPIO_MUX1__I2Cs_SCL_SEL_SHIFT) | // Clear current I2C SCL/SDA selections
          (0xFu << A_SYS_GPIO_MUX1__I2Cs_SDA_SEL_SHIFT));
mux1 |= (4u << A_SYS_GPIO_MUX1__I2Cs_SCL_SEL_SHIFT) |     // Assign GPIO4 to I2C Client SCL
        (5u << A_SYS_GPIO_MUX1__I2Cs_SDA_SEL_SHIFT);      // Assign GPIO5 to I2C Client SDA
_SysController.GPIO_MUX1 = mux1;

/* Configure I²C Client hardware */
_I2cSlave.CTL    &= ~A_I2C_CTL__EN;          // Disable before configuring
_I2cSlave.TXD     = 0xFF;                     // Default TX byte (SDA high)
_I2cSlave.SLV_ADDR = 0x2C;                   // 7-bit address
_I2cSlave.MODE    = A_I2C_MODE__FMP_EN;       // Fast-mode Plus (1 MHz) — omit for 400 kHz
_I2cSlave.IRQ_MASK = A_I2C_IRQ_MASK__START | A_I2C_IRQ_MASK__STOP; // Unmask after address match
(void)_I2cSlave.FLAG_CLR;                     // Clear any stale flags
_I2cSlave.CTL    |= A_I2C_CTL__EN;           // Enable
```

**Note on `IRQ_MASK`:** The reference driver masks the `START` and `STOP` interrupts by default and only unmasks `STOP` after an address match. This avoids unnecessary ISR overhead on every bus START condition while idle.

### 6.4 Handle an Incoming Write Transaction (Host → Gen6)

A host write transaction delivers bytes to the Gen6. The ISR receives each byte sequentially:

1. `ADDR` flag fires → `RXD` contains the address byte (LSB = 0 for write). Set up write state.
2. `RX_DATA` flag fires for each subsequent byte → `RXD` holds the data byte.
3. `STOP` flag fires → transaction complete, process the received buffer.

```c
/* Simplified write transaction handler (inside I²C ISR) */
void handle_i2c_write_flags(uint8_t flags, uint8_t rxd)
{
    if (flags & A_I2C_FLAG__ADDR)
    {
        /* Address match for a write — (rxd & 0x01) == 0 */
        rx_index = 0;
        rx_valid = 0;
        /* Unmask STOP so we get called when the transaction ends */
        _I2cSlave.IRQ_MASK &= ~A_I2C_IRQ_MASK__STOP;
    }

    if (flags & A_I2C_FLAG__RX_DATA)
    {
        if (rx_index < sizeof(rx_buffer))
            rx_buffer[rx_index++] = rxd;
        rx_valid = rx_index;
    }

    if (flags & A_I2C_FLAG__STOP)
    {
        /* Full packet received — process rx_buffer[0..rx_valid-1] */
        process_received_packet(rx_buffer, rx_valid);
        _I2cSlave.IRQ_MASK = A_I2C_IRQ_MASK__START | A_I2C_IRQ_MASK__STOP; // Re-mask STOP
    }

    /* Release clock stretch by clearing handled flags */
    _I2cSlave.FLAG = flags;
}
```

### 6.5 Handle an Incoming Read Transaction (Host reads from Gen6)

A host read transaction requests data from the Gen6. The ISR must pre-load `TXD` with the next outgoing byte while SCL is stretched on each `TX_DATA` event:

1. `ADDR` flag fires → `RXD` contains address byte with LSB = 1 (read). Call your data-provider callback to get the outgoing buffer, load the first byte into `TXD`.
2. `TX_DATA` flag fires for each subsequent byte the host clocks out. If the master ACKs, load the next byte. If `NACK` is set alongside `TX_DATA`, the host has ended the read.
3. `STOP` flag fires → transaction complete.

```c
/* Simplified read transaction handler (inside I²C ISR) */
static const uint8_t *tx_buf;
static uint16_t tx_len;
static uint16_t tx_index;

void handle_i2c_read_flags(uint8_t flags, uint8_t rxd)
{
    if (flags & A_I2C_FLAG__ADDR)
    {
        /* Address match for a read — (rxd & 0x01) == 1 */
        tx_index = 0;
        get_read_data(&tx_buf, &tx_len);   // Your callback fills tx_buf/tx_len

        /* Load the first byte before releasing clock stretch */
        _I2cSlave.TXD = (tx_index < tx_len) ? tx_buf[tx_index++] : 0xA5;
        _I2cSlave.IRQ_MASK &= ~A_I2C_IRQ_MASK__STOP;
    }

    if (flags & A_I2C_FLAG__TX_DATA)
    {
        if (!(flags & A_I2C_FLAG__NACK))
        {
            /* Master ACK'd the last byte — load the next one */
            _I2cSlave.TXD = (tx_index < tx_len) ? tx_buf[tx_index++] : 0xA5;
        }
        /* If NACK set, master is done — no more bytes needed */
    }

    if (flags & A_I2C_FLAG__STOP)
    {
        _I2cSlave.IRQ_MASK = A_I2C_IRQ_MASK__START | A_I2C_IRQ_MASK__STOP;
    }

    _I2cSlave.FLAG = flags;   // Release clock stretch
}
```

**Default idle TX byte:** The reference driver pre-loads `TXD` with `0xA5` (not `0x00`) after initialization and whenever the buffer is exhausted. This is intentional — it provides a recognizable sentinel value on the bus when the Gen6 has nothing to send.

### 6.6 Complete ISR Structure

The actual `I2cSlaveIsr` registered with the bootloader interrupt table ties the above together. Key points from the reference implementation:

```c
void __attribute__((interrupt)) I2cSlaveIsr(void)
{
    /* Read flags and RXD simultaneously before any processing */
    uint8_t raw_flags    = _I2cSlave.FLAG;
    uint8_t receive_data = (uint8_t)_I2cSlave.RXD;

    /* STOP: report buffered write data to application layer */
    if (raw_flags & A_I2C_FLAG__STOP) { /* ... WriteCallback() ... */ }

    /* ADDR: start of new transaction — determine direction */
    if (raw_flags & A_I2C_FLAG__ADDR) { /* ... ReadCallback() or write setup ... */ }

    /* RX_DATA / TX_DATA: per-byte data exchange */
    else if (raw_flags & (A_I2C_FLAG__RX_DATA | A_I2C_FLAG__TX_DATA)) { /* ... */ }

    /* Clear handled flags — releases SCL stretch */
    _I2cSlave.FLAG = raw_flags;

    esi_interrupt_acknowledge(VectorNumber_Vi2cSlave);  // Vector 12
}
```

**ISR timing constraint:** The Gen6 I²C Client stretches SCL from the moment a flag-generating event occurs until your ISR writes back to the `FLAG` register. You must complete any required work (reading `RXD`, writing `TXD`, updating state) before writing `FLAG`. Do not call blocking functions or perform flash operations inside the ISR.

### 6.7 Alternate Address

The Gen6 I²C Client can respond to a second 7-bit address simultaneously. This is useful for systems where the Gen6 needs to appear at two addresses (e.g., HID descriptor address vs. data address).

```c
/* Enable alternate address 0x2D */
_I2cSlave.ALT_ADDR = A_I2C_ALT_ADDR__ALT_ADDR_EN | (0x2D & A_I2C_ALT_ADDR__ALT_ADDR_MASK);
// 0x052820 — bit 7 = enable, bits 6:0 = address
```

When the alternate address is matched, the `ALT_ADDR` flag fires (instead of `ADDR`) in the ISR. Enable it in `IRQ_MASK` the same way:

```c
_I2cSlave.IRQ_MASK &= ~A_I2C_IRQ_MASK__ALT_ADDR;
```

### 6.8 Fast-Mode Plus

To operate at 1 MHz (Fast-mode Plus), set the `FMP_EN` bit in the `MODE` register. This requires:
- External pull-up resistors of ≤ 2.2 kΩ on SDA and SCL
- The `I2C_FAST_MODE_PLUS = 1` compiler define set in `build-config.ps1`

```c
_I2cSlave.MODE = A_I2C_MODE__FMP_EN;    // 0x05281C, bit 0
```

### 6.9 Code Example: Simple Register-Map I²C Peripheral

This example implements a minimal register-map device — the host writes a register address followed by data bytes, and reads return the current register value.

```c
#include "Gen6_1p3.h"
#include <esirisc/interrupt.h>

#define I2C_ADDR 0x2C
#define NUM_REGS 8

static uint8_t reg_map[NUM_REGS] = {0};
static uint8_t rx_buf[16];
static uint8_t rx_count;
static uint8_t read_addr;

static osStatus on_write(void *ctx, uint8_t *data, uint16_t len)
{
    if (len >= 1) read_addr = data[0];       // First byte is register address
    if (len >= 2) reg_map[data[0] % NUM_REGS] = data[1];
    return osOK;
}

static osStatus on_read(void *ctx, const uint8_t **data, uint16_t *len, bool *more)
{
    *data = &reg_map[read_addr % NUM_REGS];
    *len  = 1;
    *more = false;
    return osOK;
}

static osStatus on_read_done(void *ctx, uint16_t bytes_sent)
{
    return osOK;
}

void i2c_regmap_init(void)
{
    static uint8_t rx_buffer[32];

    /* GPIO mux: SCL → GPIO4, SDA → GPIO5 */
    _GPIO.ALT_FUNCT |= (1u << 4) | (1u << 5);
    _GPIO.IE        |= (1u << 4) | (1u << 5);
    _GPIO.OD        |= (1u << 4) | (1u << 5);
    uint32_t mux1 = _SysController.GPIO_MUX1;
    mux1 = (mux1 & ~((0xFu << A_SYS_GPIO_MUX1__I2Cs_SCL_SEL_SHIFT) |
                     (0xFu << A_SYS_GPIO_MUX1__I2Cs_SDA_SEL_SHIFT)))
         | (4u << A_SYS_GPIO_MUX1__I2Cs_SCL_SEL_SHIFT)
         | (5u << A_SYS_GPIO_MUX1__I2Cs_SDA_SEL_SHIFT);
    _SysController.GPIO_MUX1 = mux1;

    I2c_InitData_t init = {
        .i2cHwInstance  = 0,
        .i2cAddress     = I2C_ADDR,
        .callbackParam  = NULL,
        .WriteCallback  = on_write,
        .ReadCallback   = on_read,
        .ReadDoneCallback = on_read_done,
        .bufferSize     = sizeof(rx_buffer),
        .receiveBuffer  = rx_buffer,
    };
    I2c_Init(&init);
}
```

> 💡 **See also:** [Project B — Appliance Touch Panel] configures the Gen6 as an I²C peripheral device, where the host MCU reads button state, slider position, and proximity data using a register-map protocol over this exact I²C Client interface. Refer to the project guide for the complete transaction protocol and register map definition.

For full register details on the I²C Client, see Dev Spec sections covering the I²C Slave Controller (base `0x052800`).

---

## Section 7: I²C — Host (Controller) Mode

### 7.1 Overview

The Gen6 I²C Host block (base address `0x04F000`) implements the controller side of the I²C bus, allowing the Gen6 to initiate transactions to external peripheral devices — LED drivers, sensors, ADCs, EEPROMs, or any other I²C peripheral on the board.

Capabilities:
- Standard-mode (100 kHz) and Fast-mode (400 kHz)
- 7-bit addressing
- Write, read, and combined write-then-read (repeated START) transactions
- Interrupt-driven ISR (vector 16) for asynchronous operation
- Separate GPIO pins from the I²C Client block — both can be active simultaneously

The I²C Host SCL and SDA pins are assigned via `GPIO_MUX1` (bits 24–31) and must be configured as open-drain with pull-ups.

#### I²C Host Register Summary

| Register | Address | Description |
|---|---|---|
| `TXD` | `0x04F000` | Transmit data FIFO |
| `RXD` | `0x04F004` | Receive data FIFO |
| `STAT` | `0x04F008` | Status flags |
| `CTRL` | `0x04F00C` | Control register |
| `CYCLES` | `0x04F010` | System clock cycles per I²C bit (sets speed) |
| `ADDR` | `0x04F014` | Target device address (7-bit) |
| `TX_HLD_CYC` | `0x04F018` | Transmit hold time (cycles) |
| `RX_HLD_CYC` | `0x04F01C` | Receive hold time (cycles) |
| `FLTR_CYC` | `0x04F020` | Input glitch filter (cycles) |
| `TXAE_THRSH` | `0x04F024` | TX almost-empty threshold |
| `RXAF_THRSH` | `0x04F028` | RX almost-full threshold |
| `TX_CNT` | `0x04F02C` | TX FIFO byte count |
| `RX_CNT` | `0x04F030` | RX FIFO byte count |

### 7.2 Configure I²C Host Clock Rate

The `CYCLES` register holds the number of system clock cycles per I²C bit period. At 75 MHz CPU clock:

| I²C Mode | Bus Speed | CYCLES Value |
|---|---|---|
| Standard | 100 kHz | 750 |
| Fast | 400 kHz | 188 |

The `I2cMasterHw_Init()` driver function calculates and sets `CYCLES` automatically based on the current CPU clock divider:

```c
esi_i2c_set_mode(&_i2c_master,
    75000000u / (_SysController.CPUCLK & A_SYS_CPUCLK__CPUCLK_CFG_MASK),
    ESI_I2C_MODE_FAST);
// Writes CYCLES = f_CPU / 400,000 → address 0x04F010
```

Call `I2cMasterHw_SetSpeed(busSpeedInHz)` at runtime to switch between modes without re-initializing the block.

### 7.3 Initialize the I²C Host

Call `I2cMasterHw_Init()` once during startup. It performs the full GPIO and hardware setup:

```c
#include "I2cMasterHw.h"

/* In your init sequence, after GPIOs_Setup() */
I2cMasterHw_Init();
```

Internally, `I2cMasterHw_Init()` does the following — shown here for reference if you need to replicate it for a custom driver:

```c
/* Configure GPIO pins — open-drain with pull-downs (external pull-ups required) */
_GPIO.IE       |= (1u << I2C_MASTER_SCL_ICIO) | (1u << I2C_MASTER_SDA_ICIO);
_GPIO.DATA_OUT |= (1u << I2C_MASTER_SCL_ICIO) | (1u << I2C_MASTER_SDA_ICIO);
_GPIO.PULL_EN  |= (1u << I2C_MASTER_SCL_ICIO) | (1u << I2C_MASTER_SDA_ICIO);
_GPIO.PULL_POL &= ~((1u << I2C_MASTER_SCL_ICIO) | (1u << I2C_MASTER_SDA_ICIO));

/* Assign GPIO pins to I²C Host via MUX1 */
_SysController.GPIO_MUX1 =
    (_SysController.GPIO_MUX1
     & ~((A_SYS_GPIO_MUX1__SEL_MASK << A_SYS_GPIO_MUX1__I2Cm_SCL_SEL_SHIFT)
       | (A_SYS_GPIO_MUX1__SEL_MASK << A_SYS_GPIO_MUX1__I2Cm_SDA_SEL_SHIFT)))
    | (I2C_MASTER_SCL_ICIO << A_SYS_GPIO_MUX1__I2Cm_SCL_SEL_SHIFT)
    | (I2C_MASTER_SDA_ICIO << A_SYS_GPIO_MUX1__I2Cm_SDA_SEL_SHIFT);

_GPIO.ALT_FUNCT |= (1u << I2C_MASTER_SCL_ICIO) | (1u << I2C_MASTER_SDA_ICIO);
_GPIO.OD        |= (1u << I2C_MASTER_SCL_ICIO) | (1u << I2C_MASTER_SDA_ICIO);

/* Reset and configure the I²C Master block */
_i2c_master.control = ESI_I2C_MASTER | ESI_I2C_RESET_FSM;
esi_i2c_reset_fifos(&_i2c_master);
esi_i2c_set_mode(&_i2c_master, f_cpu, ESI_I2C_MODE_FAST);  // 400 kHz
_i2c_master.filter_cycles = 2;
_i2c_master.status = 0xFFFF;    // Clear all status flags
```

**IMPORTANT - `I2C_MASTER_SCL_ICIO` and `I2C_MASTER_SDA_ICIO` are defined in `ProjectConfig.h` for each project — set them to the GPIO pin numbers assigned to I²C Host SCL and SDA on your PCB.**

### 7.4 Perform a Write Transaction

To write bytes to an external device, call `I2cMasterHw_Transact()` with a write buffer and `NULL` for the read buffer:

```c
#include "I2cMasterHw.h"

/* Write 2 bytes to device at address 0x60 */
uint8_t tx_data[2] = { 0x01, 0xFF };  // e.g., register 0x01, value 0xFF

Cirque_Status_t result = I2cMasterHw_Transact(
    0x60,           // 7-bit slave address
    tx_data,        // write buffer
    sizeof(tx_data),// bytes to write
    NULL,           // no read
    0               // read length = 0
);

if (result != Cirque_OK)
{
    /* Handle error — bus busy, NACK, etc. */
}
```

The function generates: START → address+W → tx_data[0] → tx_data[1] → STOP.

### 7.5 Perform a Read Transaction

To read bytes from an external device, pass `NULL` for the write buffer:

```c
uint8_t rx_buf[4];

Cirque_Status_t result = I2cMasterHw_Transact(
    0x60,           // 7-bit slave address
    NULL,           // no write
    0,
    rx_buf,         // read buffer
    sizeof(rx_buf)  // bytes to read
);
```

The function generates: START → address+R → rx_buf[0] ← … rx_buf[3] ← NACK → STOP.

### 7.6 Combined Write-Then-Read (Repeated START)

Many I²C devices require a register-address write followed immediately by a read without a STOP in between (a "repeated start" or "restart" transaction). Pass both buffers to perform this automatically:

```c
uint8_t reg_addr = 0x05;      // Register to read
uint8_t rx_buf[2];

Cirque_Status_t result = I2cMasterHw_Transact(
    0x60,           // 7-bit slave address
    &reg_addr,      // write: register address
    1,
    rx_buf,         // read: register value(s)
    sizeof(rx_buf)
);
```

The function generates: START → address+W → reg_addr → RESTART → address+R → rx_buf[0] ← rx_buf[1] ← NACK → STOP.

This is the most common pattern for register-map I²C peripherals. The `LedControl_PCA9532` driver in the SDK uses exactly this pattern to configure the PCA9532 LED driver IC used in Project B.

### 7.7 Using the Internal Buffer Variant

`I2cMasterHw_Transact_InternalBuffer()` copies the write data into an internal 60-byte buffer before transmitting. Use this when you need to pass a stack-allocated or temporary write buffer — the ISR-driven TX path requires the buffer to remain valid through the full transaction, and this variant handles that for you:

```c
/* Safe with stack-allocated buffers */
uint8_t cmd[] = { 0x00, 0xAA, 0x55 };

I2cMasterHw_Transact_InternalBuffer(0x60, cmd, sizeof(cmd), NULL, 0);
```

For write buffers larger than 60 bytes, use `I2cMasterHw_Transact()` with a statically or heap-allocated buffer that outlives the transaction.

### 7.8 Error Handling

`I2cMasterHw_Transact()` returns immediately with `Cirque_ErrorResource` if the bus or controller is already busy. Poll the status before retrying:

```c
Cirque_Status_t result;
uint8_t attempts = 0;

do {
    result = I2cMasterHw_Transact(addr, tx, tx_len, rx, rx_len);
    if (result == Cirque_ErrorResource)
        Platform_SpinWait(1);   // Wait 1 ms, then retry
} while (result == Cirque_ErrorResource && ++attempts < 5);
```

To check the current controller state:

```c
I2cMasterStatus_t status = I2cMasterHw_GetStatus();
// I2cMStatus_Idle      — ready for a new transaction
// I2cMStatus_Busy_Tx   — transmitting
// I2cMStatus_Busy_Rx   — receiving
// I2cMStatus_Error     — error condition, may need reset
```

If the bus becomes stuck (external device holding SDA low), `I2cMasterHw_Init()` can be called again to reset the block without disturbing other peripherals.

### 7.9 Code Example: Read a Register from an External I²C Sensor

This complete example reads 2 bytes from register `0x00` of a hypothetical I²C sensor at address `0x48`.

```c
#include "I2cMasterHw.h"
#include "Gen6_1p3.h"

#define SENSOR_ADDR 0x48
#define SENSOR_REG  0x00

bool read_sensor(int16_t *result_out)
{
    uint8_t reg = SENSOR_REG;
    uint8_t raw[2];

    Cirque_Status_t status = I2cMasterHw_Transact(
        SENSOR_ADDR,
        &reg, 1,    // write register address
        raw, 2      // read 2 result bytes
    );

    if (status != Cirque_OK) return false;

    /* Combine MSB and LSB (big-endian, as most sensors output) */
    *result_out = (int16_t)((raw[0] << 8) | raw[1]);
    return true;
}
```

> 💡 **See also:** [Project B — Appliance Touch Panel] uses the I²C Host in exactly this pattern to configure and control a PCA9532 LED driver IC — writing PWM period, duty cycle, and LED selector registers to control the panel's button backlight. Refer to the project guide for the complete LED driver initialization and control sequence.

For full register details on the I²C Host, see Dev Spec sections covering the I²C Master Controller (base `0x04F000`).

---

## Section 8: Capacitive Sensing — Core Concepts

### 8.1 What the Gen6 AFE Measures

Capacitive sensing is based on the fundamental relationship Q = C × V: a capacitor 
stores charge (Q) proportional to its capacitance (C) and the voltage (V) applied 
to it. The Gen6 AFE measures this charge with a sigma-delta ADC.

When you apply a known voltage stimulus to an electrode and measure the charge collected, you can compute the electrode's effective capacitance. When an external object (a finger, water, a stud behind drywall) comes near the electrode, it changes that capacitance — and therefore changes the ADC result. Your firmware detects this change and infers the object's presence, position, or physical property.

The Gen6 AFE achieves very high resolution — the sigma-delta ADC with decimation filtering can resolve sub-femtofarad changes — making it sensitive enough to detect dielectric materials through several millimeters of non-conductive barrier.

### 8.2 Mutual Capacitance vs. Self-Capacitance

The Gen6 supports two fundamental sensing modes, and choosing between them is the most important early design decision.

#### Mutual Capacitance (V2V between TX and RX)

Two distinct electrodes are used: a **TX** electrode that drives a voltage stimulus, and an **RX** electrode that collects the charge coupled across the gap between them. The ADC measures the charge on the RX pin.

- **How detection works:** When a finger touches the surface above the TX–RX pair, it shunts some of the coupled charge to ground, reducing the charge seen at RX. The ADC result decreases.
- **Best for:** Touchpads, touchscreens, physical sliders and rotaries — any application where your electrodes form a grid and you want to identify which specific cell is touched.
- **Signal polarity:** Touch → signal **decreases** from baseline.

```
TX ──── stimulus ────┐
                     │ mutual capacitance
RX ──── ADC ────────┘      ← finger shunts charge to ground → ADC result drops
```

#### Self-Capacitance (Electrode to Ground)

A single electrode's capacitance to the surrounding ground plane is measured. The electrode acts as both the stimulus source and the sense element.

- **How detection works:** When a conductive or dielectric object approaches the electrode, it increases the effective capacitance between the electrode and ground. The ADC result changes.
- **Best for:** Buttons and sliders, proximity and presence detection, liquid level sensing, and material detection — applications where you need per-electrode independent sensing rather than TX/RX grid intersection.
- **Signal polarity:** Object approach → signal **increases** from baseline (for most self-cap configurations).

```
ELECTRODE ──── stimulus + ADC
               ↕ capacitance to ground
               ← water / finger / stylus changes this → ADC result changes
```

#### Mode Selection Guide

| Application | Mode | Reason |
|---|---|---|
| Touchpad, precise X/Y position | Mutual cap | Grid-based, high spatial resolution |
| Buttons/sliders | Self-cap | Single electrode per button or segement of slider, no TX required |
| Proximity / wake-on-approach | Self-cap | Single electrode per zone, no TX required |
| Liquid level in a tank | Self-cap | Electrode detects capacitance of liquid column |
| Material / stud detection through wall | Self-cap | Dielectric change detected per electrode |
| Impedance / load cell measurement | Voltage measurement mode (`vmode_en`) | Measures voltage directly rather than charge |

> 💡 **See also:** [Project A — Level & Proximity Sensing] uses self-capacitance on individual electrodes to detect a liquid column or dense material behind a non-conductive wall. [Project B — Appliance Touch Panel] uses self-capacitance for discrete button detection where each button electrode is scanned independently. Refer to the respective project guides for complete electrode layout and measurement configuration examples.

### 8.3 RXTX Pin Roles

The Gen6's electrode pins (RXTX pins) are not hardwired as TX or RX — each pin's role is programmed per-measurement by the AFE's pattern and electrode vectors. The same physical pin can be a TX driver in one measurement descriptor and an RX receiver in the next.

Each pin's role per measurement is controlled by its **E_SEL** bits across three vectors (E_SEL0 in the Pattern Vector, E_SEL1 and E_SEL3 in the Electrode Vector):

| E_SEL\[3\] | E_SEL\[2:1\] | E_SEL\[0\] | Pin Role |
|---|---|---|---|
| 0 | 00 | 0 | Driven to GND (inactive) |
| 0 | 00 | 1 | Hi-Z / Button Enabled (floating) |
| 0 | 00 | 1X | TX — inverted or in-phase with E_Toggle |
| 0 | 01 | 1 | Driven Shield (static voltage, rejects parasitic cap) |
| 0 | 01 | 10/11 | Driven Shield — toggle / ramp modes |
| 0 | 10/11 | X | RX — connected to primary ADC |
| 0 | 10/11 | 10/11 | RX Rail-Regulate modes (self-cap V2V) |

In practice:

- **Mutual cap measurement:** TX pins have E_SEL = `00_11` (in-phase TX); RX pins have E_SEL = `10_X0` (RX to primary ADC)
- **Self-cap measurement:** The electrode is set to RX Rail-Regulate mode — the pin both drives and senses simultaneously
- **Inactive pins:** Set to GND or Hi-Z to avoid interference

The **Driven Shield** mode (DS) is a key technique for self-cap sensing: unused electrodes surrounding the active electrode are driven to the same AC voltage as the active electrode, cancelling parasitic capacitance between them. This dramatically improves sensitivity in dense electrode arrays.

**IMPORTANT - The easiest way to generate measurement and electrode configurations is through Cirque's software tool TouchTools 3 (https://www.cirque.com/touchtools-3)**

### 8.4 AFE Pipeline Overview

A measurement passes through five hardware stages, each controllable by the descriptor configuration:

```
┌──────────────────────────────────────────────────────────────────────┐
│  MEASUREMENT DESCRIPTOR                                              │
│  (P_IDX, E_IDX, OS_IDX, M_IDX, R_IDX, STOP, LAST, DR, R2, ...)       │
└─────────────────────┬────────────────────────────────────────────────┘
                      │
                      ▼
┌─────────────────────────────────┐
│   1. PATTERN GENERATOR          │  • Cycles through descriptors
│   (PAT_BASE_ADDR: 0x051024)     │  • Sets electrode E_SEL states
│   Pattern Vector E_SEL bits     │  • Controls aperture, offset polarity
└─────────────────────┬───────────┘
                      │
                      ▼
┌─────────────────────────────────┐
│   2. WAVEFORM GENERATOR         │  • Generates TX stimulus timing
│   (WF_CONFIG: 0x051018)         │  • phi1_hi_cnt / phi1_low_cnt
│   (WF_START:  0x051014)         │  • Filter / waveform RAM loaded via RF_ADDR
└─────────────────────┬───────────┘
                      │
                      ▼
┌─────────────────────────────────┐
│   3. SIGMA-DELTA ADC (SDM)      │  • Integrates charge on RX electrode
│   (ADC_MEAS_CONFIG: 0x051008)   │  • cc2_vref_low/mid/high_sel sets reference
│   16 simultaneous channels      │  • ds_sd_en enables driven-shield sigma-delta
└─────────────────────┬───────────┘
                      │
                      ▼
┌─────────────────────────────────┐
│   4. DECIMATION FILTER          │  • Averages the 1-bit SDM bit-stream
│   (DEC_FILT_CFG: 0x051000)      │  • Higher OSR → better SNR, slower frame rate
│   (FILT_ACC_START: 0x051004)    │  • OSR set via MiscVector.QuantUSR / MaxTogsPerMeas
└─────────────────────┬───────────┘
                      │
                      ▼
┌─────────────────────────────────┐
│   5. RESULTS                    │  • 16-channel signed 16-bit results
│   ADC_RESULT[0..15]             │  • Read from 0x051040–0x05105C (8 registers)
│   (or AUTO_STORE → SRAM)        │  • Or DMA-copied to SRAM via AUTO_STORE bit
└─────────────────────────────────┘
```

### 8.5 Key AFE Control Registers

| Register | Address | Purpose |
|---|---|---|
| `DEC_FILT_CFG` | `0x051000` | Decimation filter configuration |
| `FILT_ACC_START` | `0x051004` | Filter accumulator start value |
| `ADC_MEAS_CONFIG` | `0x051008` | ADC measurement mode (vmode, reference voltages, driven shield) |
| `WF_START` | `0x051014` | Waveform start address in waveform RAM |
| `WF_CONFIG` | `0x051018` | Waveform generator timing (phi1 counts, FEEC/FEEM) |
| `DESC_BASE_ADDR` | `0x05101C` | Pointer to descriptor array in SRAM |
| `ELEC_BASE_ADDR` | `0x051020` | Pointer to electrode vector array |
| `PAT_BASE_ADDR` | `0x051024` | Pointer to pattern vector array |
| `RSLT_BASE_ADDR` | `0x051034` | Pointer to result storage area + matrix size |
| `RSLT2_BASE_ADDR` | `0x051038` | Alternate result storage pointer |
| `ADC_CONTROL` | `0x05103C` | Start/stop, AUTO_STORE, interrupt enable, status |
| `ADC_RESULT[0..7]` | `0x051040`–`0x05105C` | Eight 32-bit registers holding 16 signed 16-bit channel results |

#### ADC_CONTROL Register Bits (`0x05103C`)

| Bit mask | Name | Description |
|---|---|---|
| `0x00000001` | `MEAS_STRT_STP` | Write 1 to start or stop a measurement |
| `0x00000008` | `AUTO_STORE` | Automatically DMA results to SRAM on each descriptor completion |
| `0x00000010` | `INT_EN` | Enable AFE interrupt (vector 4) on measurement completion |
| `0x00000020` | `MEAS_END_INT` | Interrupt on final descriptor (`LAST=1`) only; 0 = interrupt each descriptor |
| `0x00000100` | `PAT_GEN_BUSY` | Pattern generator active (read-only) |
| `0x00000200` | `SHIFT_BUSY` | Shift register loading active (read-only) |
| `0x00000400` | `WAV_GEN_BUSY` | Waveform generator active (read-only) |
| `0x00000800` | `RSLT_RDY` | Results available in ADC_RESULT registers (read-only) |

### 8.6 Measurement Descriptor Structure

Every measurement the AFE performs is described by a `MeasEngineDescriptor_Gen6_t` — a 32-bit packed structure that tells the AFE which vectors to use, where to store results, and what to do next:

```c
typedef struct MeasEngineDescriptor_Gen6_t
{
    uint32_t P_IDX   : 6;  // Index into Pattern Vector array
    uint32_t DR      : 1;  // Assert Data Ready when done
    uint32_t R2      : 1;  // Use RSLT2_BASE_ADDR instead of RSLT_BASE_ADDR
    uint32_t E_IDX   : 3;  // Index into Electrode Vector array (gain, RX mapping)
    uint32_t P       : 1;  // Pause before this measurement
    uint32_t OS_IDX  : 6;  // Index into Offset Vector array (ADC offset comp)
    uint32_t Freq_Sync:1;  // LFSR frequency sync
    uint32_t XH      : 1;  // AND E_SEL0 with E_SEL1 (cross-electrode helper)
    uint32_t M_IDX   : 3;  // Index into Miscellaneous Vector (OSR, timing)
    uint32_t RE      : 1;  // Repeat this descriptor Repeat_Num times
    uint32_t R_IDX   : 6;  // Where in result array to store this measurement
    uint32_t STOP    : 1;  // Stop after this descriptor (don't loop)
    uint32_t LAST    : 1;  // Last in set — reload descriptor base addr
} MeasEngineDescriptor_Gen6_t;
```

A typical self-cap scan of 13 electrodes uses 13 descriptors, each pointing to a different Pattern Vector (which selects the single active electrode and puts others in Driven Shield mode), all sharing the same Electrode Vector and Offset Vector, and placing results at sequential `R_IDX` locations.

### 8.7 The CustomMeas SDK Layer (Recommended Approach)

Directly writing measurement descriptors and vectors is extremely involved and can be somewhat complex which is why we have developed **CustomMeas**. The SDK provides the **CustomMeas** abstraction layer (`CustomMeas.h`, `CustomMeas_Gen6.h`) that sits above the raw AFE registers and provides:

- A task-based measurement engine (`CustomMeas_TaskProcess()`) that calls the AFE and handles the result callback
- Up to 20 simultaneous measurement configurations (`CUSTOMMEAS_NUM_MEAS`)
- 16-channel signed 16-bit results per measurement (`Gen6_MeasurementResult_t.result[16]`)
- A background compensation engine for baseline tracking
- Persistent storage integration for calibration data
- Integration with the power manager for low-power scan scheduling

Though measurement configuration can be generated and modified manually, we have simplified the process through proprietary software tools. **Measurement configurations are generated by Cirque's TouchTools 3 software (https://www.cirque.com/touchtools-3)** and can then be placed into `MeasurementConfigs.c` within your project. From there the typical firmware flow is:

```c
/* Load the generated measurement configurations */
CustomMeas_LoadFromGenerated(&CustomMeasTaskInfo);

/* In the main loop — runs pending measurements, calls result callback */
CustomMeas_TaskProcess(&CustomMeasTaskInfo);
```

The result callback (`AppLogic_FrameCallback` in the reference projects) receives a pointer to the complete measurement results array:

```c
void AppLogic_FrameCallback(CustomMeasTaskInfo_t *pInfo)
{
    /* pInfo->pResultsArray[meas_index].result[channel] is a signed 16-bit ADC value */
    int16_t *frame = pInfo->pResultsArray[0].result;

    /* frame[0..15]: ADC results for the 16 channels of measurement 0 */
    /* A more negative value = higher capacitance = object detected */
}
```

### 8.8 Reading Raw ADC Results

Without the CustomMeas layer, poll for completion and read results directly from the hardware registers:

```c
/* Start a measurement set */
_AFE.ADC_CONTROL |= A_AFE_ADC_CONTROL__MEAS_STRT_STP;  // 0x05103C

/* Poll until the waveform generator and pattern generator are both idle */
while (_AFE.ADC_CONTROL & (A_AFE_ADC_CONTROL__PAT_GEN_BUSY |
                            A_AFE_ADC_CONTROL__WAV_GEN_BUSY))
{}

/* ADC_RESULT[n] holds two 16-bit signed results per 32-bit register:
   bits 15:0 = channel (2n), bits 31:16 = channel (2n+1) */
int16_t ch0  = (int16_t)(_AFE.ADC_RESULT[0] & 0xFFFF);
int16_t ch1  = (int16_t)(_AFE.ADC_RESULT[0] >> 16);
int16_t ch2  = (int16_t)(_AFE.ADC_RESULT[1] & 0xFFFF);
/* ... ch3 through ch15 follow the same pattern */
```

Alternatively, enable `AUTO_STORE` in `ADC_CONTROL` before starting a measurement. The AFE will automatically DMA results to the SRAM address specified in `RSLT_BASE_ADDR` after each descriptor completes, without CPU intervention:

```c
_AFE.ADC_CONTROL |= A_AFE_ADC_CONTROL__AUTO_STORE;   // Enable DMA to SRAM
_AFE.RSLT_BASE_ADDR = (uint32_t)result_buffer_ptr    // SRAM destination
                    | ((uint32_t)matrix_width << A_AFE_RSLT_BASE_ADDR__MATRIX_SIZE_SHIFT);
```

For full AFE register details, see Dev Spec sections covering the AFE Controller (base `0x051000`).
