@echo off
setlocal
if not exist "%UE59%\Engine\Binaries\Win64\UnrealEditor.exe" exit /b 2
"%UE59%\Engine\Binaries\Win64\UnrealEditor.exe" "%~dp0AmberCourt.uproject" -game -windowed -ResX=1440 -ResY=810 -nosplash -NoSound %*
exit /b %ERRORLEVEL%
