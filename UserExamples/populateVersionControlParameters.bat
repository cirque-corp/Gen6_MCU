@echo off
set versionControlID=
set isBranch=
set isWorkingCopyClean=
set useBackupValues=0
set svnCmdExists=0
set svnRepoValid=0
set gitCmdExists=0
set gitRepoValid=0
set versionControlSystem=

setlocal EnableDelayedExpansion EnableExtensions


rem Add SysWOW64 to path in case it isn't to access xcopy if there isn't a 32-bit version already available
set PATH=%PATH%;%SystemRoot%\SysWOW64;

rem Check for path to root as first parameter
IF "%~1"=="" (
    echo Please call with 1st parameter being path to root directory
    echo For example: %~n0 C:\svn\borax_trunk
    exit /B 1
)

rem Check if svn is in path
where svn > nul 2>&1
IF %ERRORLEVEL%==0 (
    rem echo SVN command exists
    set svnCmdExists=1
)

rem Check if git is in path
where git > nul 2>&1
IF %ERRORLEVEL%==0 (
    rem echo GIT command exists
    set gitCmdExists=1
)

rem Check if this is an svn repo
if "%svnCmdExists%"=="1" (
    svn info > nul 2>&1
    if !ERRORLEVEL! EQU 0 (
        rem echo SVN Repo Valid
        set svnRepoValid=1
        set versionControlSystem=svn
    )
)

rem Check if this is a git repo
if "%gitCmdExists%"=="1" (
    git status --short > nul 2>&1
    if !ERRORLEVEL! EQU 0 (
        rem echo Git Repo Valid
        set gitRepoValid=1
        set versionControlSystem=git
    )
)

if "%svnRepoValid%"=="0" (
    if "%gitRepoValid%"=="0" (
        if "%svnCmdExists%"=="0" (
            echo Command 'svn' is not found. Please install and add to PATH variable.
        )
        if "%gitCmdExists%"=="0" (
            echo Command 'git' is not found. Please install and add to PATH variable.
        )
        echo Error: Not an SVN or GIT repo!
        set useBackupValues=1
        goto :BackupValues
    )
)

if "%svnRepoValid%"=="1" goto :GetInfoFromSVN
if "%gitRepoValid%"=="1" goto :GetInfoFromGit


:GetInfoFromSVN
rem Change directory to root so svn commands work.
rem They can take in the path as a parameter, but they expect
rem forward slashes instead of Window's default back slashes.
set previousDir=%cd%
cd "%~1"
set line=

FOR /F "tokens=* USEBACKQ" %%a IN (`svn info .@BASE --show-item last-changed-revision`) DO (
    set versionControlID=%%a
)

FOR /F "tokens=* USEBACKQ" %%a IN (`svn info .@BASE --show-item relative-url`) DO (
    set line=%%a
    IF "!line:~2,8!"=="branches" (
        set isBranch=1
    ) ELSE (
        set isBranch=0
    )
)


rem Check if there are any modified files before clearing and resetting the repo
set isWorkingCopyClean=1
FOR /F "tokens=* USEBACKQ" %%a IN (`svn status -q`) DO (
    IF NOT "%%a"=="" (
        set isWorkingCopyClean=0
    )
)

cd /d "%previousDir%"

rem If no SVN info was retrieved, return an error
IF "%versionControlID%"=="" (
    echo Could not get Subversion info.
    set useBackupValues=1
    goto :BackupValues
)

set isTag=0

goto :BackupValues


:GetInfoFromGit
rem Change directory to root so git commands work on whole repo.
set previousDir=%cd%
cd "%~1"
set line=

FOR /F "tokens=* USEBACKQ" %%a IN (`git rev-parse --short^=7 HEAD`) DO (
    set versionControlID=%%a
)

rem See if this commit exists in remote repo. If it does, mark as not a branch.
rem Otherwise, mark it as a branch.
set isBranch=1
FOR /F "tokens=* USEBACKQ" %%a IN (`git branch -r --contains %versionControlID%`) DO (
    set isBranch=0
)
IF %isBranch% EQU 1 (
    FOR /F "tokens=* USEBACKQ" %%b IN (`git ls-remote --tags origin ^| findstr %versionControlID%`) DO (
        set isBranch=0
    )
)

rem Add 0x in front of Git hash
set versionControlID=0x%versionControlID%


rem Check if there are any modified or added files
set isWorkingCopyClean=1
FOR /F "tokens=* USEBACKQ" %%a IN (`git status --short --untracked-files^=no --porcelain`) DO (
    IF NOT "%%a"=="" (
        set isWorkingCopyClean=0
    )
)

rem Check if what is checked out is a tag
call git describe --exact-match --tags > nul 2>&1
IF %ERRORLEVEL% EQU 0 (
    set isTag=1
) ELSE (
    set isTag=0
)


cd /d "%previousDir%"
goto :BackupValues


:BackupValues
IF "%useBackupValues%"=="1" (
    rem Provide backup values for return variables. The revision field will be
    rem a tag of 99 + the last 6 digits of the Cirque user ID (ie cirq101092 --> 99101092)
    set versionControlID=99%USERNAME:~-6,6%
    set isBranch=1
    set isWorkingCopyClean=0
    set isTag=0
)

rem This is a trick to pass multiple values back to the caller. Otherwise
rem all would be considered local values and would not be accessible after
rem endlocal is called.
rem NOTE: calling 'set' will assign everything after the equals sign to the
rem variable until the end of the command, including spaces. So we have to
rem make sure the command concatenation symbol '&' is right next to the value.
endlocal & set versionControlID=%versionControlID%& set isBranch=%isBranch%& set isWorkingCopyClean=%isWorkingCopyClean%& set versionControlSystem=%versionControlSystem%& set isTag=%isTag%

exit /B
