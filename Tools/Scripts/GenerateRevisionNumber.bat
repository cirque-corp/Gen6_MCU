@echo off
SETLOCAL EnableDelayedExpansion

rem Add SysWOW64 to path in case Windows moves locations of standard tools (like xcopy)
set PATH=%PATH%;%SystemRoot%\SysWOW64;

set "DEST_FILE_NAME=%CD%\prebuildStep_versionControlRev.h"
set "DEST_FILE_NAME_FOR_MAP_FILE=%CD%\prebuildStep_mapFileEntry.txt"
set "PATH_TO_ROOT=%~dp0..\..\"

set DecimalRevisionNumber_Upper2Bytes=0
set DecimalRevisionNumber_Lower2Bytes=0

cd /d "%~dp0"

call "%PATH_TO_ROOT%UserExamples\populateVersionControlParameters.bat" "%PATH_TO_ROOT%"
IF NOT %ERRORLEVEL%==0 (
    echo Failed to get revision. Using default of '0'.
    set versionControlID=0
)

set RevisionModifier=0
if "!versionControlSystem!"=="svn" (
    set RevisionModifier=VCS_SVN
)
if "!versionControlSystem!"=="git" (
    set RevisionModifier=VCS_GIT
    set /a "DecimalRevisionNumber_Upper2Bytes=!DecimalRevisionNumber_Upper2Bytes!+80192"
)
IF "!isWorkingCopyClean!"=="0" (
    set RevisionModifier=!RevisionModifier! + VCS_WORKING_COPY_IS_DIRTY
    set /a "DecimalRevisionNumber_Upper2Bytes=!DecimalRevisionNumber_Upper2Bytes!+32768"
) ELSE (
    set RevisionModifier=!RevisionModifier! + VCS_WORKING_COPY_IS_CLEAN
)
IF "!isBranch!"=="0" (
    set RevisionModifier=!RevisionModifier! + VCS_IS_TRUNK_OR_MASTER
) ELSE (
    set RevisionModifier=!RevisionModifier! + VCS_IS_BRANCH
    set /a "DecimalRevisionNumber_Upper2Bytes=!DecimalRevisionNumber_Upper2Bytes!+16384"
)

rem use '!' to cause a re-evaluation of the versionControlID variable
echo #define VCS_SVN (0)> "%DEST_FILE_NAME%"
echo #define VCS_GIT (0x20000000)>> "%DEST_FILE_NAME%"
echo #define VCS_IS_BRANCH (0x40000000)>> "%DEST_FILE_NAME%"
echo #define VCS_IS_TRUNK_OR_MASTER (0)>> "%DEST_FILE_NAME%"
echo #define VCS_WORKING_COPY_IS_DIRTY (0x80000000)>> "%DEST_FILE_NAME%"
echo #define VCS_WORKING_COPY_IS_CLEAN (0)>> "%DEST_FILE_NAME%"
echo #define FW_REVISION_NUMBER ( !RevisionModifier! + !versionControlID! )>> "%DEST_FILE_NAME%"

set /a "DecimalRevisionNumber_Upper2Bytes=!DecimalRevisionNumber_Upper2Bytes! + ((!versionControlID! / 65536) & 65535)"
set /a "DecimalRevisionNumber_Lower2Bytes=!DecimalRevisionNumber_Lower2Bytes! + (!versionControlID! & 65535)"
echo #define FW_REVISION_NUMBER_DECIMAL_UPPER !DecimalRevisionNumber_Upper2Bytes!>> "%DEST_FILE_NAME%"
echo #define FW_REVISION_NUMBER_DECIMAL_LOWER !DecimalRevisionNumber_Lower2Bytes!>> "%DEST_FILE_NAME%"


if "%versionControlSystem%"=="svn" (
    echo RevisionNumber_BCD     0x!versionControlID!> "%DEST_FILE_NAME_FOR_MAP_FILE%"
)
if "%versionControlSystem%"=="git" (
    echo RevisionNumber     !versionControlID!> "%DEST_FILE_NAME_FOR_MAP_FILE%"
)

