@echo off
SETLOCAL EnableDelayedExpansion
SETLOCAL ENABLEEXTENSIONS

set "REPO_ROOT=%~dp0\..\.."

echo %CD%

call "%REPO_ROOT%\Tools\Scripts\GenerateRevisionNumber.bat"


call "%REPO_ROOT%\Environment\Gen6\Bootloader\Exports\BL_GenObjFromBin.bat" "%~1"