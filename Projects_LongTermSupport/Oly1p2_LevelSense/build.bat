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
call :syncIntelliSense
if not %ERRORLEVEL%==0 exit /b %ERRORLEVEL%
echo Using eSi-RISC bin: %ESIRISC_BIN%
call :invokeDriver build
exit /b %ERRORLEVEL%

:rebuild
call :syncIntelliSense
if not %ERRORLEVEL%==0 exit /b %ERRORLEVEL%
call :invokeDriver rebuild
exit /b %ERRORLEVEL%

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

:normalizePath
set "%~2=%~f1"
exit /b 0