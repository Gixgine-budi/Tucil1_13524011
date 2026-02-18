@echo off
echo Cleaning build artifacts...
echo.

REM Clean src directory
cd src
if exist "*.o" del /Q "*.o"
cd ..

REM Clean imgui directory
cd imgui
if exist "*.o" del /Q "*.o"
cd backends
if exist "*.o" del /Q "*.o"
cd ..\..

REM Clean bin directory
if exist bin\*.exe del /Q bin\*.exe

REM Clean root directory (in case of stray files)
if exist "*.o" del /Q "*.o"
if exist "nul" del /Q "nul"

echo Clean complete!
pause
