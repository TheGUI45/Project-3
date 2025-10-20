@echo off
REM Author: Nate Cowart
REM Date: October 13, 2025
REM Project: Corner Grocer Item Tracker
REM Purpose: Build script using MSVC (run from a Developer Command Prompt).
echo Corner Grocer Item Tracker - Build Script
echo ========================================

REM Check if Visual Studio Build Tools are available
where cl.exe >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo Visual Studio compiler not found in PATH.
    echo Please run this from a Visual Studio Developer Command Prompt.
    echo.
    echo Alternatively, you can:
    echo 1. Open CornerGrocerTracker.vcxproj in Visual Studio and build there
    echo 2. Install MinGW-w64 and use: mingw32-make
    echo.
    pause
    exit /b 1
)

echo Building Corner Grocer Item Tracker...
cl.exe /EHsc /std:c++11 main.cpp GroceryTracker.cpp /Fe:CornerGrocerTracker.exe

if %ERRORLEVEL% EQU 0 (
    echo.
    echo Build successful! Executable created: CornerGrocerTracker.exe
    echo.
    echo To run the program, type: CornerGrocerTracker.exe
    echo.
) else (
    echo.
    echo Build failed! Please check for compilation errors above.
    echo.
)

pause