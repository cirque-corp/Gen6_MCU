@echo off
SETLOCAL EnableDelayedExpansion
SETLOCAL ENABLEEXTENSIONS

rem Add SysWOW64 to path in case it isn't to access xcopy if there isn't a 32-bit version already available
set PATH=%PATH%;%SystemRoot%\SysWOW64;

rem Add SysWOW64 to path in case it isn't to access xcopy if there isn't a 32-bit version already available
set PATH=%PATH%;%SystemRoot%\SysWOW64;

set BATCH_FILE_DIR=%~dp0
call :setRepoRoot "%~dp0..\..\.."
set FIXUP_BL_HEADER_BAT="%BATCH_FILE_DIR%..\Bootloader\Exports\FixupBLHeader.bat"

set PROJECT_CONFIG_HEADER=..\src\ProjectConfig.h

rem Populate SCM variables
call "%REPO_ROOT%\UserExamples\populateVersionControlParameters.bat" "%REPO_ROOT%"

IF "%~1"=="" (
    goto :showHelp
)
rem Pass in VID
IF "%~2"=="" (
	set "hitCount=0"
	rem Try to extract VID from source
	for /f "tokens=3" %%a in ('type %PROJECT_CONFIG_HEADER%^|%SystemRoot%\System32\find.exe "PROJECT_VID"') do (
		set vid=%%a
		set /a "hitCount+=1"
	)
	
	IF "!hitCount!" NEQ "1" (
		echo Can't extract PROJECT_VID. Found !hitCount! matches. Last match: !vid!
		goto :errorAutoExtract
	)
) ELSE (
	set vid=%~2
)

rem Pass in PID
IF "%~3"=="" (
	set "hitCount=0"
	rem Try to extract PID from source
	for /f "tokens=3" %%a in ('type %PROJECT_CONFIG_HEADER%^|%SystemRoot%\System32\find.exe "PROJECT_PID"') do (
		set pid=%%a
		set /a "hitCount+=1"
	)
	
	IF "!hitCount!" NEQ "1" (
		echo Can't extract PROJECT_PID. Found !hitCount! matches. Last match: !pid!
		goto :errorAutoExtract
	)
) ELSE (
	set pid=%~3
)

rem Pass in versionID
IF "%~4"=="" (
	set "hitCount=0"
	rem Try to extract PID from source
	for /f "tokens=3" %%a in ('type %PROJECT_CONFIG_HEADER%^|%SystemRoot%\System32\find.exe "PROJECT_ID"') do (
		set ver=%%a
		set /a "hitCount+=1"
	)
	
	IF "!hitCount!" NEQ "1" (
		echo Can't extract PROJECT_ID. Found !hitCount! matches. Last match: !ver!
		goto :errorAutoExtract
	)
) ELSE (
	set ver=%~4
)

rem Pass in PCB ID
set param5=%~5
IF "%param5:~0,2%"=="0x"  (
	set USE_PCB_ID=1
	set pcbID=%~5
	set PCB_ID=!pcbID:~2,2!
) ELSE (
	set USE_PCB_ID=0
)

rem Pass in Project name (ie "Cirque_CirclePad")
IF "%~6"==""  (
	set PROJECT_NAME=
) ELSE (
	set PROJECT_NAME=%~6
)

rem Pass in Configuration name (ie "000123_B02")
IF "%~7"==""  (
	set CONFIG_NAME=
) ELSE (
	set CONFIG_NAME=%~7
)

rem Pass intended I2C address
IF "%~8"==""  (
	set I2C_ADDR=
) ELSE (
	set i2cAddr=%~8
    set I2C_ADDR=!i2cAddr:~2,2!
)

rem Pass intended I2C HID Descriptor address
IF "%~9"==""  (
	set I2C_HID_DESC_ADDR=
) ELSE (
	set descAddr=%~9
    set I2C_HID_DESC_ADDR=!descAddr:~2,4!
)

for /f "tokens=10" %%a in ('type prebuildStep_versionControlRev.h^|%SystemRoot%\System32\find.exe " FW_REVISION_NUMBER "') do (
	set REVISION_ID=%%a
)
IF "0x" EQU "%REVISION_ID:~0,2%" (
	set REVISION_ID_FORMATTED=%REVISION_ID:~2%
) ELSE (
	set REVISION_ID_FORMATTED=%REVISION_ID%
)

set VENDOR_ID=%vid:~2,4%
set PRODUCT_ID=%pid:~2,4%
set VERSION_ID=%ver:~2,4%

set BASE_NAME=%~n1

set DECORATED_BASE_PATH=%REPO_ROOT%\Binary\%BASE_NAME%
set DECORATED_PATH=%DECORATED_BASE_PATH%\%BASE_NAME%_%VENDOR_ID%_%PRODUCT_ID%_v%VERSION_ID%_rev%REVISION_ID%

set ELF_FILE=%~1
set HEX_NAME=%~dpn1.hex
set HEX_BASE_NAME=%~dpn1
set MAP_FILE=%~dpn1.map
set BIN_FILE=%~dpn1.bin
set DISASSEMBLY_FILE=%~dpn1.dis

rem Generate symbol information and append it to .map file
echo The following symbols are generated as a MAP file using: > "%MAP_FILE%"
echo esirisc-elf-objdump -hp "%ELF_FILE%" >> "%MAP_FILE%"
echo esirisc-elf-objdump -t "%ELF_FILE%" ^| sort >> "%MAP_FILE%"
esirisc-elf-objdump -hp "%ELF_FILE%" >> "%MAP_FILE%"
esirisc-elf-objdump -t "%ELF_FILE%" | sort >> "%MAP_FILE%"
esirisc-elf-objdump -dS "%ELF_FILE%" > "%DISASSEMBLY_FILE%"

rem Display section sizes of output ELF file
echo The following size information is appended to the generated MAP file using: >> "%MAP_FILE%"
echo esirisc-elf-size "%ELF_FILE%" >> "%MAP_FILE%"
esirisc-elf-size "%ELF_FILE%" >> "%MAP_FILE%"
rem Echo sizes to build output
esirisc-elf-size "%ELF_FILE%"

rem Produce a .hex file
call esirisc-elf-objcopy -O ihex "%ELF_FILE%" "%HEX_NAME%"
IF NOT %ERRORLEVEL%==0 (
    echo esirisc-elf-objcopy failed to make HEX file!
    exit /B 1
)

rem Call fixup header helper routine
call %FIXUP_BL_HEADER_BAT% "%HEX_NAME%" "%ELF_FILE%"
IF NOT %ERRORLEVEL%==0 (
    echo FixupBLHeader.bat failed!
    exit /B 1
)

rem Produce a .bin file
call esirisc-elf-objcopy -O binary "%ELF_FILE%" "%BIN_FILE%"
IF NOT %ERRORLEVEL%==0 (
    echo esirisc-elf-objcopy failed to make Binary file!
    exit /B 1
)

rem Make this change based on RELEASE vs BETA (tag vs non-tag)
IF "!isTag!" EQU "1" (
    IF "!isWorkingCopyClean!" EQU "1" (
		set FW_STATUS=RELEASE
    ) ELSE (
		set FW_STATUS=BETA
    )
) ELSE (
	set FW_STATUS=BETA
)


rem Create FWUpdate package
rem ------------------------------------------------------
set FW_UPDATE_CONFIG_PATH=%REPO_ROOT%\Tools\Software\__C#\FWUpdate_Util\FWUpdateConfig\bin\Release\FWUpdateConfig.exe
set FW_UPDATE_UTIL_DIR_PATH=%REPO_ROOT%\Tools\Software\__C#\FWUpdate_Util\bin\Release
set CRQHID_DLL_FILE_PATH=%REPO_ROOT%\Tools\Software\CRQHID\DLL\CRQHID\bin\x86\CRQHID.dll

set VERSION_STRING=v
if %VERSION_ID:~0,1% EQU 0 (
	set VERSION_STRING=%VERSION_STRING%%VERSION_ID:~1,1%.%VERSION_ID:~2,2%
) else (
	set VERSION_STRING=%VERSION_STRING%%VERSION_ID:~0,2%.%VERSION_ID:~2,2%
)

set FWUPDATE_FOLDER=%DECORATED_BASE_PATH%\FWUpdate %BASE_NAME:_= % %VERSION_STRING% %REVISION_ID%

rem Create standard file name and path variables
set CRQ_STD_FOLDER_PATH=
set CRQ_STD_FILE_NAME=
if "%CONFIG_NAME%" NEQ "" (
	set CRQ_STD_FOLDER_PATH=%PROJECT_NAME%\%CONFIG_NAME%\%VERSION_STRING%_%REVISION_ID_FORMATTED%_%FW_STATUS%
	set CRQ_STD_FILE_NAME=%PROJECT_NAME%_%VERSION_STRING%_%REVISION_ID_FORMATTED%_%FW_STATUS%_%CONFIG_NAME%
	
	rem Override legacy DECORATED_ variables
	set DECORATED_BASE_PATH=%REPO_ROOT%\Binary\!CRQ_STD_FOLDER_PATH!
	set DECORATED_PATH=!DECORATED_BASE_PATH!\!CRQ_STD_FILE_NAME!
	set FWUPDATE_FOLDER=!DECORATED_BASE_PATH!\!CRQ_STD_FILE_NAME!
)



rem Use a simple and short name within the FWUpdate folder
set HEX_MINUS_BL_SHORT_NAME=Firmware-BL.hex

rem The FW_UPDATE_CONFIG_PATH tool can't handle a REVISION_ID larger than a UInt16 yet
set /A "RevisionIdDecimal=%REVISION_ID% & 0xFFFF + 0"

set FW_UPDATE_CONFIG_ARGS=/FWUpdateInfoString "Touchpad Update %BASE_NAME:_= % %VERSION_STRING%"
set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /TargetVID_Hex16 %VENDOR_ID%
set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /TargetPID_Hex16 %PRODUCT_ID%
set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /TargetFWVersion_Hex16 %VERSION_ID%
set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /TargetRevision_Int %RevisionIdDecimal%

IF "%USE_PCB_ID%" NEQ "0" (
    set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /TargetCheckPCBID true
    set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /TargetPCBID_Hex16 %PCB_ID%
) ELSE (
    set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /TargetCheckPCBID false
)

IF "0x" EQU "%REVISION_ID:~0,2%" (
    rem If Revision is a hash, disable logic that checks for a larger revision
    set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /TargetCheckRevision false
)
set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /FWFileName %HEX_MINUS_BL_SHORT_NAME%

IF "%FW_STATUS%" EQU "RELEASE" (
	set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /ForceNewFW false
) ELSE (
	set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /ForceNewFW true
)

if "%I2C_ADDR%" NEQ "" (
    set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /TargetI2CAddress_Hex8 %I2C_ADDR%
)
if "%I2C_HID_DESC_ADDR%" NEQ "" (
    set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /TargetHIDDescAddr_Hex16 %I2C_HID_DESC_ADDR%
)

rem Add Bootloader VID/PID parameters
set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /BootldrVID_Hex16 0488 /BootldrPID_Hex16 D0C1
set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /SecureFwMode false
set FW_UPDATE_CONFIG_ARGS=%FW_UPDATE_CONFIG_ARGS% /SignatureValidationTimeoutMs_UInt16 10000

"%FW_UPDATE_CONFIG_PATH%" %FW_UPDATE_CONFIG_ARGS%




rem Remove existing folder, if any before populating with new files
if exist "%DECORATED_BASE_PATH%" rmdir /S /Q "%DECORATED_BASE_PATH%"

rem Copy generated files to Top Level output directory
rem ------------------------------------------------------
call :copySingleFile "%ELF_FILE%" "%DECORATED_PATH%.elf"
call :copySingleFile "%BIN_FILE%" "%DECORATED_PATH%.bin"
call :copySingleFile "%MAP_FILE%" "%DECORATED_PATH%.map"
rem call :copySingleFile "%DISASSEMBLY_FILE%" "%DECORATED_PATH%.dis"
call :copySingleFile "%HEX_BASE_NAME%+BL.hex" "%DECORATED_PATH%+BL.hex"
call :copySingleFile "%HEX_BASE_NAME%-BL.hex" "%DECORATED_PATH%-BL.hex"
call :copySingleFile prebuildStep_versionControlRev.h "%DECORATED_BASE_PATH%\"
if EXIST "..\\src\\change.log" (
    call :copySingleFile "..\\src\\change.log" "%DECORATED_BASE_PATH%\"
)

call :copyFolderContents "%FW_UPDATE_UTIL_DIR_PATH%\" "%FWUPDATE_FOLDER%\"
call :copySingleFile "%CRQHID_DLL_FILE_PATH%" "%FWUPDATE_FOLDER%\"
call :copySingleFile "%CRQHID_DLL_FILE_PATH%" "%FWUPDATE_FOLDER%\\FWUpdate\"
call :copySingleFile FWConfig.xml "%FWUPDATE_FOLDER%\"
call :copySingleFile "%HEX_BASE_NAME%-BL.hex" "%FWUPDATE_FOLDER%\FWUpdate\%HEX_MINUS_BL_SHORT_NAME%"



rem Zip up installer folder
powershell Compress-Archive -Path '%FWUPDATE_FOLDER%\*' '%FWUPDATE_FOLDER%.zip'

rem Remove FWUpdate directory if SCM reports clean and trunk/master
rem This makes the folder ready to be copied to a network drive
rem without duplicated elements.
if "!isBranch!" EQU "0" (
	if "!isWorkingCopyClean!" EQU "1" (
		rmdir /S /Q "%FWUPDATE_FOLDER%"
	)
)

exit /B 0

:errorAutoExtract
echo error: Could not automatically extract values from %PROJECT_CONFIG_HEADER%.
echo        Please pass in VID, PID, and versionID into %~nx0.

:showHelp
echo Please pass in the following parameters
echo   (ELF output file) (VID) (PID) (versionID) (PCB ID) (project name) (configuration name)
echo   VID, PID, and versionID are optional unless it isn't easily extracted from source files.
echo   For example, if multiple configs exist with different values, you'll need to pass them
echo   in manually.
exit /B 1

:setRepoRoot
set REPO_ROOT=%~f1
goto :eof

:copySingleFile
echo F|xcopy /Y /Q "%~f1" "%~f2"
IF NOT %ERRORLEVEL%==0 (
    echo File xcopy operation failed "%~f1" to "%~f2"
    call :DeleteOutputAndExit
)
goto :eof

:copyFolderContents
xcopy /Y /Q /S "%~f1*" "%~f2"
IF NOT %ERRORLEVEL%==0 (
    echo File xcopy operation failed "%~f1*" to "%~f2"
    call :DeleteOutputAndExit
)
goto :eof

:DeleteOutputAndExit
if exist "%DECORATED_BASE_PATH%" rmdir /S /Q "%DECORATED_BASE_PATH%"
exit 1

