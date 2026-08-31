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
| GPIO pins | 9 Output, 15 Input | 4 Output, 10 Input | 4 Output, 10 Input |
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

### 2.4 Building Firmware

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

### 2.5 "Hello World" — Toggle a GPIO Pin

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

### 2.6 Initialization Sequence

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
