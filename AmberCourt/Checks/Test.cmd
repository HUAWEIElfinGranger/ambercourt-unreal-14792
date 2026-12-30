@echo off
setlocal
pushd "%~dp0"
where cl.exe >nul 2>&1
if errorlevel 1 (
 echo Run from an x64 Native Tools Command Prompt first.
 exit /b 2
)
if not exist Local mkdir Local
set "RULES=..\Reference\Source\AmberCourt"
if /i "%~1"=="starter" set "RULES=..\Starter\Source\OchreKit"
cl.exe /nologo /std:c++20 /EHsc /W4 /WX /I "%RULES%" Trial.cpp /Fo"Local\Trial.obj" /Fe"Local\Trial.exe"
if errorlevel 1 exit /b 3
Local\Trial.exe
set ret=%errorlevel%
popd
exit /b %ret%
