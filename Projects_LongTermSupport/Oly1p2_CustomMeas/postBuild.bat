@echo off
SETLOCAL EnableDelayedExpansion
SETLOCAL ENABLEEXTENSIONS

set "CUSTOM_MEAS_ELF=%~1"
if "%CUSTOM_MEAS_ELF%"=="" (
    echo Missing required ELF input parameter.
    exit /B 1
)

set "BASE_NAME=%~dpn1"
set "IMAGE_NAME=%~n1"
set "REPO_ROOT=%~dp0\..\..\"
set "CUSTOM_MEAS_RAW_BINARY=%BASE_NAME%.bin"
set "CUSTOM_MEAS_HEX=%BASE_NAME%.hex"
set "CUSTOM_MEAS_DISASSEMBLY=%BASE_NAME%.dis"

rem Standalone mode: keep only artifact generation required for direct build validation.
esirisc-elf-objdump -dS "%CUSTOM_MEAS_ELF%" > "%CUSTOM_MEAS_DISASSEMBLY%"
esirisc-elf-objcopy -O ihex "%CUSTOM_MEAS_ELF%" "%CUSTOM_MEAS_HEX%"
IF ERRORLEVEL 1 (
    echo esirisc-elf-objcopy failed to make HEX file!
    exit /B 1
)

esirisc-elf-objcopy -O binary "%CUSTOM_MEAS_ELF%" "%CUSTOM_MEAS_RAW_BINARY%"
IF ERRORLEVEL 1 (
    echo esirisc-elf-objcopy failed to make Binary file!
    exit /B 1
)

set "CUSTOM_MEAS_VERILOG_HEX=%BASE_NAME%_ASIC_Verilog.hex"
bin_to_verilog --EL --width 4 --hex "%CUSTOM_MEAS_RAW_BINARY%" "%CUSTOM_MEAS_VERILOG_HEX%"
IF ERRORLEVEL 1 (
    echo bin_to_verilog failed to make Verilog HEX file!
    exit /B 1
)

rem Standalone binary export: mirror core artifacts into Binary\<image_name>\.
set "BINARY_DIR=%REPO_ROOT%Binary\%IMAGE_NAME%\"
if not exist "%BINARY_DIR%" mkdir "%BINARY_DIR%"

copy /Y "%CUSTOM_MEAS_ELF%" "%BINARY_DIR%" >nul
copy /Y "%CUSTOM_MEAS_RAW_BINARY%" "%BINARY_DIR%" >nul
copy /Y "%CUSTOM_MEAS_HEX%" "%BINARY_DIR%" >nul
copy /Y "%BASE_NAME%.map" "%BINARY_DIR%" >nul
copy /Y "%CUSTOM_MEAS_DISASSEMBLY%" "%BINARY_DIR%" >nul
copy /Y "%CUSTOM_MEAS_VERILOG_HEX%" "%BINARY_DIR%" >nul

exit /B 0
