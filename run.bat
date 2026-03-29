@echo off
chcp 65001 > nul
REM ====================================================
REM  SocialNetProject - Compile and Run (Windows Batch)
REM ====================================================

echo.
echo Compiling the project...
echo -------------------------

REM Delete old executable if it exists
if exist socialnet.exe del socialnet.exe

REM Compile using g++
g++ -std=c++17 -O2 main.cpp -o socialnet.exe

if %errorlevel% neq 0 (
    echo.
    echo ❌ Compilation failed! Please check your code for errors.
    pause
    exit /b
)

echo.
echo Compilation successful!
echo -------------------------
echo.

REM If commands.txt exists, ask user how to run

REM If commands.txt exists, ask user how to run
if exist commands.txt (
    echo Detected "commands.txt"
    echo.
    echo Choose how to run:
    echo 1. Run interactively ^(type commands manually^)
    echo 2. Run with commands.txt input file
    echo.
    set /p choice=Enter choice ^(1 or 2^): 





  

REM 
if "%choice:~0,1%"=="2" (
    REM === THIS IS THE CORRECTED LINE ===
    if "%choice:~0,1%"=="2" (
        echo.
        echo ▶ Running with commands.txt ...
        echo --------------------------------
        echo.
        socialnet.exe < commands.txt
        echo.
        pause
        exit /b
    )
)

echo.
echo ▶ Running interactively...
echo --------------------------------
echo (Type your commands below. Press Ctrl+Z then Enter to end.)
echo.

socialnet.exe

echo.
pause
