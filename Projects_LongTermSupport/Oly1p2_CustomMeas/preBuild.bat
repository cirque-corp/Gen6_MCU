@echo off
SETLOCAL EnableDelayedExpansion
SETLOCAL ENABLEEXTENSIONS

set "REPO_ROOT=%~dp0..\.."

echo %CD%

call "%REPO_ROOT%\Tools\Scripts\GenerateRevisionNumber.bat"


call "%REPO_ROOT%\Environment\Oly_1p2\Bootloader\Exports\BL_GenObjFromBin.bat" "%~1"