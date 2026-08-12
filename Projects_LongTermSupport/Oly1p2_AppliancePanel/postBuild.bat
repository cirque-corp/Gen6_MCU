@echo off
SETLOCAL EnableDelayedExpansion
SETLOCAL ENABLEEXTENSIONS

set "APPLIANCE_PANEL_ELF=%~1"
if "%APPLIANCE_PANEL_ELF%"=="" (
    echo Missing required ELF input parameter.
    exit /B 1
)

set "BASE_NAME=%~dpn1"
set "IMAGE_NAME=%~n1"
set "REPO_ROOT=%~dp0\..\..\"
set "APPLIANCE_PANEL_RAW_BINARY=%BASE_NAME%.bin"
set "APPLIANCE_PANEL_HEX=%BASE_NAME%.hex"
set "APPLIANCE_PANEL_PLUS_BL_HEX=%BASE_NAME%+BL.hex"
set "APPLIANCE_PANEL_MINUS_BL_HEX=%BASE_NAME%-BL.hex"
set "APPLIANCE_PANEL_DISASSEMBLY=%BASE_NAME%.dis"
set "FIXUP_BL_HEADER_BAT=%REPO_ROOT%Environment\Oly_1p2\Bootloader\Exports\FixupBLHeader.bat"

rem Standalone mode: generate only the artifacts needed for direct validation and BL image delivery.
esirisc-elf-objdump -dS "%APPLIANCE_PANEL_ELF%" > "%APPLIANCE_PANEL_DISASSEMBLY%"
esirisc-elf-objcopy -O ihex "%APPLIANCE_PANEL_ELF%" "%APPLIANCE_PANEL_HEX%"
IF ERRORLEVEL 1 (
    echo esirisc-elf-objcopy failed to make HEX file!
    exit /B 1
)

call "%FIXUP_BL_HEADER_BAT%" "%APPLIANCE_PANEL_HEX%" "%APPLIANCE_PANEL_ELF%"
IF NOT %ERRORLEVEL%==0 (
    echo FixupBLHeader.bat failed!
    exit /B 1
)

if not exist "%APPLIANCE_PANEL_PLUS_BL_HEX%" (
    echo Expected BL artifact was not generated: "%APPLIANCE_PANEL_PLUS_BL_HEX%"
    exit /B 1
)

if not exist "%APPLIANCE_PANEL_MINUS_BL_HEX%" (
    echo Expected BL artifact was not generated: "%APPLIANCE_PANEL_MINUS_BL_HEX%"
    exit /B 1
)

esirisc-elf-objcopy -O binary "%APPLIANCE_PANEL_ELF%" "%APPLIANCE_PANEL_RAW_BINARY%"
IF ERRORLEVEL 1 (
    echo esirisc-elf-objcopy failed to make Binary file!
    exit /B 1
)

set "APPLIANCE_PANEL_VERILOG_HEX=%BASE_NAME%_ASIC_Verilog.hex"
bin_to_verilog --EL --width 4 --hex "%APPLIANCE_PANEL_RAW_BINARY%" "%APPLIANCE_PANEL_VERILOG_HEX%"
IF ERRORLEVEL 1 (
    echo bin_to_verilog failed to make Verilog HEX file!
    exit /B 1
)

rem Standalone binary export: mirror core artifacts into Binary\<image_name>\.
set "BINARY_DIR=%REPO_ROOT%Binary\%IMAGE_NAME%\"
if not exist "%BINARY_DIR%" mkdir "%BINARY_DIR%"

copy /Y "%APPLIANCE_PANEL_ELF%" "%BINARY_DIR%" >nul
copy /Y "%APPLIANCE_PANEL_RAW_BINARY%" "%BINARY_DIR%" >nul
copy /Y "%APPLIANCE_PANEL_HEX%" "%BINARY_DIR%" >nul
copy /Y "%APPLIANCE_PANEL_PLUS_BL_HEX%" "%BINARY_DIR%" >nul
copy /Y "%APPLIANCE_PANEL_MINUS_BL_HEX%" "%BINARY_DIR%" >nul
copy /Y "%BASE_NAME%.map" "%BINARY_DIR%" >nul
copy /Y "%APPLIANCE_PANEL_DISASSEMBLY%" "%BINARY_DIR%" >nul
copy /Y "%APPLIANCE_PANEL_VERILOG_HEX%" "%BINARY_DIR%" >nul

exit /B 0
