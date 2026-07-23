# Gen6 Capacitive-Sensing Microcontroller — Firmware SDK

This repository contains the firmware source, platform drivers, and build
infrastructure needed to develop fully embedded applications on Cirque's
**Gen6 ASIC**.

Primary Audience: Engineers building production-ready capacitive-sensing
systems that run directly on Cirque's Gen6.

The Gen6 ASIC is a purpose-built capacitive-sensing microcontroller. It
integrates a high-resolution capacitive AFE (Analog Front-End), a 32-bit
eSi-RISC CPU core, I²C/UART host interfaces, GPIO, and on-chip flash — making
it a self-contained embedded platform. **No external host MCU is required.**
Your application firmware runs directly on the device.

---

## What Can You Build With Gen6?

The SDK is designed around two broad application categories, each covered by
examples in the `UserExamples/` directory.

### 1 — Touch Interface Applications

Use Gen6 as a fully standalone touch controller where the firmware interprets
electrode data and drives output directly (LEDs, relays, UART messages, etc.)
without a separate host processor:

- **Appliance control panels** — capacitive buttons and sliders for white-goods
  products (ovens, washing machines, dishwashers)
- **10-key / numeric keypads** — discrete capacitive key grids for access
  control, industrial HMI, or consumer electronics
- **Proximity-activated UI** — wake-on-approach, sleep-on-leave, or
  gesture-triggered actions using near-field capacitive sensing

In all cases the same firmware SDK, build system, and CustomMeas API apply.
The difference between application types lies in how you configure the
measurements and what you do with the resulting data.

### 2 — General Capacitive-Sensing Embedded Systems

Use Gen6 as the sole MCU in a sensing system where the application logic,
measurement scheduling, and output signalling all run on-chip:

- **Liquid / fill-level sensing** — detect fluid level in a tank or container
  through a non-conductive wall without any moving parts
- **Material detection & identification** — distinguish between materials or
  coatings by their dielectric signature
- **Material proximity & distance** — non-contact proximity measurement for
  presence detection or range estimation
- **Object detection** — detect the presence, approach, or removal of conductive
  or dielectric objects

---

## Repository Layout

```
├── Bootloader/                  Bootloader header/interface definitions
├── Environment/Oly_1p2/
│   ├── Bootloader/Exports/      Pre-built bootloader binary & linker files
│   └── Platform/                Hardware abstraction layer (GPIO, I²C, UART, …)
├── Generic/                     Sensor algorithms and middleware
├── Includes/                    Shared public headers
├── Projects_LongTermSupport/
│   └── Oly1p2_CustomMeas/       Reference project (start here)
│       ├── src/                 Application entry point and project config
│       ├── build-config.ps1     Project identity & compiler settings
│       ├── build-sources.lst    List of compiled source files
│       ├── linker.ld            Linker script
│       └── build.bat            Top-level build entry point
├── Tools/
│   ├── buildTools.zip           Bundled eSi-RISC GNU toolchain (Git LFS)
│   └── install-build-tools.ps1  One-time toolchain installer
└── UserExamples/                Example projects (touch & capacitive sensing)
```

---

## Prerequisites

| Requirement | Notes |
|---|---|
| **Windows** | Build scripts are `.bat` / PowerShell |
| **PowerShell 5.1+** | Included with Windows 10/11 |
| **Git + Git LFS** | Required to pull the toolchain archive |

No additional software installation is required — the eSi-RISC GNU toolchain
is bundled in `Tools/buildTools.zip`.

---

## Quick Start

### 1 — Clone and pull LFS objects

```bash
git clone <repo-url>
cd "<repo-root>"
git lfs pull
```

### 2 — Install the toolchain (once per machine)

Open a PowerShell terminal in the repo root and run:

```powershell
.\Tools\install-build-tools.ps1
```

This extracts the eSi-RISC GNU toolchain into `Tools/esi-risc/`.

### 3 — Build the CustomMeas firmware

```bat
cd Projects_LongTermSupport\Oly1p2_CustomMeas
.\build.bat build
```

A successful build produces:

```
Projects_LongTermSupport\Oly1p2_CustomMeas\Debug\
    <ArtifactBase>.elf
    <ArtifactBase>.hex
    <ArtifactBase>.bin
    <ArtifactBase>.map
    <ArtifactBase>.dis
```

  The reference build exits with code `0` on success.

---

## Build Commands

Run from `Projects_LongTermSupport\Oly1p2_CustomMeas\`:

| Command | Effect |
|---|---|
| `build.bat build` | Incremental compile + link |
| `build.bat rebuild` | Clean then full compile + link |
| `build.bat clean` | Remove all generated build outputs |
| `build.bat sources` | Print the source file list |
| `build.bat dry-run` | Print every command without executing |

### Building in VS Code

Open the repo root folder in VS Code.  Build tasks are pre-configured in
`.vscode/tasks.json`.

- **`Ctrl+Shift+B`** — Default incremental build
- **Terminal › Run Task** — Choose from:
  - `Oly1p2_CustomMeas: build`
  - `Oly1p2_CustomMeas: rebuild`
  - `Oly1p2_CustomMeas: clean`

---

## Customizing for Your Project

All project-specific settings live in
`Projects_LongTermSupport/Oly1p2_CustomMeas/build-config.ps1`.

The fields most likely to need updating for a new design:

| Field | Purpose |
|---|---|
| `ArtifactBase` | Output file base name |
| `VendorId` | USB Vendor ID (your company's VID) |
| `ProductId` | USB Product ID |
| `VersionId` | Firmware version (e.g. `0x0100` = v1.0) |
| `PcbId` | Optional hardware revision tag |

Sensor and algorithm behaviour is controlled through the `CommonDefines`
array.  Key defines in the reference project:

| Define | Meaning |
|---|---|
| `AFE_OLYMPUS_VER=102` | Target silicon revision (Gen6 1p2) |
| `ANYMEAS_AFE_TYPE=4` | AFE measurement type |
| `ALL_IN_ONE_COMPILE=1` | Single-TU build mode required for this project |
| `REAL_HW=1` | Targeting physical hardware (not simulation) |
| `DEBUG_TRACING=1` | Enable UART debug output |

Application-level customization starts in
`Projects_LongTermSupport/Oly1p2_CustomMeas/src/ProjectConfig.c`, which
wires the CRQ hardware-abstraction callbacks and initialises the CustomMeas
task.  This is the file where you interpret raw measurement data and implement
your application logic — whether that is level detection, material
identification, touch decoding, or any other capacitive-sensing use case.

---

## Toolchain Details

The bundled toolchain is the **eSi-RISC GNU GCC 8.2.0** cross-compiler
targeting `esirisc-elf`.  After installation it lives at:

```
Tools/esi-risc/gnu/bin/esirisc-elf-gcc.exe
```

---

## Notes

- This repository is an extraction of Cirque's internal CustomMeas project,
  adapted for standalone customer use.  Post-build steps are simplified
  compared to the full internal flow.
- The bootloader binary (`Environment/Oly_1p2/Bootloader/Exports/bl_flash.bin`)
  is a pre-built artifact tracked with Git LFS.  It must be present before
  linking.  Run `git lfs pull` if it is missing.

---

## UserExamples Status

`UserExamples/` is currently in progress and will contain complete examples
for two project classes:

1. Touch interface applications (buttons, keypads, proximity UI)
2. General capacitive-sensing embedded systems (level, material, proximity,
   and object detection)

---

## Support

For setup issues or build questions, contact your Cirque support channel, reach out via https://www.cirque.com/form-contact-technical-support, or
open an issue in this repository.
