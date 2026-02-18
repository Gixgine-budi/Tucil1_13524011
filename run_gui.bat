@echo off
if not exist bin\queen_solver_gui.exe (
    echo queen_solver_gui.exe not found! Please build first: build_gui.bat
    pause
    exit /b 1
)
bin\queen_solver_gui.exe
