@echo off
setlocal EnableExtensions EnableDelayedExpansion

set "ACTION=%~1"
if "%ACTION%"=="" set "ACTION=build"

call :normalizePath "%~dp0." PROJECT_DIR
call :normalizePath "%PROJECT_DIR%\..\.." REPO_ROOT
set "BUILD_DIR=%PROJECT_DIR%\Debug"
set "BUILD_DRIVER=%REPO_ROOT%\Projects_LongTermSupport\build-direct.ps1"
set "SOURCE_MANIFEST=%PROJECT_DIR%\build-sources.lst"
set "BUILD_CONFIG=%PROJECT_DIR%\build-config.ps1"
set "BL_HEADER_TOOL=%REPO_ROOT%\Tools\Software\BootloaderHeaderPostProcessor\Release\BootloaderHeaderPostProcessor.exe"

if not exist "%BUILD_DRIVER%" (
    echo Expected build driver was not found: "%BUILD_DRIVER%"
    exit /b 1
)

if not exist "%SOURCE_MANIFEST%" (
    echo Expected source manifest was not found: "%SOURCE_MANIFEST%"
    exit /b 1
)

if not exist "%BUILD_CONFIG%" (
    echo Expected build config was not found: "%BUILD_CONFIG%"
    exit /b 1
)

call :setToolPaths || exit /b 1

if /i "%ACTION%"=="build" goto build
if /i "%ACTION%"=="rebuild" goto rebuild
if /i "%ACTION%"=="clean" goto clean
if /i "%ACTION%"=="sync-intellisense" goto syncintellisense
if /i "%ACTION%"=="sources" goto sources
if /i "%ACTION%"=="dry-run" goto dryrun
if /i "%ACTION%"=="help" goto help

echo Unknown action: %ACTION%
echo.
goto help

:build
call :checkBuildDependencies || exit /b 1
call :syncIntelliSense
if not %ERRORLEVEL%==0 exit /b %ERRORLEVEL%
echo Using eSi-RISC bin: %ESIRISC_BIN%
call :invokeDriver build
set "BUILD_RC=%ERRORLEVEL%"
call :reportBuildSummary build %BUILD_RC%
exit /b %BUILD_RC%

:rebuild
call :checkBuildDependencies || exit /b 1
call :syncIntelliSense
if not %ERRORLEVEL%==0 exit /b %ERRORLEVEL%
call :invokeDriver rebuild
set "BUILD_RC=%ERRORLEVEL%"
call :reportBuildSummary rebuild %BUILD_RC%
exit /b %BUILD_RC%

:clean
call :invokeDriver clean
exit /b %ERRORLEVEL%

:syncintellisense
call :syncIntelliSense
exit /b %ERRORLEVEL%

:sources
call :invokeDriver sources
exit /b %ERRORLEVEL%

:dryrun
echo Using eSi-RISC bin: %ESIRISC_BIN%
call :invokeDriver dry-run
exit /b %ERRORLEVEL%

:help
echo Usage: build.bat [build^|rebuild^|clean^|sync-intellisense^|sources^|dry-run^|help]
echo.
echo build    - Compile and link Oly1p2_LevelSense directly with the eSi-RISC tools.
echo rebuild  - Clean the local output directory, then build again.
echo clean    - Remove generated direct-build outputs from Debug.
echo sync-intellisense - Refresh VS Code C/C++ IntelliSense config from build-config.ps1 values.
echo sources  - Print the checked-in source manifest used by the direct build.
echo dry-run  - Print the commands the direct build would execute.
exit /b 0

:syncIntelliSense
powershell -NoProfile -ExecutionPolicy Bypass -File "%BUILD_DRIVER%" ^
    -Action "sync-intellisense" ^
    -ProjectDir "%PROJECT_DIR%" ^
    -BuildDir "%BUILD_DIR%" ^
    -RepoRoot "%REPO_ROOT%" ^
    -ToolchainBin "%ESIRISC_BIN%" ^
    -SourceManifest "%SOURCE_MANIFEST%" ^
    -BuildConfig "%BUILD_CONFIG%"
exit /b %ERRORLEVEL%

:setToolPaths
if not defined ESIRISC_DIR (
    echo ESIRISC_DIR is not set. Using default: "%REPO_ROOT%\Tools\esi-risc"
    set "ESIRISC_DIR=%REPO_ROOT%\Tools\esi-risc"
)
set "ESIRISC_BIN=%ESIRISC_DIR%\gnu\bin"

if not exist "%ESIRISC_BIN%\esirisc-elf-gcc.exe" (
    echo Could not find esirisc-elf-gcc.exe in "%ESIRISC_BIN%".
    echo Set ESIRISC_DIR if your installation lives somewhere else.
    exit /b 1
)

set "PATH=%ESIRISC_BIN%;%PATH%"
exit /b 0

:invokeDriver
powershell -NoProfile -ExecutionPolicy Bypass -File "%BUILD_DRIVER%" ^
    -Action "%~1" ^
    -ProjectDir "%PROJECT_DIR%" ^
    -BuildDir "%BUILD_DIR%" ^
    -RepoRoot "%REPO_ROOT%" ^
    -ToolchainBin "%ESIRISC_BIN%" ^
    -SourceManifest "%SOURCE_MANIFEST%" ^
    -BuildConfig "%BUILD_CONFIG%"
exit /b %ERRORLEVEL%

:checkBuildDependencies
if not exist "%BL_HEADER_TOOL%" (
    echo Missing required build tool: "%BL_HEADER_TOOL%"
    echo.
    echo To install or restore build tools, run:
    echo   powershell -NoProfile -ExecutionPolicy Bypass -File "%REPO_ROOT%\Tools\install-build-tools.ps1"
    exit /b 1
)
exit /b 0

:reportBuildSummary
setlocal EnableDelayedExpansion
set "BUILD_ACTION=%~1"
set "BUILD_RC=%~2"

echo.
echo ==================== Build Summary ====================
echo Action: %BUILD_ACTION%
if "%BUILD_RC%"=="0" (
    echo Result: SUCCESS
) else (
    echo Result: FAILED (exit code %BUILD_RC%)
)
echo.
echo Artifacts under "%BUILD_DIR%":
call :printMatches "%BUILD_DIR%\*.elf" "ELF"
call :printMatches "%BUILD_DIR%\*+BL.hex" "+BL_HEX"
call :printMatches "%BUILD_DIR%\*-BL.hex" "-BL_HEX"
echo =======================================================

endlocal
exit /b 0

:printMatches
setlocal EnableDelayedExpansion
set "FOUND=0"
for /f "delims=" %%F in ('dir /b /a:-d "%~1" 2^>nul') do (
    if "!FOUND!"=="0" echo   %~2:
    set "FOUND=1"
    echo     %%~fF
)
if "!FOUND!"=="0" echo   %~2: (none)
endlocal
exit /b 0

:normalizePath
set "%~2=%~f1"
exit /b 0