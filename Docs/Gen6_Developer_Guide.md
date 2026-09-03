# Gen6 Capacitive-Sensing Microcontroller — Developer Guide

---

## Table of Contents

- [Section 1: Introduction](#section-1)
  - [1.1 What Is the Gen6?](#section-1-1)
  - [1.2 Chip Variants](#section-1-2)
  - [1.3 How to Use This Guide](#section-1-3)
  - [1.4 Reference Projects](#section-1-4)
  - [1.5 Key Concepts](#section-1-5)
- [Section 2: Getting Started](#section-2)
  - [2.1 Minimum Hardware Setup](#section-2-1)
  - [2.2 Firmware Project Structure and Toolchain](#section-2-2)
  - [2.3 How to Load Firmware via the I²C Bootloader](#section-2-3)
  - [2.4 TouchTools3 Workflow for CustomMeas (Recommended)](#section-2-4)
  - [2.5 Building Firmware](#section-2-5)
  - [2.6 "Hello World" — Toggle a GPIO Pin](#section-2-6)
  - [2.7 Initialization Sequence](#section-2-7)
  - [2.8 Loading Custom Firmware via TouchTools3 (BlueBoard Programmer)](#section-2-8)
- [Section 3: GPIO](#section-3)
  - [3.1 Overview](#section-3-1)
  - [3.2 Configure a Pin as Output and Drive It](#section-3-2)
  - [3.3 Configure a Pin as Input and Read Its State](#section-3-3)
  - [3.4 Pull-Up and Pull-Down Resistors](#section-3-4)
  - [3.5 Drive Strength](#section-3-5)
  - [3.6 Open-Drain Mode](#section-3-6)
  - [3.7 GPIO Interrupts](#section-3-7)
  - [3.8 Alternate Function Mux](#section-3-8)
  - [3.9 Electrode Pins as GPIO LED Drivers](#section-3-9)
  - [3.10 Disabling JTAG to Free GPIO10/GPIO11](#section-3-10)
- [Section 4: PWM](#section-4)
  - [4.1 Overview](#section-4-1)
  - [4.2 Configure a GPIO Pin as PWM Output](#section-4-2)
  - [4.3 Set Frequency and Duty Cycle](#section-4-3)
  - [4.4 Enable the PWM Timer and Start Output](#section-4-4)
  - [4.5 Code Example: 1 kHz 50% Duty Cycle on GPIO3](#section-4-5)
  - [4.6 PWM Sequences (Animated Transitions)](#section-4-6)
  - [4.7 Power Considerations](#section-4-7)
- [Section 5: UART](#section-5)
  - [5.1 Overview](#section-5-1)
  - [5.2 Configure Baud Rate](#section-5-2)
  - [5.3 Initialize UART with the UartLib Driver](#section-5-3)
  - [5.4 Transmit a Byte / Transmit a Buffer](#section-5-4)
  - [5.5 Receive a Byte](#section-5-5)
  - [5.6 FIFO Management](#section-5-6)
  - [5.7 Code Example: printf-Style Debug Output](#section-5-7)
- [Section 6: I²C — Client (Peripheral) Mode](#section-6)
  - [6.1 Overview](#section-6-1)
  - [6.2 Set the Device I²C Address](#section-6-2)
  - [6.3 Enable the I²C Client Peripheral](#section-6-3)
  - [6.4 Handle an Incoming Write Transaction (Host → Gen6)](#section-6-4)
  - [6.5 Handle an Incoming Read Transaction (Host reads from Gen6)](#section-6-5)
  - [6.6 Complete ISR Structure](#section-6-6)
  - [6.7 Alternate Address](#section-6-7)
  - [6.8 Fast-Mode Plus](#section-6-8)
  - [6.9 Code Example: Simple Register-Map I²C Peripheral](#section-6-9)
- [Section 7: I²C — Host (Controller) Mode](#section-7)
  - [7.1 Overview](#section-7-1)
  - [7.2 Configure I²C Host Clock Rate](#section-7-2)
  - [7.3 Initialize the I²C Host](#section-7-3)
  - [7.4 Perform a Write Transaction](#section-7-4)
  - [7.5 Perform a Read Transaction](#section-7-5)
  - [7.6 Combined Write-Then-Read (Repeated START)](#section-7-6)
  - [7.7 Using the Internal Buffer Variant](#section-7-7)
  - [7.8 Error Handling](#section-7-8)
  - [7.9 Code Example: Read a Register from an External I²C Sensor](#section-7-9)
- [Section 8: Capacitive Sensing — Core Concepts](#section-8)
  - [8.1 Q = C × V — How the Gen6 AFE Measures Capacitance](#section-8-1)
  - [8.2 Mutual Capacitance vs. Self-Capacitance (V2V vs. R2V)](#section-8-2)
  - [8.3 RXTX Pin Roles: TX, RX, and Driven Shield](#section-8-3)
  - [8.4 AFE Pipeline Overview](#section-8-4)
- [Section 9: Capacitive Sensing — Setting Up a Measurement](#section-9)
  - [9.1 Configure RXTX Pins for TX and RX Roles](#section-9-1)
  - [9.2 Write a Measurement Descriptor](#section-9-2)
  - [9.3 Set AFE Gain and Offset](#section-9-3)
  - [9.4 Set SDM OSR and Decimation Filter Parameters](#section-9-4)
  - [9.5 Start a Measurement: Software Trigger vs. Auto-Repeat](#section-9-5)
  - [9.6 Poll for Completion vs. Use the AFE Interrupt](#section-9-6)
  - [9.7 Read Raw ADC Results](#section-9-7)
  - [9.8 Use AUTO_STORE with DMA to RAM](#section-9-8)
  - [9.9 Code Example: Single Mutual-Cap Measurement on 2 Electrodes](#section-9-9)
- [Section 10: Capacitive Sensing — Self-Capacitance Mode](#section-10)
  - [10.1 Configure the Driven Shield DAC (Static, Toggle, Ramp)](#section-10-1)
  - [10.2 Set Up a V2V Self-Cap Measurement](#section-10-2)
  - [10.3 Set Up an R2V Self-Cap Measurement](#section-10-3)
  - [10.4 Reading and Interpreting Results](#section-10-4)
  - [10.5 Baseline Establishment and Drift Compensation](#section-10-5)
  - [10.6 Thresholding and Hysteresis](#section-10-6)
  - [10.7 Code Example: Single-Electrode Presence Detection](#section-10-7)
- [Section 11: Capacitive Sensing — Multi-Measurement Frames](#section-11)
  - [11.1 Goal: Scan Multiple Electrodes in One Automated Frame](#section-11-1)
  - [11.2 Chaining Descriptors for a Frame](#section-11-2)
  - [11.3 Auto-Increment Through Measurement Patterns](#section-11-3)
  - [11.4 Result Memory Layout: `R2=0` vs `R2=1`](#section-11-4)
  - [11.5 Code Example: Scan a 4x4 Mutual-Cap Matrix in One Frame](#section-11-5)
- [Section 12: Noise Immunity and Signal Integrity](#section-12)
  - [12.1 Goal: Improve SNR Before Changing Detection Logic](#section-12-1)
  - [12.2 AFE Settings That Directly Affect Noise Performance](#section-12-2)
  - [12.3 Driven Shield (DS) for Parasitic Rejection](#section-12-3)
  - [12.4 Oversampling Trade-Offs (OSR vs. Frame Rate)](#section-12-4)
  - [12.5 PCB/Shielding Considerations](#section-12-5)
  - [12.6 Code Example: Noise-Tuned Self-Cap Profile (High-Noise Environment)](#section-12-6)
- [Section 13: Dot-Product Engine (Overview)](#section-13)
  - [13.1 What It Does and When to Use It](#section-13-1)
  - [13.2 Set Up Dot-Product Computations on AFE Results](#section-13-2)
  - [13.3 Code Example: Start Dot-Product on a Raw Result Buffer](#section-13-3)
  - [13.4 Reading Dot-Product Output](#section-13-4)
- [Section 14: Interrupts](#section-14)
  - [14.1 Interrupt Model and Vector Overview](#section-14-1)
  - [14.2 GPIO Interrupts](#section-14-2)
  - [14.3 AFE Interrupts](#section-14-3)
  - [14.4 UART, I2C, and Timer Interrupts](#section-14-4)
  - [14.5 Best Practices](#section-14-5)
- [Section 15: Timers & Watchdog](#section-15)
  - [15.1 Goal: Generate Periodic Timing and Detect Stalls](#section-15-1)
  - [15.2 General Timer Usage (Recommended: `TimerLib`)](#section-15-2)
  - [15.3 Watchdog Timer](#section-15-3)
  - [15.4 Sleep / Wake and the Low-Power Timer (64 kHz Oscillator)](#section-15-4)
- [Section 16: Power Management](#section-16)
  - [16.1 Goal: Turn Off What You Are Not Using](#section-16-1)
  - [16.2 Clock Gating Individual Peripherals (`CLK_DIS` Bits)](#section-16-2)
  - [16.3 Sleep Modes and Wake Sources](#section-16-3)
  - [16.4 Low-Power Sensing Configuration (Recommended: `PowerManager`)](#section-16-4)
- [Section 17: Multi-IC Synchronization (Gen6 QFN64 only)](#section-17)
  - [17.1 When and Why to Use Multi-IC Sync](#section-17-1)
  - [17.2 Host vs. Client IC Configuration](#section-17-2)
  - [17.3 EXT_CLK Pin Usage](#section-17-3)
  - [17.4 SYNC Pin Protocol](#section-17-4)
  - [17.5 UART Synchronization Protocol (Optional Configuration Channel)](#section-17-5)
  - [17.6 Step-by-Step Bring-Up: Two-IC Synchronized System](#section-17-6)
- [Section 18: Debugging & Development Tips](#section-18)
  - [18.1 UART Debugging](#section-18-1)
  - [18.2 Common Bring-Up Mistakes](#section-18-2)
  - [18.3 Interpreting AFE Result Noise and Offset](#section-18-3)
  - [18.4 Using TouchTools3 Alongside Custom Firmware](#section-18-4)
  - [18.5 MeasLog: On-Device Data Logging for Battery-Powered Devices](#section-18-5)
- [Appendix A: Register Quick Reference](#appendix-a)
- [Appendix B: Pin Mux Table](#appendix-b)
- [Appendix C: Variant Differences](#appendix-c)
- [Appendix D: Reference Project Index](#appendix-d)

---

<a id="section-1"></a>
## Section 1: Introduction

<a id="section-1-1"></a>
### 1.1 What Is the Gen6?

The Gen6 is a purpose-built capacitive-sensing System on a Chip (SoC) designed by Cirque Corporation. It integrates:

- A **32-bit eSi-RISC CPU core** (eSi-3250, 75 MHz main oscillator) running your C firmware directly on-chip
- A **high-resolution analog front-end (AFE)** with sigma-delta ADC, pattern generator, waveform generator, and decimation filter — purpose-built for capacitive measurement
- **On-chip flash** (128 KB main + 2 KB info) and **SRAM** (12 KB + 4 KB QRAM)
- **Digital peripherals**: GPIO, two UARTs, I²C Client (peripheral), I²C Host (controller), two PWM timer blocks, PS/2, DMA, general-purpose timers, and a watchdog
- A **dot-product engine** for hardware-accelerated post-processing of AFE results
- An **I²C bootloader** in ROM for firmware loading — no dedicated programming hardware required

**No external host MCU is required. Your application firmware — measurement scheduling, signal processing, thresholding, output driving — runs entirely on the Gen6.**

<a id="section-1-2"></a>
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

<a id="section-1-3"></a>
### 1.3 How to Use This Guide

This guide is a **task-oriented companion** to the *Gen6 Development Specification (IC-DS-260513)*, referred to throughout as the "Dev Spec." The two documents serve different purposes:

| This guide | The Dev Spec |
|---|---|
| Step-by-step how-tos with working code | Authoritative register-level reference |
| Task-first: "To do X, write Y to register Z" | Register-first: tables of every bit field |
| Code examples use real IPS addresses | Complete field descriptions and reset values |

**Use this guide** when you need to accomplish a task — configure a GPIO, start an AFE measurement, set up UART debug output. **Use the Dev Spec** when you need the full bit-field definition of a register or need to verify a default value.

<a id="section-1-4"></a>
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
| Mutual-capacitance measurement | — | — |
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

<a id="section-1-5"></a>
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

<a id="section-2"></a>
## Section 2: Getting Started

<a id="section-2-1"></a>
### 2.1 Minimum Hardware Setup

To run firmware on the Gen6, you need:

- **Gen6 evaluation board (often referred to as the breakout boards)** or custom PCB with the Gen6 SoC mounted
- **3.3V supply** for **VDD** and **1.5V - 3.3V** for **VDDIO** (It is common and acceptable for customers to tie VDD and VDDIO together on Host Connector/Power Supply)
- **Bypass capacitors**: Place 100 nF ceramic caps as close as possible to each VDD and VSS pin pair. A 1 µF bulk cap on the 3.3V rail is recommended.
- **I²C pull-ups**: 4.7 kΩ (standard/fast mode) or 2.2 kΩ (fast-mode plus) on SDA and SCL lines connected to the I²C Client pins, pulled up to 3.3V
- **I²C programming host**: A USB-to-I²C adapter/bridge or host MCU that can speak HID-over-I²C to load firmware via the bootloader (Most customers typically use an Arduino-based Cirque Dev Kit for intial prototyping and integration)
- **Optional**: UART-to-USB adapter on a UART0 GPIO pin for debug output; JTAG adapter connected to TDI/TCK/TDO/TMS pins for programming

<a id="section-2-2"></a>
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

<a id="section-2-3"></a>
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

<a id="section-2-4"></a>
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

<a id="section-2-5"></a>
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

<a id="section-2-6"></a>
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

<a id="section-2-7"></a>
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

<a id="section-2-8"></a>
### 2.8 Loading Custom Firmware via TouchTools3 (BlueBoard Programmer)

If you don't have a separate I²C programming host, TouchTools3 can program a compiled firmware image directly onto a Gen6 device connected through a Cirque BlueBoard development board.

**To program the Gen6:**

1. Connect the Gen6 device to your PC through a BlueBoard development board.
2. Open TouchTools3.
3. Select **Tools → Update Firmware → Device (Olympus)**.
4. In the **Port** dropdown, select the COM port for your BlueBoard.
5. Select **Browse** and point the updater at your custom firmware image (the `.hex` produced by `build.bat build`, Section 2.5).
6. Select **Program**.

**If programming fails**, the BlueBoard's onboard bridge controller (a Teensy 4.0) may need its own firmware updated first:

1. Select **Tools → Update Firmware → Bridge (Teensy)**.
2. Verify **Teensy4.0** is selected in the Teensy MCU dropdown.
3. Select **Program**.
4. Most boards require pressing the small white button on the Teensy module (mounted on the BlueBoard) to enter its bootloader before the update proceeds.

> 💡 **See also:** Section 2.4 covers the TouchTools3 workflow for iterating on `MeasurementConfigs.c` once firmware is running; this section covers getting a compiled image onto the device in the first place.

---

<a id="section-3"></a>
## Section 3: GPIO

<a id="section-3-1"></a>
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

<a id="section-3-2"></a>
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

<a id="section-3-3"></a>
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

<a id="section-3-4"></a>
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

<a id="section-3-5"></a>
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

<a id="section-3-6"></a>
### 3.6 Open-Drain Mode

Setting a bit in the `OD` register (`0x052010`) configures that pin as open-drain rather than push-pull. This is useful for wired-OR buses or bidirectional signal lines. When in open-drain mode, the pin can only pull low; an external or internal pull-up provides the high level.

```c
/* Configure GPIO0 as open-drain with pull-up */
_GPIO.OD      |= (1u << 0);     // Open drain enable
_GPIO.PULL_EN |= (1u << 0);     // Enable pull resistor
_GPIO.PULL_POL|= (1u << 0);     // Pull-up
_GPIO.OE      |= (1u << 0);     // Output enable
```

<a id="section-3-7"></a>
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

<a id="section-3-8"></a>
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

<a id="section-3-9"></a>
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

<a id="section-3-10"></a>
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

<a id="section-4"></a>
## Section 4: PWM

<a id="section-4-1"></a>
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

<a id="section-4-2"></a>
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

<a id="section-4-3"></a>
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

<a id="section-4-4"></a>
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

<a id="section-4-5"></a>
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

<a id="section-4-6"></a>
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

<a id="section-4-7"></a>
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

<a id="section-5"></a>
## Section 5: UART

<a id="section-5-1"></a>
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

<a id="section-5-2"></a>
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

<a id="section-5-3"></a>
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

<a id="section-5-4"></a>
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

<a id="section-5-5"></a>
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

<a id="section-5-6"></a>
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

<a id="section-5-7"></a>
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

<a id="section-6"></a>
## Section 6: I²C — Client (Peripheral) Mode

<a id="section-6-1"></a>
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

<a id="section-6-2"></a>
### 6.2 Set the Device I²C Address

Write the 7-bit address to bits 6:0 of `SLV_ADDR`. The hardware will respond to any I²C transaction addressed to this value.

```c
/* Set I²C address to 0x2C */
_I2cSlave.SLV_ADDR = 0x2C;    // 0x052804, bits 6:0
```

The default I²C address used by the Gen6 bootloader and reference projects is `0x2C`. You configure your project's address in `build-config.ps1` and `BL_header.c`, where it is stored in the image header and retrieved by `BL_get_I2C_config()` at startup.

**IMPORTANT - Cirque's software and hardware tools assume address 0x2C by default, customers should highly consider using ALT_ADDR (see Section 6.7) if they desire a different I2C address**

<a id="section-6-3"></a>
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

<a id="section-6-4"></a>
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

<a id="section-6-5"></a>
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

<a id="section-6-6"></a>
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

<a id="section-6-7"></a>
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

<a id="section-6-8"></a>
### 6.8 Fast-Mode Plus

To operate at 1 MHz (Fast-mode Plus), set the `FMP_EN` bit in the `MODE` register. This requires:
- External pull-up resistors of ≤ 2.2 kΩ on SDA and SCL
- The `I2C_FAST_MODE_PLUS = 1` compiler define set in `build-config.ps1`

```c
_I2cSlave.MODE = A_I2C_MODE__FMP_EN;    // 0x05281C, bit 0
```

<a id="section-6-9"></a>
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

<a id="section-7"></a>
## Section 7: I²C — Host (Controller) Mode

<a id="section-7-1"></a>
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

<a id="section-7-2"></a>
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

<a id="section-7-3"></a>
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

<a id="section-7-4"></a>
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

<a id="section-7-5"></a>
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

<a id="section-7-6"></a>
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

<a id="section-7-7"></a>
### 7.7 Using the Internal Buffer Variant

`I2cMasterHw_Transact_InternalBuffer()` copies the write data into an internal 60-byte buffer before transmitting. Use this when you need to pass a stack-allocated or temporary write buffer — the ISR-driven TX path requires the buffer to remain valid through the full transaction, and this variant handles that for you:

```c
/* Safe with stack-allocated buffers */
uint8_t cmd[] = { 0x00, 0xAA, 0x55 };

I2cMasterHw_Transact_InternalBuffer(0x60, cmd, sizeof(cmd), NULL, 0);
```

For write buffers larger than 60 bytes, use `I2cMasterHw_Transact()` with a statically or heap-allocated buffer that outlives the transaction.

<a id="section-7-8"></a>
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

<a id="section-7-9"></a>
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

<a id="section-8"></a>
## Section 8: Capacitive Sensing — Core Concepts

<a id="section-8-1"></a>
### 8.1 Q = C × V — How the Gen6 AFE Measures Capacitance

Charge (Q) can't be measured directly the way voltage, resistance, and current can. Gen6 instead solves capacitance indirectly using **C = ΔQ/ΔV**: an RXTX pin configured as an RX input measures the change in charge (ΔQ) during a fixed window of time called the **aperture window (AW)**. The change in voltage (ΔV) that produces that charge is created one of two ways, depending on which capacitance you want to measure:

- **Mutual capacitance:** ΔV is generated by a **TX** electrode toggling between VDD and GND. The charge that couples across to an **RX** electrode is what gets measured.
- **Self-capacitance:** ΔV is generated on the RX input itself, by toggling or ramping the **Driven Shield (DS)** reference that the RX regulator is referenced to.

The signal path (stimulus → acquisition → gain/offset → synchronous rectification → sample & hold → sigma-delta quantization → decimation filter → result) is shared by all measurement types; only the stimulus source and a handful of configuration bits change between mutual-cap and self-cap measurements. (Dev Spec §4.4.7.1.1)

<a id="section-8-2"></a>
### 8.2 Mutual Capacitance vs. Self-Capacitance (V2V vs. R2V)

Gen6 defines three primary measurement types (Dev Spec §4.4.7.1, p.100):

| Type | Stimulus | Typical Use |
|---|---|---|
| **Mutual Cap** | TX electrode toggles VDD↔GND; RX electrode receives coupled charge | Touchpads, touchscreens, button/slider grids |
| **Voltage-to-Voltage (V2V) Self Cap** | RX electrode's AFE reference is the Driven Shield, which toggles or ramps between two voltages | Buttons, sliders, proximity zones |
| **Rail-to-Voltage (R2V) Self Cap** | RX electrode pad is first reset to a rail (VDD/VSS), then regulated toward a target Driven Shield voltage each cycle — a larger ΔV than V2V | Higher-sensitivity self-cap (liquid level, material detection through thicker barriers) |

The AFE Controller can also be configured for voltage, impedance, current, and metal-detection measurements (`Vmode_En` in `ADC_MEAS_CONFIG`), and it can switch dynamically between measurement types from one descriptor to the next.

**Mode selection guide:**

| Application | Mode | Reason |
|---|---|---|
| Touchpad, high-resolution X/Y tracking | Mutual capacitance | Grid-based TX/RX intersection gives per-cell spatial resolution |
| Buttons / Sliders / Proximity / Liquid Level | Self-capacitance (V2V or R2V) | Single electrode measured against ground/shield; no TX/RX grid needed |
| Impedance / resistance / load cell | Voltage measurement mode | Set `Vmode_En = 1` in `ADC_MEAS_CONFIG` (`0x051008`) to measure voltage directly rather than capacitance |

> 💡 **See also:** [Project A — Level & Proximity Sensing] uses self-capacitance (R2V) on individual electrodes to detect a liquid column or dense material behind a non-conductive wall. [Project B — Appliance Touch Panel] uses self capacitance to scan a button/slider grid. Refer to the respective project guides for complete electrode layout examples.

<a id="section-8-3"></a>
### 8.3 RXTX Pin Roles: TX, RX, and Driven Shield

Every RXTX electrode's behavior for a given measurement is controlled by a 4-bit **E_SEL** code, split across four bit-planes: `E_SEL0[#]` (in the Pattern Vector) and `E_SEL1[#]`/`E_SEL2[#]`/`E_SEL3[#]` (in the Electrode Vector), where `[#]` is the electrode number (0–47). For electrode `N`, the effective code is `{E_SEL3[N], E_SEL2[N], E_SEL1[N], E_SEL0[N]}` = `{Mode[1], Mode[0], Act, Pol}`. This is the authoritative decode table (Dev Spec §4.4.7.1.8.6, Table 56):

| Mode | Behavior | Mode[1:0] | Act | Pol |
|---|---|---|---|---|
| TX | Driven to GND (inactive) | `00` | `0` | `0` |
| TX | Floating / Button Enabled | `00` | `0` | `1` |
| TX | Inverted to E_Toggle | `00` | `1` | `0` |
| TX | In Phase with E_Toggle | `00` | `1` | `1` |
| DS | Driven to GND (XH support with DS ramp as TX) | `01` | `0` | `0` |
| DS | Driven Shield (static) | `01` | `0` | `1` |
| DS | Rail Regulate, Inverted to SCHG (E_Toggle) | `01` | `1` | `0` |
| DS | Rail Regulate, In Phase with SCHG (E_Toggle) | `01` | `1` | `1` |
| RX | RX to Primary ADC | `1X` | `0` | `X` |
| RX | Rail Regulate, Inverted to SCHG, to Primary ADC | `1X` | `1` | `0` |
| RX | Rail Regulate, In Phase with SCHG, to Primary ADC | `1X` | `1` | `1` |

Unused electrodes should be placed in a low-Z state (Driven to GND) between measurements to save power. See Section 9.1 for the C code that packs these bits into the Pattern and Electrode Vectors.

<a id="section-8-4"></a>
### 8.4 AFE Pipeline Overview

A measurement is executed by the AFE Controller in five stages (Dev Spec §4.4.7.1.3, §4.4.7.2, §4.4.7.2.6, §4.4.7.3):

1. **Pattern Generator** — reads the Descriptor, Pattern, Electrode, Offset, and Miscellaneous Vectors from RAM/Flash and drives each RXTX electrode's E_SEL state for the measurement.
2. **Waveform Generator** — a RAM-based state machine that generates the TX stimulus toggle timing, aperture window timing, and SDM quantization (PHI_1) timing.
3. **Sigma-Delta Modulator (SDM)** — quantizes the acquired, scaled, and offset RX signal into a 1-bit pulse-density stream.
4. **Decimation Filter** — accumulates the SDM output multiplied by a programmable filter coefficient over the measurement's oversample ratio (OSR), producing a 16-bit signed result.
5. **Results** — collected in `ADC_RESULT_CH0`…`CH15` and optionally DMA'd to RAM automatically (`AUTO_STORE`).

Sections 9 and 10 walk through configuring each of these stages field-by-field, with complete code examples.

For full register and circuit details, see Dev Spec §4.4.7 (AFE Controller), p.99–147.

---

<a id="section-9"></a>
## Section 9: Capacitive Sensing — Setting Up a Measurement

This section walks through configuring and running a measurement from scratch, using the Descriptor/Pattern/Electrode/Offset/Miscellaneous Vector model defined in Dev Spec §4.4.7.1.8. All vector struct layouts shown here mirror `Includes/MeasEngine_Gen6.h` exactly, and all register addresses mirror `Environment/Gen6/Platform/Includes/Gen6_1p3.h`.

```c
#define MEM_WRITE(addr, val)  (*(addr) = (val))
#define MEM_READ(addr)        (*(addr))
```

<a id="section-9-1"></a>
### 9.1 Configure RXTX Pins for TX and RX Roles

To assign an electrode's role, set its 4-bit E_SEL code (Section 8.3) across the Pattern Vector (`E_SEL0`) and Electrode Vector (`E_SEL1`–`E_SEL3`). Electrodes 0–31 live in the low word of each `E_SEL<n>` field; electrodes 32–47 live in the high word.

```c
#include "MeasEngine_Gen6.h"

/* Set electrode #elec's 4-bit E_SEL code across the Pattern and Electrode Vectors. */
static void SetElectrodeSel(Gen6_PatternVector_t *pat, Gen6_ElectrodeVector_t *elec,
                             uint8_t electrodeNum, uint8_t mode2, uint8_t act, uint8_t pol)
{
    uint32_t e0 = pol;                 /* E_SEL0 = Pol            (Pattern Vector)  */
    uint32_t e1 = act;                 /* E_SEL1 = Act             (Electrode Vector) */
    uint32_t e2 = (mode2 >> 0) & 1;    /* E_SEL2 = Mode[0]         (Electrode Vector) */
    uint32_t e3 = (mode2 >> 1) & 1;    /* E_SEL3 = Mode[1]         (Electrode Vector) */

    if (electrodeNum < 32)
    {
        pat->E_SEL0_31_0   = (pat->E_SEL0_31_0   & ~(1u << electrodeNum)) | (e0 << electrodeNum);
        elec->E_SEL1_31_0  = (elec->E_SEL1_31_0  & ~(1u << electrodeNum)) | (e1 << electrodeNum);
        elec->E_SEL2_15_0  = (electrodeNum < 16)
            ? (elec->E_SEL2_15_0 & ~(1u << electrodeNum)) | (e2 << electrodeNum)
            : elec->E_SEL2_15_0;
        elec->E_SEL3_31_0  = (elec->E_SEL3_31_0  & ~(1u << electrodeNum)) | (e3 << electrodeNum);
    }
    else
    {
        uint32_t bit = electrodeNum - 32;
        pat->E_SEL0_47_32  = (pat->E_SEL0_47_32  & ~(1u << bit)) | (e0 << bit);
        elec->E_SEL1_47_32 = (elec->E_SEL1_47_32 & ~(1u << bit)) | (e1 << bit);
        elec->E_SEL3_47_32 = (elec->E_SEL3_47_32 & ~(1u << bit)) | (e3 << bit);
    }
}

/* Mode2 encodings (Dev Spec Table 56): */
#define ESEL_MODE_TX  0  /* 00 */
#define ESEL_MODE_DS  1  /* 01 */
#define ESEL_MODE_RX  2  /* 1X (bit0 don't-care; use 2 for canonical value 10) */
```

Only the top 6 RXTX IOs can be overridden as plain GPIO inputs (`RXTX_GPIO`, with an optional pull-up for button-style inputs); this is separate from the general 12-pin GPIO alternate-function mux described in Section 3, and overrides whatever E_SEL value the Pattern Generator assigns to that pin (Dev Spec §4.4.9.3). Disable the pull-up when the pin is used as an electrode.

<a id="section-9-2"></a>
### 9.2 Write a Measurement Descriptor

Each measurement is described by a single 32-bit `MeasEngineDescriptor_Gen6_t`. It doesn't hold configuration values directly — it holds **indexes** into the Pattern, Electrode, Offset, and Miscellaneous Vector arrays, plus result placement and control-flow bits (Dev Spec §4.4.7.1.8.1, Table 50):

| Field | Bits | Purpose |
|---|---|---|
| `P_IDX` | 5:0 | Index into the Pattern Vector array (`PAT_BASE_ADDR`) |
| `DR` | 6 | Assert Data Ready interrupt when this measurement completes |
| `R2` | 7 | 0 = store results via `RSLT_BASE_ADDR`, 1 = via `RSLT2_BASE_ADDR` |
| `E_IDX` | 10:8 | Index into the Electrode Vector array (`ELEC_BASE_ADDR`) |
| `P` | 11 | Pause before this measurement (resume by writing 1 to `MEAS_PAUSED_CONT`) |
| `OS_IDX` | 17:12 | Index into the Offset / Offset 2 Vector arrays (`OS_BASE_ADDR` / `OS2_BASE_ADDR`) |
| `Freq_Sync` | 18 | Reset the LFSR toggle-frequency counter at the start of this measurement |
| `XH` | 19 | "X-Hot": AND `E_SEL0` with `E_SEL1` for one-hot-to-all-hot measurements |
| `M_IDX` | 22:20 | Index into the Miscellaneous Vector array (`MISC_BASE_ADDR`) |
| `RE` | 23 | Repeat this measurement `Repeat_Num` times (set in the Misc Vector) |
| `R_IDX` | 29:24 | Where to place this measurement's results in the result array |
| `STOP` | 30 | Stop the Pattern Generator after this measurement |
| `LAST` | 31 | Last descriptor in the set — reload from `DESC_BASE_ADDR` if not stopping |

Descriptors must be contiguous in RAM or Flash (not split across both). Example: a single mutual-cap descriptor using vector index 0 for everything, marked as the only (last, stopping) measurement in the set:

```c
MeasEngineDescriptor_Gen6_t descriptors[1] = {
    {
        .P_IDX = 0, .DR = 1, .R2 = 0, .E_IDX = 0, .P = 0,
        .OS_IDX = 0, .Freq_Sync = 0, .XH = 0, .M_IDX = 0,
        .RE = 0, .R_IDX = 0, .STOP = 1, .LAST = 1
    }
};
```

<a id="section-9-3"></a>
### 9.3 Set AFE Gain and Offset

**Gain** is set per Electrode Vector via `CC2_GR_MULT[2:0]` and `CC2_GR_DIV[2:0]` (Dev Spec §4.4.7.1.8.3, Table 52):

| `CC2_GR_MULT` | Multiplier | `CC2_GR_DIV` | Divisor |
|---|---|---|---|
| `0x0`–`0x7` | 1–8 (value = reg + 1) | `0x0`, `0x1` | 1 |
| | | `0x2` | 2 |
| | | `0x3` | 4 |
| | | `0x4` | 8 |
| | | `0x5` | 16 |
| | | `0x6`, `0x7` | 32 |

Effective gain = Multiplier / Divisor.

```c
elec.CC2_GR_MULT = 3;  /* multiplier = 4 */
elec.CC2_GR_DIV  = 2;  /* divisor = 2      -> gain = 2.0 */
```

**Offset** is applied two ways:
- **Global offset:** `G_OS_TD[3:0]` (duration, 0–15 clocks) and `G_OS_P` (polarity) in the Pattern Vector; magnitude comes from `G_OS_CM_IDX<n>` in the Offset 2 Vector, selected by `OS_IDX`.
- **Per-channel offset:** `CH_OS_TD<n>[2:0]` (duration, 0–7 clocks) and `CH_OS_P<n>` (polarity) in the Offset Vector, one pair per ADC channel (0–15); magnitude comes from `CH_OS_CM_IDX<n>` in the Offset 2 Vector.

Setting a channel's offset duration to 0 disables offset correction for that channel. `G_OS_TX_2X` / `CH_OS_TX_2X` (Electrode Vector) double the respective offset durations.

<a id="section-9-4"></a>
### 9.4 Set SDM OSR and Decimation Filter Parameters

The under-sampling ratio is set per measurement by `QuantUSR[1:0]` in the Miscellaneous Vector (Dev Spec §4.4.7.1.8.5, Table 55): `0`=OSR÷1, `1`=÷2, `2`=÷4, `3`=÷8 (a larger divisor means fewer filter coefficients used per PHI_1 event, i.e. a lower effective OSR).

The decimation filter itself (coefficient deltas, `DEC_FILT_CFG` at `0x051000`, `FILT_ACC_START` at `0x051004`) defines the maximum OSR and numerical dynamic range for **all** channels, and is shared filter RAM with the Waveform Generator. Cirque's development libraries include pre-built waveform/filter RAM images for standard mutual-cap and self-cap measurements — hand-authoring a decimation filter is rarely necessary. If your application needs a custom filter shape (e.g. for aggressive noise rejection), use Cirque's decimation filter construction tool rather than computing deltas by hand; see Dev Spec §4.4.7.2.6 for the coefficient math if you must.

```c
MEM_WRITE(A_AFE_DEC_FILT_CFG, 0x00000000);   /* DecFiltStart = 0, single-pass filter */
MEM_WRITE(A_AFE_FILT_ACC_START, 0x00000000); /* ACCStart = 0 (SDK-provided filter tables set the real value) */
```

<a id="section-9-5"></a>
### 9.5 Start a Measurement: Software Trigger vs. Auto-Repeat

Writing `MEAS_STRT_STP = 1` to `ADC_CONTROL` (`0x05103C`) starts the Pattern Generator, which executes descriptors back-to-back until it hits a descriptor with `STOP = 1`, or until software writes `MEAS_STRT_STP = 0` to abort immediately:

```c
MEM_WRITE(A_AFE_DESC_BASE_ADDR, (uint32_t)descriptors);
MEM_WRITE(A_AFE_PAT_BASE_ADDR,  (uint32_t)patternVectors);
MEM_WRITE(A_AFE_ELEC_BASE_ADDR, (uint32_t)electrodeVectors);
MEM_WRITE(A_AFE_OS_BASE_ADDR,   (uint32_t)offsetVectors);
MEM_WRITE(A_AFE_MISC_BASE_ADDR, (uint32_t)miscVectors);

MEM_WRITE(A_AFE_ADC_CONTROL, A_AFE_ADC_CONTROL__MEAS_STRT_STP);  /* start */
```

Two independent repeat mechanisms exist:
- **`RE` + `Repeat_Num`** (descriptor + Misc Vector): repeats the *same* descriptor/configuration `Repeat_Num` times before advancing — useful for averaging one electrode's reading without consuming extra descriptor slots.
- **`LAST = 0`** on the final descriptor plus `STOP = 0`: the Pattern Generator reloads `DESC_BASE_ADDR` and re-runs the whole descriptor set continuously (free-running frame capture) until software stops it.

<a id="section-9-6"></a>
### 9.6 Poll for Completion vs. Use the AFE Interrupt

**Polling** — read `ADC_CONTROL` and wait for the Pattern/Waveform Generators to go idle:

```c
while (MEM_READ(A_AFE_ADC_CONTROL) &
       (A_AFE_ADC_CONTROL__PAT_GEN_BUSY | A_AFE_ADC_CONTROL__WAV_GEN_BUSY))
{ /* wait */ }
```

**Interrupt-driven** — set `DR = 1` on the descriptor(s) that should signal completion, then enable the AFE interrupt:

```c
MEM_WRITE(A_AFE_ADC_CONTROL,
          MEM_READ(A_AFE_ADC_CONTROL) | A_AFE_ADC_CONTROL__INT_EN);
```

The `MEAS_END_INT` bit (bit 5 of `ADC_CONTROL`) latches high when a `DR=1` descriptor completes and fires the AFE interrupt (Dev Spec §4.4.7.4) if `INT_EN=1`. Clear it by writing 1 back to it (RW1C):

```c
void AFE_InterruptHandler(void)
{
    MEM_WRITE(A_AFE_ADC_CONTROL,
              MEM_READ(A_AFE_ADC_CONTROL) | A_AFE_ADC_CONTROL__MEAS_END_INT); /* W1C */
    /* signal application-level "measurement ready" flag here */
}
```

<a id="section-9-7"></a>
### 9.7 Read Raw ADC Results

Sixteen channel results are packed two-per-register across `ADC_Result0`…`ADC_Result7` (`0x051040`–`0x05105C`), low half-word = even channel, high half-word = odd channel:

```c
int16_t ch0 = (int16_t)(MEM_READ(A_AFE_ADC_RESULT0) & 0xFFFF);
int16_t ch1 = (int16_t)(MEM_READ(A_AFE_ADC_RESULT0) >> 16);
int16_t ch2 = (int16_t)(MEM_READ(A_AFE_ADC_RESULT1) & 0xFFFF);
/* ch3..ch15 follow the same pattern through ADC_Result7 */
```

<a id="section-9-8"></a>
### 9.8 Use AUTO_STORE with DMA to RAM

Setting `AUTO_STORE = 1` in `ADC_CONTROL` has the AFE Controller copy results to RAM automatically at the end of each measurement, without CPU involvement. Where they land depends on the descriptor's `R2` bit (Dev Spec §4.4.7.3):

- **`R2 = 0`** — results are written for the Dot-Product Engine's orthogonal-matrix decode, grouped so all results from one ADC channel are contiguous:
  `MEM_ADDR = RSLT_BASE_ADDR + (2 × CH<x>_MAP × O_MATRIX_SIZE) + (2 × R_IDX)`
- **`R2 = 1`** — results are written sequentially per-measurement, grouped so all channels of one measurement are contiguous:
  `MEM_ADDR = RSLT2_BASE_ADDR + (2 × CH<x>_MAP) + (2 × R_IDX × RSLT2_LEN)`

`CH<x>_MAP` (Electrode Vector) controls the per-channel reordering; `O_MATRIX_SIZE` (`RSLT_BASE_ADDR` bits 26:24) sets the matrix size in 4-electrode steps (`0`=4×4 … `7`=32×32); `RSLT2_LEN` (`RSLT2_BASE_ADDR` bits 28:24) is the number of active ADCs when using `R2=1`.

```c
MEM_WRITE(A_AFE_RSLT_BASE_ADDR,
          (uint32_t)resultBuffer | (0 << A_AFE_RSLT_BASE_ADDR__MATRIX_SIZE_SHIFT)); /* 4x4 matrix */
MEM_WRITE(A_AFE_ADC_CONTROL,
          MEM_READ(A_AFE_ADC_CONTROL) | A_AFE_ADC_CONTROL__AUTO_STORE);
```

<a id="section-9-9"></a>
### 9.9 Code Example: Single Mutual-Cap Measurement on 2 Electrodes

Electrode 0 = TX (in phase with E_Toggle), electrode 1 = RX to primary ADC. One descriptor, one pass, poll for completion, read the raw result.

```c
#include "Gen6_1p3.h"
#include "MeasEngine_Gen6.h"
#include <string.h>

static Gen6_PatternVector_t   patternVectors[1]   = { 0 };
static Gen6_ElectrodeVector_t electrodeVectors[1]  = { 0 };
static Gen6_OffsetVector_t    offsetVectors[1]     = { 0 };
static Gen6_MiscVector_t      miscVectors[1]       = { 0 };
static MeasEngineDescriptor_Gen6_t descriptors[1];

void RunMutualCapMeasurement(int16_t *rx1_result)
{
    /* Electrode 0: TX, in phase with E_Toggle -> Mode=00, Act=1, Pol=1 */
    SetElectrodeSel(&patternVectors[0], &electrodeVectors[0], 0, ESEL_MODE_TX, 1, 1);
    /* Electrode 1: RX to Primary ADC -> Mode=1X, Act=0, Pol=0 (canonical 1000) */
    SetElectrodeSel(&patternVectors[0], &electrodeVectors[0], 1, ESEL_MODE_RX, 0, 0);

    electrodeVectors[0].CC2_GR_MULT = 0;  /* x1 */
    electrodeVectors[0].CC2_GR_DIV  = 1;  /* /1  -> gain = 1.0 */

    descriptors[0] = (MeasEngineDescriptor_Gen6_t){
        .P_IDX = 0, .DR = 1, .R2 = 0, .E_IDX = 0, .P = 0,
        .OS_IDX = 0, .Freq_Sync = 0, .XH = 0, .M_IDX = 0,
        .RE = 0, .R_IDX = 0, .STOP = 1, .LAST = 1
    };

    MEM_WRITE(A_AFE_DESC_BASE_ADDR, (uint32_t)descriptors);
    MEM_WRITE(A_AFE_PAT_BASE_ADDR,  (uint32_t)patternVectors);
    MEM_WRITE(A_AFE_ELEC_BASE_ADDR, (uint32_t)electrodeVectors);
    MEM_WRITE(A_AFE_OS_BASE_ADDR,   (uint32_t)offsetVectors);
    MEM_WRITE(A_AFE_MISC_BASE_ADDR, (uint32_t)miscVectors);

    MEM_WRITE(A_AFE_ADC_CONTROL, A_AFE_ADC_CONTROL__MEAS_STRT_STP);

    while (MEM_READ(A_AFE_ADC_CONTROL) &
           (A_AFE_ADC_CONTROL__PAT_GEN_BUSY | A_AFE_ADC_CONTROL__WAV_GEN_BUSY))
    { /* wait */ }

    /* Electrode 1 maps to AFE/ADC channel 1 (RXTX 1 -> ADC channel 1, see Dev Spec 4.4.7.1.8.7) */
    *rx1_result = (int16_t)(MEM_READ(A_AFE_ADC_RESULT0) >> 16);
}
```

For full register and vector-field details, see Dev Spec §4.4.7.1.8 (Pattern Generator Memory Field Definitions) and §4.4.7.6 (AFE Control Registers), p.110–144.

---

<a id="section-10"></a>
## Section 10: Capacitive Sensing — Self-Capacitance Mode

<a id="section-10-1"></a>
### 10.1 Configure the Driven Shield DAC (Static, Toggle, Ramp)

Self-capacitance measurements derive their stimulus from the **Driven Shield (DS)** reference rather than a TX electrode. `DS_MODE_SEL[1:0]` in the Electrode Vector selects its behavior (Dev Spec §4.4.7.1.8.3, Table 52):

| `DS_MODE_SEL` | Behavior |
|---|---|
| `00` | Disabled |
| `01` | Static — DS held at `CC2_Vref_Mid_Sel` |
| `10` | Toggle — DS alternates between `CC2_Vref_Low_Sel` and `CC2_Vref_High_Sel` |
| `11` | Ramp — DS counts between `CC2_Vref_Low_Sel` and `CC2_Vref_High_Sel` at a rate set by `CC2_Vref_Ramp_Cnt[1:0]` in `WF_CONFIG` (`0x051018`) |

`CC2_Vref_Low_Sel[3:0]`, `CC2_Vref_Mid_Sel[3:0]`, and `CC2_Vref_High_Sel[3:0]` (all in `ADC_MEAS_CONFIG`, `0x051008`) select the actual reference voltage levels.

```c
MEM_WRITE(A_AFE_ADC_MEAS_CONFIG,
          (0x8 << 12) |   /* CC2_Vref_High_Sel */
          (0x4 << 8)  |   /* CC2_Vref_Mid_Sel  */
          (0x2 << 4));    /* CC2_Vref_Low_Sel  */

electrodeVectors[0].DS_MODE_SEL = 0x2; /* Toggle between Low and High */
```

<a id="section-10-2"></a>
### 10.2 Set Up a V2V Self-Cap Measurement

For V2V, the electrode stays configured as **RX to Primary ADC** (Mode=`1X`, Act=`0`) — the same E_SEL code used for a mutual-cap RX pin. The self-cap stimulus comes entirely from the Driven Shield reference: set `CC2_VCOM_SEL = 0` (select the DS buffer as the CC2 voltage reference, rather than `LV_VCOM`) and set `DS_MODE_SEL` to toggle (`2`) or ramp (`3`).

```c
SetElectrodeSel(&patternVectors[0], &electrodeVectors[0], electrodeNum, ESEL_MODE_RX, 0, 0);
electrodeVectors[0].CC2_VCOM_SEL = 0;   /* CC2 reference = Driven Shield buffer */
electrodeVectors[0].DS_MODE_SEL  = 2;   /* Toggle */
```

<a id="section-10-3"></a>
### 10.3 Set Up an R2V Self-Cap Measurement

For R2V, the electrode's E_SEL is set to **RX Rail Regulate** (Mode=`1X`, Act=`1`), which resets the pad to a rail voltage (VDD/VSS) before regulating it toward the Driven Shield target each cycle — producing a larger ΔV, and therefore higher sensitivity, than V2V:

```c
/* Rail Regulate, in phase with SCHG (E_Toggle) */
SetElectrodeSel(&patternVectors[0], &electrodeVectors[0], electrodeNum, ESEL_MODE_RX, 1, 1);
electrodeVectors[0].DS_MODE_SEL = 2;   /* Toggle between Low and High */
```

<a id="section-10-4"></a>
### 10.4 Reading and Interpreting Results

Results are read the same way as mutual-cap (Section 9.7): signed 16-bit values from `ADC_RESULT_CH<n>`. Polarity depends on configuration (toggle phase, gain sign, offset), so always characterize the sign of your specific electrode/mode combination empirically rather than assuming a direction — self-cap measurements can present an approaching object as either an increasing or decreasing result depending on `Pol` and DS toggle phase.

<a id="section-10-5"></a>
### 10.5 Baseline Establishment and Drift Compensation

Raw self-cap results include a large fixed component from the electrode's baseline capacitance to ground, which drifts slowly with temperature, humidity, and PCB aging. Firmware needs a running baseline (e.g. a slow low-pass filter or averaging window over the raw result) so detection logic operates on the *delta* from baseline rather than the raw value. The `CustomMeas` SDK layer includes a background compensation engine that does this automatically — see Section 8.7 and `CustomMeas_BckgndComp.h`. Firmware should re-seed the baseline after power-up settling and pause tracking while a detection event is active (so the baseline doesn't adapt to a touch/object as if it were the new resting state).

<a id="section-10-6"></a>
### 10.6 Thresholding and Hysteresis

Convert a raw delta into a detection event using two thresholds instead of one, to avoid chatter around a single trip point:

- **Enter threshold** — delta must exceed this to transition from "not detected" to "detected".
- **Exit threshold** (smaller than the enter threshold) — delta must fall below this to transition back to "not detected".

```c
typedef struct {
    int16_t baseline;
    int16_t enterThreshold;
    int16_t exitThreshold;
    bool    detected;
} SelfCapButton_t;

bool SelfCapButton_Update(SelfCapButton_t *btn, int16_t rawResult)
{
    int16_t delta = rawResult - btn->baseline;

    if (!btn->detected && delta > btn->enterThreshold)
        btn->detected = true;
    else if (btn->detected && delta < btn->exitThreshold)
        btn->detected = false;

    if (!btn->detected)
        btn->baseline += (rawResult - btn->baseline) >> 5;  /* slow baseline tracking, ~1/32 per frame */

    return btn->detected;
}
```

<a id="section-10-7"></a>
### 10.7 Code Example: Single-Electrode Presence Detection

Combines Sections 10.2–10.6: configure electrode 3 as V2V self-cap, run one measurement, and apply threshold/hysteresis detection.

```c
static SelfCapButton_t button3 = { .enterThreshold = 200, .exitThreshold = 120 };

bool RunSelfCapPresenceDetect(void)
{
    SetElectrodeSel(&patternVectors[0], &electrodeVectors[0], 3, ESEL_MODE_RX, 0, 0);
    electrodeVectors[0].CC2_VCOM_SEL = 0;
    electrodeVectors[0].DS_MODE_SEL  = 2; /* toggle */

    descriptors[0] = (MeasEngineDescriptor_Gen6_t){
        .P_IDX = 0, .DR = 1, .R2 = 0, .E_IDX = 0, .P = 0,
        .OS_IDX = 0, .Freq_Sync = 0, .XH = 0, .M_IDX = 0,
        .RE = 0, .R_IDX = 0, .STOP = 1, .LAST = 1
    };

    MEM_WRITE(A_AFE_ADC_CONTROL, A_AFE_ADC_CONTROL__MEAS_STRT_STP);
    while (MEM_READ(A_AFE_ADC_CONTROL) &
           (A_AFE_ADC_CONTROL__PAT_GEN_BUSY | A_AFE_ADC_CONTROL__WAV_GEN_BUSY))
    { /* wait */ }

    int16_t raw = (int16_t)(MEM_READ(A_AFE_ADC_RESULT1) & 0xFFFF); /* electrode 3 -> ADC channel 3 */
    return SelfCapButton_Update(&button3, raw);
}
```

> 💡 **See also:** [Project A — Level & Proximity Sensing] uses R2V self-capacitance with per-electrode enter/exit thresholds to detect a liquid column or dense material behind a non-conductive wall, with a slow-tracking baseline to compensate for drift over a battery-powered device's operating life. Refer to the project guide for the complete threshold-tuning and sleep-cycle integration.

For full register details, see Dev Spec §4.4.7.1.8.3 (Electrode Vector Field Definitions) and §4.4.7.1.1 (Measurement Fundamentals), p.100, p.113–115.

---

<a id="section-11"></a>
## Section 11: Capacitive Sensing — Multi-Measurement Frames

<a id="section-11-1"></a>
### 11.1 Goal: Scan Multiple Electrodes in One Automated Frame

To scan a matrix (or any multi-electrode set) without CPU intervention between measurements, chain multiple descriptors and let the Pattern Generator step through them automatically. The CPU writes base addresses once, starts the frame, and reads a complete result block after the frame finishes.

The Pattern Generator was designed for exactly this use case: toggle one TX at a time and read up to 16 RX channels in parallel for each step (Dev Spec §4.4.7.1.8.7).

<a id="section-11-2"></a>
### 11.2 Chaining Descriptors for a Frame

Descriptors must be contiguous in RAM or Flash and each descriptor picks one Pattern, Electrode, Offset, and Misc Vector index. For a frame with N measurements:

1. Set `P_IDX` to select the per-measurement TX/RX polarity pattern.
2. Set `E_IDX`, `OS_IDX`, and `M_IDX` to whichever shared vector set that measurement uses.
3. Set `R_IDX = measurement_index` so results are ordered per frame step.
4. Clear `STOP` on all descriptors except the last one.
5. Set `LAST=1` on the final descriptor.

If you need to pause the frame and update static AFE control registers, set `P=1` on a descriptor and resume by writing `1` to `MEAS_PAUSED_CONT` in `ADC_CONTROL` (`0x05103C`).

<a id="section-11-3"></a>
### 11.3 Auto-Increment Through Measurement Patterns

`P_IDX` is the main auto-increment mechanism for multi-measurement scans: each descriptor points to a different Pattern Vector element while reusing shared Electrode/Offset/Misc vectors where possible.

For highest throughput, follow Dev Spec optimization guidance (§4.4.7.1.8.7):

- Choose RX electrodes mapped to unique ADC channels, so channels are measured in parallel instead of requiring extra passes.
- Group measurements with common references/offset settings, so settling happens once at frame start instead of between every descriptor.
- Add a final descriptor that drives electrodes to low-Z between scans to reduce power.

<a id="section-11-4"></a>
### 11.4 Result Memory Layout: `R2=0` vs `R2=1`

When `AUTO_STORE=1`, result placement is selected by descriptor bit `R2` (Dev Spec §4.4.7.3, Tables 62–65):

- `R2=0` (orthogonal matrix layout, Dot-Product friendly):
  `MEM_ADDR<X> = RSLT_BASE_ADDR + (2 * CH<X>_MAP * OMTRX_SIZE) + (2 * R_IDX)`
- `R2=1` (sequential per-measurement layout):
  `MEM_ADDR<X> = RSLT2_BASE_ADDR + (2 * CH<X>_MAP) + (2 * R_IDX * RSLT2_LEN)`

`RSLT_BASE_ADDR[26:24]` is `O_MATRIX_SIZE`, where matrix size = `(O_MATRIX_SIZE + 1) * 4`:

| `O_MATRIX_SIZE` | Matrix Size |
|---|---|
| 0 | 4x4 |
| 1 | 8x8 |
| 2 | 12x12 |
| 3 | 16x16 |
| 4 | 20x20 |
| 5 | 24x24 |
| 6 | 28x28 |
| 7 | 32x32 |

Use `R2=0` when your next stage is dot-product de-multiplexing; use `R2=1` when firmware wants each measurement's channel set contiguous in RAM.

<a id="section-11-5"></a>
### 11.5 Code Example: Scan a 4x4 Mutual-Cap Matrix in One Frame

This example uses 4 descriptors, each enabling one TX and 4 RX channels, then stores one full 4x4 frame into a sequential buffer (`R2=1`).

```c
#include "Gen6_1p3.h"
#include "MeasEngine_Gen6.h"

#define FRAME_TX_COUNT 4
#define FRAME_RX_COUNT 4

static const uint8_t txElectrodes[FRAME_TX_COUNT] = { 16, 17, 18, 19 };
static const uint8_t rxElectrodes[FRAME_RX_COUNT] = { 0, 1, 2, 3 };

static MeasEngineDescriptor_Gen6_t frameDesc[FRAME_TX_COUNT];
static Gen6_PatternVector_t framePattern[FRAME_TX_COUNT];
static Gen6_ElectrodeVector_t frameElec[1];
static Gen6_OffsetVector_t frameOff[1];
static Gen6_MiscVector_t frameMisc[1];
static int16_t frameRslt2[FRAME_TX_COUNT * FRAME_RX_COUNT];

void Run4x4Frame(void)
{
    uint32_t ctrl;

    memset(frameDesc, 0, sizeof(frameDesc));
    memset(framePattern, 0, sizeof(framePattern));
    memset(frameElec, 0, sizeof(frameElec));
    memset(frameOff, 0, sizeof(frameOff));
    memset(frameMisc, 0, sizeof(frameMisc));

    /* Map active RX channels contiguously in each measurement row. */
    frameElec[0].CH0_MAP = 0;
    frameElec[0].CH1_MAP = 1;
    frameElec[0].CH2_MAP = 2;
    frameElec[0].CH3_MAP = 3;

    /* All four RX electrodes stay in RX mode for every descriptor pattern. */
    for (uint32_t p = 0; p < FRAME_TX_COUNT; ++p)
    {
        for (uint32_t r = 0; r < FRAME_RX_COUNT; ++r)
        {
            SetElectrodeSel(&framePattern[p], &frameElec[0], rxElectrodes[r], ESEL_MODE_RX, 0, 0);
        }

        /* One TX line active per pattern; others driven low. */
        for (uint32_t t = 0; t < FRAME_TX_COUNT; ++t)
        {
            if (t == p)
                SetElectrodeSel(&framePattern[p], &frameElec[0], txElectrodes[t], ESEL_MODE_TX, 1, 1);
            else
                SetElectrodeSel(&framePattern[p], &frameElec[0], txElectrodes[t], ESEL_MODE_TX, 0, 0);
        }

        frameDesc[p].P_IDX  = (uint32_t)p;
        frameDesc[p].E_IDX  = 0;
        frameDesc[p].OS_IDX = 0;
        frameDesc[p].M_IDX  = 0;
        frameDesc[p].R_IDX  = (uint32_t)p;
        frameDesc[p].R2     = 1; /* Use RSLT2 sequential layout. */
        frameDesc[p].STOP   = (p == (FRAME_TX_COUNT - 1)) ? 1u : 0u;
        frameDesc[p].LAST   = (p == (FRAME_TX_COUNT - 1)) ? 1u : 0u;
        frameDesc[p].DR     = (p == (FRAME_TX_COUNT - 1)) ? 1u : 0u;
    }

    /* 0x05101C */ MEM_WRITE(A_AFE_DESC_BASE_ADDR, (uint32_t)frameDesc);
    /* 0x051024 */ MEM_WRITE(A_AFE_PAT_BASE_ADDR,  (uint32_t)framePattern);
    /* 0x051020 */ MEM_WRITE(A_AFE_ELEC_BASE_ADDR, (uint32_t)frameElec);
    /* 0x051028 */ MEM_WRITE(A_AFE_OS_BASE_ADDR,   (uint32_t)frameOff);
    /* 0x051030 */ MEM_WRITE(A_AFE_MISC_BASE_ADDR, (uint32_t)frameMisc);

    /* 0x051038: RSLT2_LEN=4 active channels, base=frameRslt2 */
    MEM_WRITE(A_AFE_RSLT2_BASE_ADDR,
              ((uint32_t)FRAME_RX_COUNT << A_AFE_RSLT2_BASE_ADDR__LEN_SHIFT) |
              ((uint32_t)frameRslt2 & A_AFE_RSLT2_BASE_ADDR__ADDR_MASK));

    ctrl = MEM_READ(A_AFE_ADC_CONTROL);
    ctrl &= ~A_AFE_ADC_CONTROL__AFE_CLK__MASK;
    ctrl |= A_AFE_ADC_CONTROL__AFE_CLK__INTERNAL | A_AFE_ADC_CONTROL__AUTO_STORE;
    /* 0x05103C */ MEM_WRITE(A_AFE_ADC_CONTROL, ctrl);

    /* 0x05103C: start one full frame */
    MEM_WRITE(A_AFE_ADC_CONTROL, ctrl | A_AFE_ADC_CONTROL__MEAS_STRT_STP);

    while (MEM_READ(A_AFE_ADC_CONTROL) &
           (A_AFE_ADC_CONTROL__PAT_GEN_BUSY | A_AFE_ADC_CONTROL__WAV_GEN_BUSY))
    { /* wait */ }

    /* frameRslt2 now contains 4 rows x 4 columns in descriptor order (R2=1). */
}
```

> 💡 **See also:** [Project B — Appliance Touch Panel] uses this frame-style descriptor chaining to scan many controls in one automated cycle so application logic can react to button, slider, and proximity states with one coherent frame of data. Refer to the project guide for the full production scan scheduler.

For full register details, see Dev Spec §4.4.7.1.8.7 (Measurement Set Optimizations), §4.4.7.3 (AFE Measurement Results), and §4.4.7.6 (`RSLT_BASE_ADDR` / `RSLT2_BASE_ADDR` / `ADC_CONTROL`).

---

<a id="section-12"></a>
## Section 12: Noise Immunity and Signal Integrity

<a id="section-12-1"></a>
### 12.1 Goal: Improve SNR Before Changing Detection Logic

In noisy environments (motor drives, relay switching, AC mains coupling), tune the measurement chain first (stimulus frequency, OSR, filter behavior, and shield drive) before compensating in application logic. Gen6 gives direct controls for this in Pattern, Misc, Electrode, and AFE control registers.

<a id="section-12-2"></a>
### 12.2 AFE Settings That Directly Affect Noise Performance

Use these controls first when you see unstable baselines or intermittent false detections:

| Control | Location | Effect |
|---|---|---|
| `QuantUSR[1:0]` | Misc Vector bits 15:14 | Under-sampling ratio for SDM/filter path. Lower under-sampling (e.g. `0`) gives higher effective OSR and better noise averaging at higher time/power cost. |
| `MaxTogsPerMeas[1:0]` | Misc Vector bits 19:18 | Caps QUANT_EN events (4/8/32 options) and shapes total measurement duration/noise averaging behavior. |
| Decimation filter coefficients | Register file via `RF_ADDR`/`RF_DATA` with `DEC_FILT_CFG`/`FILT_ACC_START` | Filter shape and OSR ceiling; coefficient count and area-under-curve define resolution and dynamic range. |
| `SDM_RANGE` | Electrode Vector bit 14 | `0` = low gain / high SNR range (default recommendation). `1` = high gain / lower SNR range; use when needed to avoid clipping under large peaks. |
| `CSx_SEL_G[2:0]` | Electrode Vector bits 11:9 | AFE attenuation capacitor magnitude (0.47 pF to 6.22 pF, approx -5.7 dB to -22.6 dB). Larger attenuation can improve headroom in noisy conditions. |
| `INCR_ADC_DIS` | `ADC_MEAS_CONFIG` bit 2 (`0x051008`) | `0` incremental mode resets SDMs each measurement (recommended for interleaved patterns). `1` non-incremental can reduce variation for repeated identical patterns. |

For frame-level throughput/noise trade-offs, the Decimation Filter section explains that higher effective OSR improves averaging while increasing measurement time; under-sampling trades resolution for speed/power while keeping numerical dynamic range consistent (Dev Spec §4.4.7.2.7).

<a id="section-12-3"></a>
### 12.3 Driven Shield (DS) for Parasitic Rejection

Driven Shield is a first-line hardware noise/parasitic mitigation tool in self-cap modes:

- `DS_MODE_SEL=01` static DS at mid reference.
- `DS_MODE_SEL=10` toggled DS between low/high references.
- `DS_MODE_SEL=11` ramped DS between low/high references (`CC2_Vref_Ramp_Cnt` in `WF_CONFIG`, `0x051018`).

When driving larger DS loads, `DS_SD_EN` (bit 16, `ADC_MEAS_CONFIG`, `0x051008`) enables a low-impedance DS path to electrode 0 when configured as DS output. The Dev Spec also calls out that DS connections to the RX references should have as little added noise/interference as possible (§4.4.7.1.2.2.1).

<a id="section-12-4"></a>
### 12.4 Oversampling Trade-Offs (OSR vs. Frame Rate)

Practical rule from the AFE filter/accumulator model:

- More effective OSR (lower under-sampling, longer measurement) improves SNR/ENOB.
- Less effective OSR (higher under-sampling, shorter measurement) lowers power and latency but increases noise.

Dev Spec notes that very low oversample configurations can be inaccurate; avoid extreme low-OSR setups for production sensing (see note in §4.4.7.2.7).

<a id="section-12-5"></a>
### 12.5 PCB/Shielding Considerations

The Dev Spec provides high-level electrical guidance for DS and reference-noise sensitivity but does not provide a full PCB routing rule set in §4.4.7. Use it this way:

1. Keep DS/reference paths low-noise and avoid coupling from high-current switching nodes.
2. Use Driven Shield on neighboring electrodes in self-cap arrays to reduce parasitic loading.
3. Validate chosen sample frequencies against measured ambient noise (RX enabled, TX off), then lock to the quietest band.

<a id="section-12-6"></a>
### 12.6 Code Example: Noise-Tuned Self-Cap Profile (High-Noise Environment)

This snippet shows a measurement profile intended for electrically noisy installations: maximize effective averaging first, then reduce OSR only if frame-rate targets require it.

```c
#include "Gen6_1p3.h"
#include "MeasEngine_Gen6.h"

void ConfigureNoiseRobustProfile(Gen6_ElectrodeVector_t *elec, Gen6_MiscVector_t *misc)
{
    uint32_t wf;
    uint32_t adcMeas;

    /* Misc Vector tuning: prioritize noise averaging. */
    misc->QuantUSR       = 0; /* highest effective OSR (USR=1) */
    misc->MaxTogsPerMeas = 3; /* up to 32 QUANT_EN events */
    misc->QuantEnB4Phi   = 1; /* 4 pre-settle toggles before PHI_1 */

    /* Electrode Vector tuning: keep high-SNR range unless clipping is observed. */
    elec->SDM_RANGE = 0; /* Dev Spec recommendation default */
    elec->DS_MODE_SEL = 2; /* toggle DS low/high for self-cap stimulus */

    /* 0x051018 WF_CONFIG: example frame-level frequency extension (FEEC/FEEM). */
    wf = MEM_READ(A_AFE_WF_CONFIG);
    wf &= ~(A_AFE_WF_CONFIG__FEEC_MASK | A_AFE_WF_CONFIG__FEEM_MASK);
    wf |= (3u << A_AFE_WF_CONFIG__FEEC_SHIFT); /* FEEC = 3 */
    wf |= (1u << A_AFE_WF_CONFIG__FEEM_SHIFT); /* FEEM = x2 */
    MEM_WRITE(A_AFE_WF_CONFIG, wf);

    /* 0x051008 ADC_MEAS_CONFIG: enable strong DS drive when DS load is heavy. */
    adcMeas = MEM_READ(A_AFE_ADC_MEAS_CONFIG);
    adcMeas |= (1u << 16); /* DS_SD_EN */
    adcMeas &= ~(1u << 2); /* INCR_ADC_DIS = 0 (incremental mode) */
    MEM_WRITE(A_AFE_ADC_MEAS_CONFIG, adcMeas);
}
```

To choose the quietest operating point, run a short RX-on/TX-off measurement sweep over several sample-frequency settings and compare raw standard deviation. Keep the frequency with the lowest ambient-noise variance, then tighten thresholds.

> 💡 **See also:** [Project A — Level & Proximity Sensing] uses low-rate self-cap scans, sleep between frames, and per-electrode thresholds in electrically noisy real-world installations. Refer to the project guide for the complete noise characterization and threshold-tuning workflow.

For full register details, see Dev Spec §4.4.7.1.8.5 (Misc Vector), §4.4.7.1.8.7 (Measurement Set Optimizations), §4.4.7.2.6–§4.4.7.2.7 (Decimation Filter and ADC Accumulators), and §4.4.7.6 (`ADC_MEAS_CONFIG`, `WF_CONFIG`).

---

<a id="section-13"></a>
## Section 13: Dot-Product Engine (Overview)

<a id="section-13-1"></a>
### 13.1 What It Does and When to Use It

When implementing large mutual-cap sensors (ie touchpad), and you are needing to get high-resolution images, the Dot-Product Engine is the next natural step of processing those measurements. The Dot-Product Engine de-multiplexes ADC measurements using an orthogonal code matrix. Use it when the AFE stores results in the `R2=0` layout and you want those results rearranged for matrix decode instead of being consumed directly as raw frame data.

The Dev Spec calls out three practical pieces of this flow:

- the orthogonal matrix must be transposed before storing it in RAM,
- the raw AFE results are stored in RAM at `RSLT_BASE_ADDR`, and
- the dot-product engine reads those results, de-multiplexes them, and writes the output to a de-mux buffer.

The dot-product block is also where compensation data, lock release behavior, and output shift settings are applied.

<a id="section-13-2"></a>
### 13.2 Set Up Dot-Product Computations on AFE Results

The core registers are:

| Register | Purpose |
|---|---|
| `A_DP_OMTRX_BASE_ADDR` (`0x051804`) | Orthogonal matrix base address |
| `A_DP_RSLT_BASE_ADDR` (`0x051808`) | Raw AFE result base address and number of ADCs |
| `A_DP_DMUX_BASE_ADDR` (`0x05180C`) | De-multiplexed output base address |
| `A_DP_COMP_BASE_ADDR` (`0x051800`) | Compensation buffer base address |
| `A_DP_CONFIG` (`0x051810`) | Dot-product control |
| `A_DP_STATUS` (`0x051814`) | Status/diagnostic state |

The important `A_DP_CONFIG` bits are:

| Bit(s) | Name | Meaning |
|---|---|---|
| 0 | `START` | Start a dot-product operation |
| 1 | `DOT_PROD_EN` | Enable the dot-product engine |
| 2 | `INT_EN` | Enable dot-product interrupt |
| 3 | `USE_COMP` | Use compensation buffer as the initial accumulation value |
| 6:4 | `O_MATRIX_SIZE` | Orthogonal matrix size (`4x4` to `32x32`) |
| 12:8 | `NUM_BEFORE_DMUX` | Number of measurements before de-mux starts |
| 19:16 | `COMP_SHIFT_UP` | Shift compensation values up before accumulation |
| 23:20 | `DMUX_SHIFT_DOWN` | Shift de-mux results down |
| 28:24 | `LOCK_RELEASE_NUM` | How many items to process before temporarily releasing the lock |
| 30 | `LOCK_RELEASE_EN` | Enable lock release behavior |
| 31 | `RESUME_SEL` | Resume selection behavior |

When `USE_COMP=1`, the comp value read from `A_DP_COMP_BASE_ADDR` must already be the *inverted* value of the desired compensation, since it's used directly as the initial (negative-direction) accumulator seed after being shifted by `COMP_SHIFT_UP` (Dev Spec §4.4.8.3).

`A_DP_RSLT_BASE_ADDR` packs the number of ADCs and the raw result address:

```c
((numAdc << A_DP_RSLT_BASE_ADDR__NUM_ADC_SHIFT) & A_DP_RSLT_BASE_ADDR__NUM_ADC_MASK) |
((uint32_t)rawResultBase & A_DP_RSLT_BASE_ADDR__RSLT_ADDR_MASK)
```

<a id="section-13-3"></a>
### 13.3 Code Example: Start Dot-Product on a Raw Result Buffer

This example sets up a 4x4 dot-product decode for one frame, then starts the engine manually.

```c
#include "Gen6_1p3.h"

void StartDotProductDecode(uint32_t *orthogonalMatrix,
                           uint32_t *rawResultBase,
                           uint32_t *dmuxBase,
                           uint32_t *compBase,
                           uint32_t numAdc)
{
    uint32_t dpConfig;

    /* The orthogonal matrix must already be transposed in RAM. */
    MEM_WRITE(A_DP_OMTRX_BASE_ADDR, (uint32_t)orthogonalMatrix);
    MEM_WRITE(A_DP_DMUX_BASE_ADDR,  (uint32_t)dmuxBase);
    MEM_WRITE(A_DP_COMP_BASE_ADDR,  (uint32_t)compBase);
    MEM_WRITE(A_DP_RSLT_BASE_ADDR,
              ((numAdc << A_DP_RSLT_BASE_ADDR__NUM_ADC_SHIFT) & A_DP_RSLT_BASE_ADDR__NUM_ADC_MASK) |
              ((uint32_t)rawResultBase & A_DP_RSLT_BASE_ADDR__RSLT_ADDR_MASK));

    dpConfig = 0;
    dpConfig |= A_DP_CONFIG__DOT_PROD_EN;
    dpConfig |= A_DP_CONFIG__INT_EN;
    dpConfig |= A_DP_CONFIG__USE_COMP;
    dpConfig |= (0u << A_DP_CONFIG__O_MATRIX_SIZE_SHIFT);    /* 4x4 */
    dpConfig |= (1u << A_DP_CONFIG__NUM_BEFORE_DMUX_SHIFT);   /* de-mux after one frame */
    dpConfig |= (0u << A_DP_CONFIG__COMP_SHIFT_UP_SHIFT);
    dpConfig |= (0u << A_DP_CONFIG__DMUX_SHIFT_DOWN_SHIFT);
    dpConfig |= A_DP_CONFIG__START;

    MEM_WRITE(A_DP_CONFIG, dpConfig);

    while (MEM_READ(A_DP_CONFIG) & A_DP_CONFIG__RUNNING)
    {
        /* wait for completion */
    }
}
```

<a id="section-13-4"></a>
### 13.4 Reading Dot-Product Output

The de-multiplexed data is written to the buffer pointed to by `A_DP_DMUX_BASE_ADDR`. If `USE_COMP=1`, the initial accumulation starts from the compensation buffer. `A_DP_MAX_PRE_DMUX`, `A_DP_MIN_PRE_DMUX`, `A_DP_MAX_POST_DMUX`, and `A_DP_MIN_POST_DMUX` provide diagnostic extremes that are useful when validating scaling or clipping.

> 💡 **See also:** [Project B — Appliance Touch Panel] uses multi-electrode frame data where dot-product de-multiplexing is the natural next step after a raw scan completes. Refer to the project guide for the frame-processing and UI-state update pipeline.

For full register details, see Dev Spec §4.4.8 (Dot-Product Engine), p.144–147, and the AFE Measurement Results section for the raw result layout used as dot-product input.

---

<a id="section-14"></a>
## Section 14: Interrupts

<a id="section-14-1"></a>
### 14.1 Interrupt Model and Vector Overview

Gen6 uses vectored interrupts. The CPU interrupt vector numbers exposed in the platform header are:

| Source | Vector |
|---|---|
| Timer 0 | `VectorNumber_Vtimer0` (`0`) |
| Timer 1 | `VectorNumber_Vtimer1` (`1`) |
| UART 0 | `VectorNumber_Vuart0` (`2`) |
| UART 1 | `VectorNumber_Vuart1` (`3`) |
| AFE | `VectorNumber_Vafe` (`4`) |
| Dot-Product Engine | `VectorNumber_VdotProduct` (`5`) |
| GPIO | `VectorNumber_Vgpio` (`9`) |
| I2C Client | `VectorNumber_Vi2cSlave` (`12`) |
| I2C Host | `VectorNumber_Vi2cMaster` (`16`) |

The basic interrupt workflow is the same everywhere: enable the source at the peripheral, unmask it in the CPU interrupt controller, service the cause in the ISR, then clear the source that latched the interrupt.

<a id="section-14-2"></a>
### 14.2 GPIO Interrupts

GPIO interrupts are configured with these registers (Dev Spec §4.4.9.4 and Table 73):

| Register | Purpose |
|---|---|
| `A_GPIO_INT_EN` (`0x052030`) | Enable GPIO pins as interrupt sources |
| `A_GPIO_INT_MASK` (`0x052034`) | Mask individual GPIO interrupt sources |
| `A_GPIO_INT_TYPE` (`0x052038`) | Level-sensitive or edge-sensitive mode |
| `A_GPIO_INT_BOTH_EDGE` (`0x05203C`) | For edge mode, choose both edges or a single edge |
| `A_GPIO_INT_POL` (`0x052040`) | For edge/level mode, choose rising/high or falling/low polarity |
| `A_GPIO_INT_MSK_FLGS` (`0x052044`) | Masked interrupt status |
| `A_GPIO_INT_RAW_FLGS` (`0x052048`) | Raw sticky interrupt flags; clear by writing 1s |
| `A_GPIO_SYNC_EN` (`0x05204C`) | Synchronize level-sensitive GPIO interrupts to `cpuclk` |

The Dev Spec notes that level-sensitive interrupts stay asserted until the source is cleared, and that very short pulses can produce noisy edge triggers. For production firmware, keep `A_GPIO_SYNC_EN` enabled for synchronous sampling unless you have a specific latency reason not to.

```c
#include "Gen6_1p3.h"

static volatile uint32_t g_buttonEvent;

void ButtonIrq_Init(uint32_t pin)
{
    uint32_t bit = (1u << pin);

    MEM_WRITE(A_GPIO_INT_TYPE,  MEM_READ(A_GPIO_INT_TYPE)  | bit);         /* edge-sensitive */
    MEM_WRITE(A_GPIO_INT_POL,   MEM_READ(A_GPIO_INT_POL)   | bit);         /* rising/high */
    MEM_WRITE(A_GPIO_INT_BOTH_EDGE, MEM_READ(A_GPIO_INT_BOTH_EDGE) & ~bit);/* single edge */
    MEM_WRITE(A_GPIO_INT_MASK,  MEM_READ(A_GPIO_INT_MASK)  & ~bit);        /* unmask */
    MEM_WRITE(A_GPIO_INT_EN,    MEM_READ(A_GPIO_INT_EN)    | bit);        /* enable source */
    MEM_WRITE(A_GPIO_SYNC_EN,   MEM_READ(A_GPIO_SYNC_EN)   | bit);        /* sync to cpuclk */
}

void GPIO_IRQHandler(void)
{
    uint32_t pending = MEM_READ(A_GPIO_INT_MSK_FLGS);

    if (pending != 0)
    {
        g_buttonEvent |= pending;
        MEM_WRITE(A_GPIO_INT_RAW_FLGS, pending); /* W1C */
    }
}
```

<a id="section-14-3"></a>
### 14.3 AFE Interrupts

The AFE interrupt fires when a measurement completes and `INT_EN = 1` in `ADC_CONTROL` (`0x05103C`). Set `DR = 1` in the descriptor that should generate the interrupt, then clear `MEAS_END_INT` by writing 1 back to it inside the ISR.

```c
#include "Gen6_1p3.h"

static volatile bool g_measurementReady;

void AfeIrq_Enable(void)
{
    MEM_WRITE(A_AFE_ADC_CONTROL,
              MEM_READ(A_AFE_ADC_CONTROL) | A_AFE_ADC_CONTROL__INT_EN);
}

void AFE_IRQHandler(void)
{
    uint32_t ctrl = MEM_READ(A_AFE_ADC_CONTROL);

    if (ctrl & A_AFE_ADC_CONTROL__MEAS_END_INT)
    {
        MEM_WRITE(A_AFE_ADC_CONTROL, ctrl | A_AFE_ADC_CONTROL__MEAS_END_INT); /* W1C */
        g_measurementReady = true;
    }
}
```

<a id="section-14-4"></a>
### 14.4 UART, I2C, and Timer Interrupts

UART interrupts are enabled by ORing `A_UART_CONTROL__TXIE`, `A_UART_CONTROL__RXIE`, and `A_UART_CONTROL__RXBIE` into either port's `CONTROL` register (`A_UART0_CONTROL` at `0x04D00C` or `A_UART1_CONTROL` at `0x04E00C` — the bit names are shared since both UARTs use an identical register layout). The `STATUS` register exposes sticky error flags such as `TXO`, `RXO`, `RXB`, `FE`, and `PE`; these clear by writing 1 back to them (see Section 5.6).

I2C interrupt sources are enabled in `A_I2C_IRQ_MASK`: `START`, `ADDR`, `RX_DATA`, `TX_DATA`, `STOP`, and `ALT_ADDR`. `NACK` is reported only as an `A_I2C_FLAG` bit (checked alongside `TX_DATA` — see Section 6.5) and has no corresponding `IRQ_MASK` enable of its own. As established in Section 6.1, clear the clock-stretching flags (`ADDR`, `RX_DATA`, `TX_DATA`, `ALT_ADDR`) by writing the handled `FLAG` bits back, not `FLAG_CLR` — reserve `FLAG_CLR` for bulk-clearing all flags at once (e.g. during init).

Timer 0 and Timer 1 expose `A_TMR0_CTRL`/`A_TMR0_STAT` and `A_TMR1_CTRL`/`A_TMR1_STAT`, but see Section 15.2 — their control-bit encoding comes from the eSi-RISC toolchain SDK, so use the `TimerLib` driver rather than writing these bits by hand.

<a id="section-14-5"></a>
### 14.5 Best Practices

Keep ISRs short: capture state, clear the source, and defer work to task context. If multiple interrupts can fire together, clear the highest-priority source first so you do not retrigger on stale status. For GPIO edge interrupts, prefer synchronous sampling (`A_GPIO_SYNC_EN`) unless you specifically need asynchronous behavior.

> 💡 **See also:** [Project A — Level & Proximity Sensing] uses GPIO-driven wake/indicator paths around low-power scan loops. [Project B — Appliance Touch Panel] uses AFE completion interrupts to move from a fresh scan frame into UI state updates and peripheral control. Refer to the project guides for the full application event flow.

For full register details, see Dev Spec §4.4.6.9 (System Control Registers), §4.4.7.4 (AFE Interrupt), §4.4.9.4–§4.4.9.5 (GPIO Interrupt and Control Registers), §4.4.10.4 (I2C Client Control Registers), and the UART / timer register tables in §4.4.3 (UARTs) and §4.4.1 (General Timer).

---

<a id="section-15"></a>
## Section 15: Timers & Watchdog

<a id="section-15-1"></a>
### 15.1 Goal: Generate Periodic Timing and Detect Stalls

Gen6 exposes two general-purpose timers, a dedicated PWM-timer channel that can act as a low-power ("T64") timer, and a watchdog timer. Use the general timers for periodic scheduling, timestamping, and software-driven delays; use the watchdog to detect firmware stalls and force a reset if the main loop stops servicing it.

The two general timers are the eSi-RISC CPU's built-in **multichannel timer** IP blocks, memory-mapped at the same addresses the Dev Spec calls Timer 0 / Timer 1:

| Block | Registers | Purpose |
|---|---|---|
| Timer 0 | `A_TMR0_COUNT` (`0x04B000`), `A_TMR0_COMP` (`0x04B004`), `A_TMR0_STAT` (`0x04B008`), `A_TMR0_CTRL` (`0x04B00C`) | Counter, wrap/compare value, status, control |
| Timer 1 | `A_TMR1_COUNT` (`0x04B010`), `A_TMR1_COMP` (`0x04B014`), `A_TMR1_STAT` (`0x04B018`), `A_TMR1_CTRL` (`0x04B01C`) | Counter, wrap/compare value, status, control |
| Watchdog | `A_WDT_COUNT` (`0x04C000`), `A_WDT_CTRL` (`0x04C004`), `A_WDT_UNLK1` (`0x04C008`), `A_WDT_UNLK2` (`0x04C00C`) | Count, enable, unlock sequence |

The reset controller records watchdog-caused resets in `A_SYS_RST_STAT__WDT_RST`.

`[NEEDS ENGINEERING REVIEW]` — the exact bit encoding of `A_TMR0_CTRL`/`A_TMR1_CTRL` (enable, one-shot vs. continuous, wrap-interrupt-enable) is defined by the eSi-RISC CPU vendor's toolchain SDK (`esirisc/multichannel_timer.h`, shipped with the compiler, not the Cirque Dev Spec) as `ESI_MULTICHANNEL_TIMER_*` constants. Don't hand-derive these bits — use the driver described below, which already encodes them correctly.

<a id="section-15-2"></a>
### 15.2 General Timer Usage (Recommended: `TimerLib`)

The IDE ships a timer driver (`Environment/Gen6/Platform/TimerLib.c`, `TimerHw.h`) that wraps both eSi-RISC timers and the low-power PWM/T64 channel behind one API, so firmware never has to hand-encode `ESI_MULTICHANNEL_TIMER_*` control bits:

```c
#include "TimerHw.h"

static volatile bool g_tick;

void MyTickHandler(void)
{
    g_tick = true;
}

void StartOneMsTick(void)
{
    /* periodic, 1000us period, does not need to run during low-power sleep */
    TimerCtx_t *tick = Timer_Init(TimerType_Periodic, MyTickHandler, 1000, false);
    (void)tick; /* keep the handle if you need Timer_Stop/Timer_SetPeriod later */
}
```

Internally, `Timer_Start()` programs the real registers directly on the eSi-RISC timer struct overlaying `A_TMR0_*`/`A_TMR1_*`:

```c
/* Environment/Gen6/Platform/TimerLib.c */
ensilica_timer[index].hw->wrap_comparator = timer->period_reg_value;
ensilica_timer[index].hw->control =
    ((timer->type == TimerType_Oneshot) ? ESI_MULTICHANNEL_TIMER_SINGLE_SHOT
                                         : ESI_MULTICHANNEL_TIMER_CONTINUOUS)
    | ESI_MULTICHANNEL_TIMER_ENABLE | ESI_MULTICHANNEL_TIMER_WRAP_INT_ENABLE;
```

and its ISR clears the wrap/overflow status and acknowledges the CPU interrupt vector before running the registered handler:

```c
uint32_t stat = ensilica_timer[index].hw->status;
ensilica_timer[index].hw->status = ESI_MULTICHANNEL_TIMER_WRAP | ESI_MULTICHANNEL_TIMER_WRAP_OVERFLOW;
esi_interrupt_acknowledge(VectorNumber_Vtimer0); /* or VectorNumber_Vtimer1 */
```

`TimerType_Periodic` restarts automatically on terminal count; `TimerType_Oneshot` stops itself (`hw->control = 0`) after firing once; `TimerType_FreeRun` counts to its maximum value with no compare event, useful for elapsed-time measurement via `Timer_GetValue()`.

<a id="section-15-3"></a>
### 15.3 Watchdog Timer

The watchdog requires an unlock sequence before its count or control registers can be written. The verified, working sequence — taken directly from `Environment/Gen6/Platform/WatchDog_Gen6.c` — is:

```c
/* Environment/Gen6/Platform/WatchDog_Gen6.c */
static void Watchdog_Unlock(void)
{
    _watchdog.unlock1 = 0x1234;
    _watchdog.unlock2 = 0x5665;
    _watchdog.unlock1 = 0x4321;
}
```

The reload count is derived from a microsecond timeout using the WDT's clock rate (37.5 MHz, assuming the default `CPUCLK` divide-by-2 configuration from Section 2's initialization sequence):

```c
#define SYS_CPUCLK_VALUE (2)
#define WDT_COUNTS_PER_MICROSECOND ((75000000u / SYS_CPUCLK_VALUE) / 1000000u)

void Watchdog_Start(uint32_t usTimeout)
{
    watchdogCount = usTimeout * WDT_COUNTS_PER_MICROSECOND;
    Watchdog_Unlock();
    _watchdog.counter = watchdogCount;
    Watchdog_Unlock();
    _watchdog.control = 0x01; /* enable */
}

void Watchdog_Kick(void)
{
    Watchdog_Unlock();
    _watchdog.counter = watchdogCount; /* reload before it reaches terminal count */
}

void Watchdog_Stop(void)
{
    Watchdog_Unlock();
    _watchdog.control = 0x00;
}
```

Call `Watchdog_Start(usTimeout)` once during init, then call `Watchdog_Kick()` periodically from a point in the main loop that only executes when firmware is healthy — if the loop stalls, the watchdog reaches terminal count and resets the device. To force an intentional watchdog reset (e.g. for test), start the watchdog with a short timeout and stop kicking it.

At boot, check whether the last reset was watchdog-caused:

```c
bool Watchdog_WasResetCause(void)
{
    return (_SysController.RST_STAT & A_SYS_RST_STAT__WDT_RST) != 0;
}
```

<a id="section-15-4"></a>
### 15.4 Sleep / Wake and the Low-Power Timer (64 kHz Oscillator)

The Dev Spec defines four oscillator-level power states — ACTIVE, IDLE, SLEEP, SHUTDOWN (Dev Spec §4.4.6.7) — where IDLE stops the 75 MHz oscillator but keeps the 64 kHz oscillator running, and SLEEP stops both until a wake source restarts them. `Environment/Gen6/Platform/PowerLib.c` implements this transition; `Power_SuspendCPU_LowFreqeuncyClock()` is the real, working implementation:

```c
/* Environment/Gen6/Platform/PowerLib.c (abridged) */
reg = _SysController.CPUCLK;
_SysController.CPUCLK = (reg & ~A_SYS_CPUCLK__CPUCLK_SEL_MASK) | A_SYS_CPUCLK__CPUCLK_SEL_64KHzOSC;
while ((_SysController.CPUCLK & A_SYS_CPUCLK__CPUCLK_SEL_ST_MASK) != A_SYS_CPUCLK__CPUCLK_SEL_ST_64KHzOSC)
    ;

_SysController.OSC1 = A_SYS_OSC1__OSC75M_DISABLE; /* stop the 75MHz oscillator */

esi_interrupt_wait_masked(0xFFFFFFFF); /* wait for any interrupt, without unmasking yet */

while ((_SysController.OSC1 & A_SYS_OSC1__OSC75M_STATE) != A_SYS_OSC1__OSC75M_STATE)
{
    _SysController.OSC1 = 0; /* restart 75MHz oscillator */
}

reg = _SysController.CPUCLK;
_SysController.CPUCLK = (reg & ~A_SYS_CPUCLK__CPUCLK_SEL_MASK) | A_SYS_CPUCLK__CPUCLK_SEL_75MHzOSC;
while ((_SysController.CPUCLK & A_SYS_CPUCLK__CPUCLK_SEL_ST_MASK) != A_SYS_CPUCLK__CPUCLK_SEL_ST_75MHzOSC)
    ;

esi_interrupt_enable();
```

Key points from the real implementation:

- A dedicated low-power timer (`Timer_Init(..., mustBeActiveInLowPower = true)`) is armed with the maximum suspend time before entering this sequence, so the CPU always wakes even if no other interrupt occurs. On Gen6, that low-power-capable timer is the PWM "T64" channel, clocked by the 64 kHz oscillator so it keeps running while the 75 MHz oscillator is stopped.
- Do not suspend while I2C is mid-transaction (`_I2cSlave.CTL & (A_I2C_CTL__BUSY | A_I2C_CTL__EN)`); the real code checks this and bails out of the suspend call if true.
- The wait-for-interrupt step uses `esi_interrupt_wait_masked(0xFFFFFFFF)` (interrupts stay masked) rather than `esi_interrupt_enable_and_wait()`, specifically because the I2C block will not function correctly if its interrupt is serviced while still on the 64 kHz clock.
- After waking, elapsed low-power time must be added back to the software timestamp (`AddTimeToTimestamp(Timer_GetValue(LowPowerTimer))`) since the timestamp timer does not run while `OSC75M` is disabled.

`[NEEDS ENGINEERING REVIEW]` — the real implementation includes a documented eSi-RISC hardware erratum around instruction alignment of the `wait` instruction; if you reimplement this sequence instead of calling `PowerLib`'s functions directly, review that alignment workaround in `PowerLib.c` before shipping.

For full register details, see Dev Spec §4.4.6.5 (Reset Overview), §4.4.6.6–§4.4.6.7 (Clock Controller and Oscillator Operation by Firmware Power State), and the reference implementations in `WatchDog_Gen6.c`, `TimerLib.c`, and `PowerLib.c`.

---

<a id="section-16"></a>
## Section 16: Power Management

<a id="section-16-1"></a>
### 16.1 Goal: Turn Off What You Are Not Using

The fastest path to lower power on Gen6 is to gate clocks to peripherals you are not actively using, then move the CPU and AFE onto the lowest clock source that still supports the current task. The Dev Spec calls out that most peripherals have independent clock enables and that disabling unused clock domains saves power.

| Register | Purpose |
|---|---|
| `A_SYS_CLKS_DISABLE` (`0x0508C8`) | Disable individual peripheral clock domains |
| `A_SYS_CPUCLK` (`0x050808`) | Select CPU / system clock source and auto-switch behavior |
| `A_SYS_AFECLK` (`0x050830`) | AFE clock divider control |
| `A_SYS_OSC1` (`0x050800`) | 75 MHz oscillator control |
| `A_SYS_OSC2` (`0x050804`) | 64 kHz oscillator control |

<a id="section-16-2"></a>
### 16.2 Clock Gating Individual Peripherals (`CLK_DIS` Bits)

`A_SYS_CLKS_DISABLE` gates these clock domains:

| Bit | Domain |
|---|---|
| `A_SYS_CLKS_DISABLE__DFC` (`0x01`) | Data Flow Controller |
| `A_SYS_CLKS_DISABLE__AFE_CTRL` (`0x02`) | AFE Controller |
| `A_SYS_CLKS_DISABLE__DOT_PROD` (`0x04`) | Dot-Product Engine |
| `A_SYS_CLKS_DISABLE__PS2` (`0x08`) | PS/2 |
| `A_SYS_CLKS_DISABLE__I2C` (`0x10`) | I2C |
| `A_SYS_CLKS_DISABLE__GPIO` (`0x20`) | GPIO |
| `A_SYS_CLKS_DISABLE__PWM` (`0x40`) | PWM |
| `A_SYS_CLKS_DISABLE__FLASH_CTRL` (`0x80`) | Flash Controller |

Two real, in-repo examples of this pattern:

**Boot-time gating of an unused block** (`Environment/Gen6/Platform/PlatformFunctions.c`, `Platform_Setup()`):

```c
_SysController.CPUCLK = 2;   /* 75MHz osc / 2 = 37.5MHz sys_clk */
_SysController.AFECLK = 2;   /* AFE clock = 37.5MHz */
_SysController.CLKS_DISABLE = A_SYS_CLKS_DISABLE__PS2; /* PS/2 unused on this project */
```

**Gating the AFE and DFC together with the AFE power sequencing** (`Generic/AFE/Gen6/AfePwrMgmt_Gen6.c`):

```c
static void TurnOnAfe(void)
{
    /* ...LDO/reference enables omitted... */

    GEN6_REG_WRITE(_AFE.ADC_CONTROL, A_AFE_ADC_CONTROL,
        (GEN6_REG_READ(_AFE.ADC_CONTROL, A_AFE_ADC_CONTROL) & ~A_AFE_ADC_CONTROL__AFE_CLK__MASK)
        | A_AFE_ADC_CONTROL__AFE_CLK__INTERNAL);

    GEN6_REG_WRITE(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE,
        GEN6_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE)
        & ~(A_SYS_CLKS_DISABLE__AFE_CTRL | A_SYS_CLKS_DISABLE__DFC));
}

static void TurnOffAfe(void)
{
    /* ...LDO/reference disables omitted... */

    GEN6_REG_WRITE(_AFE.ADC_CONTROL, A_AFE_ADC_CONTROL,
        (GEN6_REG_READ(_AFE.ADC_CONTROL, A_AFE_ADC_CONTROL) & ~A_AFE_ADC_CONTROL__AFE_CLK__MASK)
        | A_AFE_ADC_CONTROL__AFE_CLK__DISABLED);

    GEN6_REG_WRITE(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE,
        GEN6_REG_READ(_SysController.CLKS_DISABLE, A_SYS_CLKS_DISABLE)
        | (A_SYS_CLKS_DISABLE__AFE_CTRL | A_SYS_CLKS_DISABLE__DFC));
}
```

Gate a block only after you are done using it, and re-enable it before you next need it — `TurnOnAfe()`/`TurnOffAfe()` pair the AFE clock select (`AFE_CLK__INTERNAL`/`AFE_CLK__DISABLED`) with the `AFE_CTRL`/`DFC` clock-domain gates so both the AFE's own clock and its bus access are disabled together.

<a id="section-16-3"></a>
### 16.3 Sleep Modes and Wake Sources

The Dev Spec's firmware-visible oscillator states:

| Mode | High-speed oscillator | Low-speed oscillator | Summary |
|---|---|---|---|
| ACTIVE | Running | Running | Normal operation |
| IDLE | Stopped | Running | Manual low-power mode |
| SLEEP | Stopped | Stopped | Standby entered by host instruction |
| SHUTDOWN | Off | Off | LDO output off |

`Environment/Gen6/Platform/PowerLib.c` implements both a normal suspend and a low-frequency-clock suspend:

- `Power_SuspendCPU(maxSuspendTimeInUs)` — arms the low-power timer, then calls `esi_interrupt_enable_and_wait()` to sleep on the current (75 MHz) clock until any enabled interrupt occurs.
- `Power_SuspendCPU_LowFreqeuncyClock(maxSuspendTimeInUs)` — additionally switches the system clock to the 64 kHz oscillator and disables the 75 MHz oscillator before waiting, for deeper power savings (see Section 15.4 for the exact sequence). It automatically falls back to `Power_SuspendCPU()` if PWM output is active, and refuses to suspend while I2C has a transaction in progress.

Both functions are exposed through a function-pointer table (`Cirque_PowerApi`) so application code and the `PowerManager` task never need to know which suspend strategy is in use.

<a id="section-16-4"></a>
### 16.4 Low-Power Sensing Configuration (Recommended: `PowerManager`)

`Generic/PowerManagement/PowerManager.c` is the SDK's task-based policy layer on top of `PowerLib`. Call `PowerManager_Init()` once at boot with a maximum suspend time, then call `PowerManager_Process()` once per main-loop iteration:

```c
#include "PowerManager.h"

/* During init: */
PowerManager_Init(200000, &GlobalConfig_RO.power.configDataHeader.nonPersistData);

/* In the main loop, every iteration: */
PowerManager_Process();
```

`PowerManager_Process()` computes how much time remains until the next scheduled wake (based on the app's own timestamp-driven scheduling), then calls `Cirque_PowerApi->SuspendCPU_LowPower()` (falling back to `SuspendCPU_Normal()` when a low-power suspend isn't appropriate) for exactly that duration. Application firmware does not call `PowerLib` directly — it just needs to avoid busy-waiting in the main loop so `PowerManager_Process()` gets a chance to run and suspend the CPU between events.

> 💡 **See also:** [Project A — Level & Proximity Sensing] uses `PowerManager_Process()` combined with slow self-cap scan rates to sleep the CPU between measurement cycles, maximizing battery life while still waking promptly for GPIO or I2C activity. Refer to the project guide for the full scan/sleep scheduling loop.

For full register details, see Dev Spec §4.4.6.3–§4.4.6.7 (power, reset, clock, and oscillator behavior), and the reference implementations in `PlatformFunctions.c`, `AfePwrMgmt_Gen6.c`, `PowerLib.c`, and `PowerManager.c`.

---

<a id="section-17"></a>
## Section 17: Multi-IC Synchronization (Gen6 QFN64 only)

**[Gen6 QFN64 only]** — the `SYNC` and `EXT_CLK` alternate functions are only mux-able on the Gen6 QFN64 ("Olympus") package (Dev Spec §4.4.7.5, Section 1.2). Gen6s and Gen6c do not support multi-IC synchronization.

<a id="section-17-1"></a>
### 17.1 When and Why to Use Multi-IC Sync

Use multi-IC synchronization when a single sensor is too large for one Gen6's 48 electrodes, or when independent Gen6 ICs must all measure in lock-step on a shared sensor. Synchronized ICs need three things aligned: a common clock, a common measurement start trigger, and (usually) a shared configuration/results channel between the Host and Client ICs (Dev Spec §4.4.7.5).

<a id="section-17-2"></a>
### 17.2 Host vs. Client IC Configuration

One IC is designated Host; all others are Clients. This is set per-IC in `ADC_CONTROL` (`0x05103C`):

| Bit | Name | Meaning |
|---|---|---|
| 17 | `SYNC_MASTER` / `SYNC_SLAVE` | `1` = this IC is the Host, `0` = this IC is a Client (default) |
| 16 | `SYNC_EN` | `1` = multi-IC sync enabled, `0` = disabled (default) |

```c
#include "Gen6_1p3.h"

void ConfigureAsSyncHost(void)
{
    MEM_WRITE(A_AFE_ADC_CONTROL,
              MEM_READ(A_AFE_ADC_CONTROL) | A_AFE_ADC_CONTROL__SYNC_MASTER | A_AFE_ADC_CONTROL__SYNC_EN);
}

void ConfigureAsSyncClient(void)
{
    MEM_WRITE(A_AFE_ADC_CONTROL,
              (MEM_READ(A_AFE_ADC_CONTROL) & ~A_AFE_ADC_CONTROL__SYNC_MASTER) | A_AFE_ADC_CONTROL__SYNC_EN);
}
```

The Host is responsible for making sure every Client is fully configured (electrodes, descriptors, vectors) *before* the Host starts the synchronized measurement — Clients must already be waiting on the SYNC pin with their configuration loaded.

<a id="section-17-3"></a>
### 17.3 EXT_CLK Pin Usage

All synchronized ICs — Host and Clients alike — must share one common external clock, wired into each IC's **GPIO0** pin; Gen6 does not drive its own clock out to other ICs, so this is normally a shared external oscillator/clock generator feeding every IC's GPIO0 in parallel (Dev Spec §4.4.6.6.4). To configure GPIO0 as the external clock input on each IC:

```c
#include "Gen6_1p3.h"

void ConfigureExtClockInput(void)
{
    _GPIO.IE       |= (1u << 0);   /* GPIO0 input enable            (0x052008) */
    _GPIO.OE       &= ~(1u << 0);  /* GPIO0 output disable          (0x05200C) */
    _GPIO.PULL_EN  &= ~(1u << 0);  /* disable pull while clock runs (0x052014) */
    _GPIO.INT_EN   &= ~(1u << 0);  /* don't treat the clock as a GPIO interrupt source (0x052030) */
    _GPIO.ALT_FUNCT |= (1u << 0);  /* route GPIO0 to the External Clock alternate function (0x052024) */

    _SysController.GPIO_MUX2 |= A_SYS_GPIO_MUX2__EXT_CLK_EN; /* route external clock into Clock Control (0x050818, bit 20) */
}
```

The clock on GPIO0 must not exceed 37.5 MHz. To use it for the AFE/ADC/TX timing specifically (independent of the CPU's own clock source), set `AFE_CLK_SEL[1:0]` (bits 19:18 of `ADC_CONTROL`) to External:

```c
MEM_WRITE(A_AFE_ADC_CONTROL,
          (MEM_READ(A_AFE_ADC_CONTROL) & ~A_AFE_ADC_CONTROL__AFE_CLK__MASK) | A_AFE_ADC_CONTROL__AFE_CLK__EXTERNAL);
```

If you also want the CPU/system clock synchronized (not just the AFE), set `CPUCLK_SEL[1:0]` (bits 5:4 of `A_SYS_CPUCLK`) to `0x2`/`0x3` (external) — but only after confirming the external clock is already running, and don't disable the internal oscillators until after the switch completes (Dev Spec §4.4.6.6.3).

<a id="section-17-4"></a>
### 17.4 SYNC Pin Protocol

`SYNC` is an open-drain, wired-OR pin — any IC on the bus can pull it low. It is assigned to a GPIO via `GPIO_MUX2`'s `SYNC_SEL` field (bits 19:16), the same way other alternate functions are mux-assigned (Section 3.8):

```c
_GPIO.ALT_FUNCT |= (1u << 6); /* example: SYNC routed through GPIO6 */
_SysController.GPIO_MUX2 =
    (_SysController.GPIO_MUX2 & ~(A_SYS_GPIO_MUX2__SEL_MASK << A_SYS_GPIO_MUX2__SYNC_SEL_SHIFT))
    | (6u << A_SYS_GPIO_MUX2__SYNC_SEL_SHIFT);
```

The protocol (Dev Spec §4.4.7.5):

1. Each Client drives `SYNC` low whenever it is **not** ready for a synchronized measurement.
2. When a Client finishes setting up its configuration, it releases `SYNC` (lets it float high).
3. The Host monitors `SYNC`; once it reads high, every Client is ready.
4. The Host drives `SYNC` low — this is the trigger. All ICs start their measurement on the same AFE clock cycle, and each IC's AFE clock dividers reset at that moment.

<a id="section-17-5"></a>
### 17.5 UART Synchronization Protocol (Optional Configuration Channel)

`SYNC` only provides a start trigger — it carries no data. If the Host also needs to push configuration to Clients or pull results back, Dev Spec §4.4.7.5.1 describes using **UART1** as a companion channel (see Section 5 for the UART driver). The example sequence:

1. Host drives `SYNC` low.
2. Host sends configuration to each Client over UART1; each Client drives `SYNC` low while it applies that configuration.
3. Host configures its own measurement.
4. Host releases `SYNC` and waits for it to go high; each Client releases `SYNC` once its own configuration is applied.
5. Once `SYNC` reads high, the Host pulls it low to start the measurement — this is the same trigger step as Section 17.4.
6. Every IC drives `SYNC` low again while measuring and preparing its next configuration, then releases it when ready, repeating the cycle.

<a id="section-17-6"></a>
### 17.6 Step-by-Step Bring-Up: Two-IC Synchronized System

1. Wire a shared external clock source to GPIO0 on both ICs, and wire `SYNC` between both ICs (open-drain, pulled up).
2. On both ICs: configure GPIO0 as the external clock input (Section 17.3) and assign a GPIO to `SYNC` (Section 17.4).
3. On the Client: set `SYNC_MASTER=0`, `SYNC_EN=1`; load its measurement descriptors/vectors; drive `SYNC` low while configuring, then release it.
4. On the Host: set `SYNC_MASTER=1`, `SYNC_EN=1`; confirm (via UART1, if used) that the Client is configured and has released `SYNC`.
5. Host polls `SYNC` until it reads high, then pulls it low to start the synchronized measurement on both ICs.
6. Both ICs run their measurement using the shared `AFE_CLK__EXTERNAL` source, so their sample timing stays in lock-step.
7. Repeat from step 3 for the next frame.

For full register details, see Dev Spec §4.4.6.6.4 (External Clock), §4.4.7.5–§4.4.7.5.1 (AFE Multi-IC Synchronization, UART Synchronization Protocol), and §4.4.7.6 (`ADC_CONTROL` Sync/AFE_CLK bits).

---

<a id="section-18"></a>
## Section 18: Debugging & Development Tips

<a id="section-18-1"></a>
### 18.1 UART Debugging

UART is the primary bring-up and field-debugging tool for Gen6 firmware — there is no substitute needed for most day-to-day issues. Use the `DebugPrintf` facility (Section 5.7) to log initialization progress and runtime state:

```c
#include "DebugPrintf.h"

DEBUG_PRINTF("Init step 8: Config_Initialize done\n");
DEBUG_PRINTF("AFE ADC_CONTROL = 0x%08lX\n", (unsigned long)MEM_READ(A_AFE_ADC_CONTROL));
DEBUG_PRINTF("I2C SLV_ADDR = 0x%02X\n", (unsigned)_I2cSlave.SLV_ADDR);
```

For bring-up before HID (and therefore `DebugPrintf_Init`) is available, fall back to the direct-register UART transmit shown in Section 5.7 — it has no dependency on the rest of the SDK being initialized, which makes it useful for narrowing down exactly which init step a hang occurs in:

```c
uart_early_init_115200();
uart_send_string("main() entered\r\n");
Platform_Setup();
uart_send_string("Platform_Setup done\r\n");
Watchdog_Start(210000);
uart_send_string("Watchdog_Start done\r\n");
/* ...continue bracketing each init step... */
```

Bracket each initialization step with a UART print — if firmware stops printing partway through, that pinpoints the failing step (and, per Section 15.3, the watchdog will still reset the device if a step truly hangs, and `Watchdog_WasResetCause()` at the next boot confirms it was a stall rather than a brown-out or intentional reset).

<a id="section-18-2"></a>
### 18.2 Common Bring-Up Mistakes

- **I2C address conflicts.** TouchTools3 and Cirque's other host tools assume address `0x2C` by default (Section 6.2). If your board also needs a different address, use `ALT_ADDR` (Section 6.7) rather than changing the primary address, so Cirque's tools keep working unmodified.
- **RXTX pin configuration errors.** A pin left in an unintended E_SEL state (Section 8.3) will either float, get stuck driven to ground, or fight another electrode's stimulus. Common causes: forgetting to set `ALT_FUNCT` correctly when swapping a pin between GPIO and electrode use (Section 1.5, Section 3.1), or reusing an Electrode/Pattern Vector across measurements without re-checking every electrode's `E_SEL` bits for the new configuration.
- **AFE "not starting."** `AFE_CLK_SEL` in `ADC_CONTROL` resets to `Disabled` (Section 12.2, Section 17.3) — a measurement will never complete if the AFE clock was never enabled. Also check that `A_SYS_CLKS_DISABLE__AFE_CTRL` and `A_SYS_CLKS_DISABLE__DFC` are both clear (Section 16.2); if either clock domain is gated, the AFE cannot run or cannot write results to RAM even though `MEAS_STRT_STP` was written.

<a id="section-18-3"></a>
### 18.3 Interpreting AFE Result Noise and Offset

Use this as a quick triage list before diving into full tuning (Sections 9–12):

| Symptom | Likely Cause | Where to Look |
|---|---|---|
| Result has a large constant offset but is otherwise stable | Normal — AFE has a fixed offset for this gain/config | Section 9.3 (global/per-channel offset) |
| Result is noisy but its average is stable | Environmental/EMI noise, or OSR too low | Section 12.2–12.4 (OSR, filter, Driven Shield) |
| Result drifts slowly over seconds/minutes | Normal baseline drift (temperature, humidity, aging) | Section 10.5 (baseline tracking) |
| Result clips/saturates at large signals | Gain too high, or SDM in high-gain/low-SNR range | Section 9.3 (`CC2_GR_MULT`/`CC2_GR_DIV`), Section 12.2 (`SDM_RANGE`) |
| Result changes direction unexpectedly between electrodes | `Pol`/DS toggle-phase difference between electrodes | Section 10.4 (self-cap polarity) |

<a id="section-18-4"></a>
### 18.4 Using TouchTools3 Alongside Custom Firmware

TouchTools3 (Section 2.4) is not limited to CustomMeas-only projects — it can attach to any Gen6 firmware image that implements the expected measurement-streaming interface, so you can use it as a live debugging aid during custom firmware bring-up: stream raw ADC results in real time, watch how they respond to touch/proximity, and confirm electrode/gain/offset configuration visually instead of only from `DEBUG_PRINTF` numbers. Once the design behaves correctly in TouchTools3, use **Tools → Export Source to Clipboard** and merge the exported configuration into `MeasurementConfigs.c`, exactly as described in Section 2.4.

<a id="section-18-5"></a>
### 18.5 MeasLog: On-Device Data Logging for Battery-Powered Devices

Battery-powered, field-deployed devices (Project A) usually aren't tethered to a UART or debugger when the problem you need to diagnose actually happens — a rare sensor drift, an unexpected wake, a watchdog reset hours after the device left your bench. `MeasLog` (`Includes/MeasLog.h`, plus a project-provided `MeasLog.c`) writes timestamped measurement snapshots directly to a reserved flash region so they survive resets and can be pulled off the device after the fact, without a live debug session.

#### 18.5.1 Enabling MeasLog in a Project

1. Add `-DMEAS_LOG_ENABLE=1` to your project's build defines (`build-config.ps1`).
2. Add a `MeasLog.c` to your source list (use `Projects_LongTermSupport/Gen6_LevelSense/src/MeasLog.c` as a starting point).
3. Reserve a flash region in your linker script by defining `_MEAS_LOG_START` and `_MEAS_LOG_STOP` within main flash:

```ld
_MEAS_LOG_NUM_SECTORS = 8; /* 8 x 2KB sectors = 16KB */
_MEAS_LOG_SIZE = FLASH_SECTOR_SIZE * _MEAS_LOG_NUM_SECTORS;
_MEAS_LOG_START = FLASH_MAIN_START + _CODE_FLASH_AVAILABLE;
_MEAS_LOG_STOP  = _MEAS_LOG_START + _MEAS_LOG_SIZE;
```

**If your project does not use MeasLog, you must still set `-DMEAS_LOG_ENABLE=0` explicitly.** `MeasLog.h` defaults `MEAS_LOG_ENABLE` to `1` when undefined, and `CustomMeas_Gen6.c` calls `MeasLog_LogCustomMeasFrame()` unconditionally — without a `MeasLog.c` in your build and the define set to `0`, linking fails with an undefined reference.

#### 18.5.2 Logging Frames

```c
#include "MeasLog.h"

/* Start (or restart) a capture window - this erases all previous log data. */
MeasLog_Init();

/* Call once per measurement frame you want captured. */
MeasLog_LogCustomMeasFrame(frameResults, resultCount, Cirque_GetTimestampUs());
```

Tie `MeasLog_Init()` to an explicit trigger (a button press, a factory-test command, first boot) rather than calling it every boot — each call erases the entire log region. Logging stops silently once the region is full; there is no wraparound.

#### 18.5.3 On-Flash Record Format

Each record is a 12-byte header immediately followed by its payload, padded to 4-byte alignment:

| Offset | Size | Field | Meaning |
|---|---:|---|---|
| 0 | 4 | `magic` | `0x4D4C4F47` (`'MLOG'`) |
| 4 | 4 | `timestampUs` | Timestamp in microseconds |
| 8 | 2 | `valueCount` | Number of `int16_t` values in the payload |
| 10 | 2 | `payloadBytes` | Payload size in bytes |
| 12 | `payloadBytes` | payload | `valueCount` signed 16-bit measurement values |

#### 18.5.4 Reading Logs Back

There is no in-firmware read-back API — logs are read from flash externally (e.g. a memory dump via the bootloader's `read_memory` command, Section 1.5, works without a debugger). Parse the dump by walking records until an invalid magic value or erased (`0xFF`) region is found:

```python
import struct

def parse_measlog_region(blob: bytes):
    MAGIC, records, offset = 0x4D4C4F47, [], 0
    while offset + 12 <= len(blob):
        magic, ts_us, count, payload_bytes = struct.unpack_from('<IIHH', blob, offset)
        if magic != MAGIC:
            break
        values = list(struct.unpack_from(f'<{count}h', blob, offset + 12))
        records.append({'timestamp_us': ts_us, 'values': values})
        offset += ((12 + payload_bytes + 3) & ~3)  # advance, 4-byte aligned
    return records
```

#### 18.5.5 Capacity Planning

Capacity is roughly `(region size) / (12 + payload bytes, rounded up to 4 bytes)`. With the default 16 KB region and default 320-value cap (640-byte payload), that's about 25 full-size records; use fewer values per frame or a larger `_MEAS_LOG_NUM_SECTORS` for more history. Override the per-record cap with `-DMEAS_LOG_MAX_VALUES=<n>`.

> 💡 **See also:** [Project A — Level & Proximity Sensing] uses `MeasLog` to capture measurement history around field events without needing a live UART connection, then reads the flash region back during post-deployment analysis. Refer to the project guide for the specific trigger conditions used to start a capture window.

For full register and behavior references cited throughout this section, see Dev Spec §4.4.7 (AFE Controller) and §4.4.10 (I²C Client), the reference implementations already cited in Sections 5, 6, 8–12, and 15–17, and `Includes/MeasLog.h` plus `Projects_LongTermSupport/Gen6_LevelSense/docs/MeasLog_Guide.md` for MeasLog specifically.

---

<a id="appendix-a"></a>
## Appendix A: Register Quick Reference

One-page pointer from peripheral → base address → key registers → where it's covered in this guide. For complete bit-field definitions and reset values, see the cited Dev Spec sections.

| Peripheral | Base Address | Key Registers | Covered In |
|---|---|---|---|
| General Timers (0/1) | `0x04B000` | `TMR0/1_COUNT`, `_COMP`, `_STAT`, `_CTRL` | Section 15 |
| Watchdog | `0x04C000` | `WDT_COUNT`, `_CTRL`, `_UNLK1`, `_UNLK2` | Section 15 |
| UART0 | `0x04D000` | `TXDATA`, `RXDATA`, `STATUS`, `CONTROL`, `CYCPERBIT` | Section 5 |
| UART1 | `0x04E000` | Same register layout as UART0 | Section 5 |
| I²C Host (Master) | `0x04F000` | `TXD`, `RXD`, `STAT`, `CTRL`, `CYCLES`, `ADDR` | Section 7 |
| Flash Controller | `0x050000` | `PROTECT`, `PTR`, `DATA`, `CTL` | Section 1.5, 18.5 |
| System Controller | `0x050800` | `OSC1`, `OSC2`, `CPUCLK`, `SENSCLK`, `AFECLK`, `GPIO_MUX0/1/2`, `CLKS_DISABLE`, `SECURITY` | Sections 1, 3, 15, 16, 17 |
| AFE Controller | `0x051000` | `DEC_FILT_CFG`, `ADC_MEAS_CONFIG`, `WF_START`/`WF_CONFIG`, `DESC/ELEC/PAT/OS/MISC_BASE_ADDR`, `RSLT`/`RSLT2_BASE_ADDR`, `ADC_CONTROL`, `ADC_RESULT0`–`7` | Sections 8–12, 17 |
| Dot-Product Engine | `0x051800` | `COMP/OMTRX/RSLT/DMUX_BASE_ADDR`, `CONFIG`, `STATUS` | Section 13 |
| GPIO | `0x052000` | `DATA_OUT/IN`, `IE`, `OE`, `OD`, `PULL_EN/POL`, `DIO_DS0/1`, `ALT_FUNCT`, `INT_EN/MASK/TYPE/BOTH_EDGE/POL/MSK_FLGS/RAW_FLGS`, `SYNC_EN` | Sections 3, 14 |
| I²C Client (Slave) | `0x052800` | `CTL`, `SLV_ADDR`, `RXD`, `TXD`, `FLAG`, `IRQ_MASK`, `FLAG_CLR`, `MODE`, `ALT_ADDR` | Section 6 |
| PWM Timers 0/1 | `0x053000` | `VAL0/1`, `COUNT`, `CTL`, `EOI`, `IS` | Section 4 |
| PWM 2/3/4 | `0x053040` | `CTL`, `IRQ_FLAG`, `CNTR_VAL/SET`, `HI2/3/4`, `STEP`, `THRESH` | Section 4 |
| PS/2 | `0x053800` | `C_DATA/CNTL`, `H_DATA/CNTL`, `BAUD_TMR/PRESCALE`, `CONFIG`, `GLITCH` | Not covered in depth in this guide — legacy interface |
| Data Flow Controller (DMA) | `0x054000` | Per-peripheral DMA TX/RX `ADDR`/`CTL` pairs | Section 9.8 (`AUTO_STORE`) |

---

<a id="appendix-b"></a>
## Appendix B: Pin Mux Table

### Per-Pin Capability Summary

`GPIO0`–`GPIO11` are dedicated digital I/O pins (never electrodes). `GPI12`–`GPI17` default to RXTX electrode pins and must have their `ALT_FUNCT` bit cleared to act as (input-only) GPIs (Section 1.5, Section 3.1).

| Pin | Mux-Assignable via `GPIO_MUX0`/`1`/`2` (Section 3.8) | Fixed / Special Function |
|---|---|---|
| GPIO0 | PWM, UART Tx/Rx, I²C Client/Host SCL/SDA, PS/2 Client/Host CLK/DAT, SYNC | Only pin usable for `EXT_CLK` input (Section 17.3); JTAG TDI when `JTAG_pin_loc=0` |
| GPIO1–7 | PWM, UART Tx/Rx, I²C Client/Host SCL/SDA, PS/2 Client/Host CLK/DAT, SYNC | — |
| GPIO8 | Same as GPIO1–7 | JTAG TCK when `JTAG_pin_loc=0` |
| GPIO9 | Same as GPIO1–7 | JTAG TMS when `JTAG_pin_loc=0` |
| GPIO10 | Same as GPIO1–7 | JTAG TDO (both `JTAG_pin_loc` settings) |
| GPIO11 | — | `RESETB` (active-low reset) / GPIO, overridden by `RESET_B_DIS` |
| GPI12 (RXTX47) | Input-only, no mux-assignable peripheral function | JTAG TMS when `JTAG_pin_loc=1` (default) |
| GPI13 (RXTX46) | Input-only | JTAG TCK when `JTAG_pin_loc=1` (default) |
| GPI14 (RXTX45) | Input-only | JTAG TDI when `JTAG_pin_loc=1` (default) |
| GPI15–17 (RXTX44–42) | Input-only | — |

`SYNC` and `EXT_CLK` are **[Gen6 QFN64 only]** (Section 17).

### JTAG Pin Relocation (Dev Spec Table 47)

| `JTAG_pin_loc` | TDI | TCK | TMS | TDO |
|---|---|---|---|---|
| 1 (default) | GPI14 | GPI13 | GPI12 | GPIO10 |
| 0 | GPIO0 | GPIO8 | GPIO9 | GPIO10 |

### RXTX Electrode Pins

`RXTX0_A0`–`RXTX41_A9` are dedicated electrode pins with no GPIO/peripheral mux capability. Only the top 6 RXTX IOs (`GPI12`–`GPI17` / `RXTX47`–`RXTX42`) can override their assigned E_SEL role to act as plain digital inputs (Section 9.1, Dev Spec §4.4.9.3).

---

<a id="appendix-c"></a>
## Appendix C: Variant Differences

| Feature | Gen6 (QFN64 "Olympus") | Gen6s (QFN42 "Timp") | Gen6c (QFN64 "Nebo") |
|---|---|---|---|
| Package | QFN64 | QFN42 | QFN64 |
| Total pins | 64 | 42 | 64 |
| RXTX electrode pins | 48 | 30 | 48 |
| GPIO output-capable pins | 12 (GPIO0–11) | 7 (GPIO0, 4, 5, 8, 9, 10, 11) | 7 (GPIO0, 4, 5, 8, 9, 10, 11) |
| GPIO input-capable pins | 18 | 13 | 13 |
| Shutdown (`SHTD`) pin | Not pinned out | Pinned out | Pinned out |
| Multi-IC Sync (`EXT_CLK`/`SYNC`) | Supported | Not supported | Not supported |
| JTAG | Supported (default GPIO10/GPI12–14, relocatable per Appendix B) | Supported | Supported |

For the full pin-by-pin assignment per package, see Dev Spec §2.2–§2.4 (Pin Assignments) and the pin naming comparison in §2.1, Table 3.

---

<a id="appendix-d"></a>
## Appendix D: Reference Project Index

| Project | Sensing Mode | Key Peripherals | Description | Start Here |
|---|---|---|---|---|
| Project A — Level & Proximity Sensing | Self-capacitance (R2V) | GPIO (LEDs, buttons), UART (debug), Watchdog, PowerManager/sleep, MeasLog | Battery-powered liquid-level / stud-finder sensing engine using slow scan rates and deep sleep between measurements | [Gen6 Project Guide — Level & Proximity Sensing](Gen6_ProjectGuide_LevelSense.md) |
| Project B — Appliance Touch Panel | Self-capacitance | GPIO, PWM (LED backlight), I²C Host (LED driver), I²C Client (host reporting) | Discrete-button touch panel with proximity/press/slider detection driving LED backlight and application state (sleep timers, heartbeat) | [Gen6 Project Guide — Appliance Touch Panel](Gen6_ProjectGuide_AppliancePanel.md) |

Browse this table first if you're not sure which project guide is the closer starting point for your application — then dive into the sections of this guide referenced by that project's inline callouts.

---

