# Oly1p2 CustomMeas Standalone Extraction

This folder is an extracted subset of the core firmware tree containing the files needed for direct-build of Oly1p2 CustomMeas.

## Installing Build Tools

Before building for the first time, extract the required toolchain from the bundled archive:

```powershell
.\Tools\install-build-tools.ps1
```

This unpacks `Tools/buildTools.zip` into the `Tools/` directory.
The archive is tracked with Git LFS, so a fresh clone should run `git lfs pull` before installing.

## Build

1. Open a terminal in `Projects_LongTermSupport/Oly1p2_CustomMeas`.
2. Run `build.bat build`.

Project-specific build values are in `Projects_LongTermSupport/Oly1p2_CustomMeas/build-config.ps1`.
When reusing the direct-build flow for another Oly1p2 project, copy this file and update:

- `ArtifactBase`
- `VendorId`, `ProductId`, `VersionId`, `PcbId`
- `CommonDefines`, include/link paths, and post-build metadata as needed

Optional commands:

- `build.bat dry-run`
- `build.bat clean`
- `build.bat rebuild`
- `build.bat sync-intellisense`

### IntelliSense Defines

Direct-build projects now generate VS Code C/C++ IntelliSense settings from each project's
`build-config.ps1`.

- Generated file: `.vscode/c_cpp_properties.json`
- Source values: `CommonDefines`, `IncludeDirs`, and `ENV_*` IDs derived from each project's
	`VendorId`, `ProductId`, `VersionId`, and `PcbId`
- Refresh behavior: `build.bat build` and `build.bat rebuild` automatically run the sync step

In VS Code, choose the matching C/C++ configuration name for the project you are editing
(for example `Oly1p2_CustomMeas` or `Oly1p2_LevelSense`).
- `build.bat sources`

### Building in VS Code

If you are using VS Code, build tasks are available for convenience. Use **Terminal > Run Build Task** (or `Ctrl+Shift+B`) to run the default build, or **Terminal > Run Task** to select from the following:

- `Oly1p2_CustomMeas: build` — Incremental build
- `Oly1p2_CustomMeas: clean` — Remove build artifacts
- `Oly1p2_CustomMeas: rebuild` — Clean then build

## Toolchain

By default the scripts expect eSi-RISC tools under:

`Tools/esi-risc/gnu/bin`

Override using either:

- `ESIRISC_DIR`


## Copying a Project

Use `copyProject.ps1` from the repository root to clone an existing Oly1p2 project under `Projects_LongTermSupport` and apply project-name renames.

Syntax:

```powershell
.\copyProject.ps1 <SourceProjectName> <DestinationProjectName> [-Force]
```

Example:

```powershell
.\copyProject.ps1 Oly1p2_CustomMeas Oly1p2_SampleProject
```

Notes:

- If the destination folder already exists, the script stops unless you pass `-Force`.
- Generated `Debug` outputs are intentionally not copied.
- The script resets `VendorId`, `ProductId`, and `VersionId` to `0x0000` in the copied project's `build-config.ps1`.
- After copy, set `VendorId`, `ProductId`, and `VersionId` (plus any other project metadata) before building.

## Notes

- This extraction is scoped to direct-build and standalone validation.
- Post-build behavior is simplified for standalone use (artifact generation without FWUpdate packaging flow).
