# Gen6 Cap-Sensing Microcontroller

This folder contains all files needed in order to build Cirque's Gen6 Cap-Sensing Microcontroller firmware so that it can be used on your custom projects.

## Installing Build Tools

Before building for the first time, extract the required toolchain from the bundled archive using PowerShell:

The PowerShell script is located at "\Tools\install-build-tools.ps1"

```powershell
.\Tools\install-build-tools.ps1
```

This unpacks `Tools/buildTools.zip` into the `Tools/` directory.
The archive is tracked with Git LFS, so a fresh clone should run `git lfs pull` before installing.

## Build

1. Open a terminal in `Projects_LongTermSupport/Oly1p2_CustomMeas`.
2. Run `build.bat build`.

Project-specific build values are in `Projects_LongTermSupport/Oly1p2_CustomMeas/build-config.ps1`.
When making modifications for your custom project, we recommend changing the below values in order to better keep track of your changes:

- `ArtifactBase`
- `VendorId`, `ProductId`, `VersionId`, `PcbId`
- `CommonDefines`, include/link paths, and post-build metadata as needed

Optional commands:

- `build.bat dry-run`
- `build.bat clean`
- `build.bat rebuild`
- `build.bat sources`

### Building in VS Code

If you are using VS Code, build tasks are available for convenience. Use **Terminal > Run Build Task** (or `Ctrl+Shift+B`) to run the default build, or **Terminal > Run Task** to select from the following:

- `Oly1p2_CustomMeas: build` — Incremental build
- `Oly1p2_CustomMeas: clean` — Remove build artifacts
- `Oly1p2_CustomMeas: rebuild` — Clean then build

## Toolchain

By default the scripts expect eSi-RISC tools under:

`Tools/esi-risc/gnu/bin`

## Notes

- This is an extraction of Cirque's Core CustomMeas project and has been modified to become a direct-build and standalone       validation directed towards customers.
- Post-build behavior is simplified for standalone use.
