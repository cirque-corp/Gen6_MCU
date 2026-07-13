# Oly1p2 CustomMeas Standalone Extraction

This folder is an extracted subset of the core firmware tree containing the files needed for direct-build of Oly1p2 CustomMeas.

## Build

1. Open a terminal in `Projects_LongTermSupport/Oly1p2_CustomMeas`.
2. Run `build.bat build`.

Optional commands:

- `build.bat dry-run`
- `build.bat clean`
- `build.bat rebuild`
- `build.bat sources`

## Toolchain

By default the scripts expect eSi-RISC tools under:

`Tools/esi-risc/gnu/bin`

Override using either:

- `ESIRISC_DIR`

## Notes

- This extraction is scoped to direct-build and standalone validation.
- Post-build behavior is simplified for standalone use (artifact generation without FWUpdate packaging flow).
