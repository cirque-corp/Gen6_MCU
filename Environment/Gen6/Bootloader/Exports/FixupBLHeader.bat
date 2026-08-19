@echo off
setlocal EnableExtensions EnableDelayedExpansion

set PATH_TO_REPO_ROOT=%~dp0\..\..\..\..

rem HEX file == %1
rem ELF file == %2

echo Running BootloaderHeaderPostProcessor
rem This needs to sync with BL_Config.h, Bootloader's postBuild.bat and Exports/BL_LinkerDefines.ld regarding size of Bootloader code
"%PATH_TO_REPO_ROOT%\Tools\Software\BootloaderHeaderPostProcessor\Release\BootloaderHeaderPostProcessor.exe" -w 4 -a 0x00021800 -i "%~1" -e "%~2"