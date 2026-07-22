@echo off
setlocal EnableExtensions EnableDelayedExpansion

rem Add SysWOW64 to path in case Windows moves locations of standard tools (like xcopy)
set PATH=%PATH%;%SystemRoot%\SysWOW64;


set "PATH_TO_REPO_ROOT=%~dp0\..\..\..\.."
set "EXPORTED_BL_BINARY=%~dp0\bl_flash.bin"

rem PathToOutputFolder == %1
rem optional PrependString == %2

if "%2" NEQ "" (
    copy /Y "%EXPORTED_BL_BINARY%" "%~dp0\%2_bl_flash.bin" >nul
    set "BL_BINARY=%~dp0\%2_bl_flash.bin"
    set "OUTPUT_FILE=%~dp1\%2_bl_flash.obj"
) else (
    set "OUTPUT_FILE=%~dp1\bl_flash.obj"
    set "BL_BINARY=%EXPORTED_BL_BINARY%"
)

if not exist "%BL_BINARY%" (
    echo Missing bootloader binary: "%BL_BINARY%"
    echo Expected source file: "%EXPORTED_BL_BINARY%"
    exit /b 1
)

echo Generating bl_flash.obj so the linker can include it.
esirisc-elf-objcopy.exe -I binary -O elf32-little-esirisc -B esirisc:32_bit_16_reg_von_neumann "%BL_BINARY%" "%OUTPUT_FILE%"