@echo off
echo ========================================
echo    C++ Program Compiler and Runner
echo ========================================
echo.

REM Check if g++ is available
g++ --version >nul 2>&1
if %errorlevel% neq 0 (
    echo Error: g++ compiler not found!
    echo Please install MinGW-w64 or add g++ to your PATH
    pause
    exit /b 1
)

echo Compiling main.cpp...
echo.

REM Compile the program with debugging information and all warnings
g++ -Wall -Wextra -std=c++17 -g -o main.exe main.cpp

REM Check if compilation was successful
if %errorlevel% neq 0 (
    echo.
    echo *** COMPILATION FAILED ***
    echo Please fix the errors above and try again.
    pause
    exit /b 1
)

echo Compilation successful!
echo.
echo ========================================
echo           Running Program
echo ========================================
echo.

REM Run the compiled program
main.exe

echo.
echo ========================================
echo         Program Execution Complete
echo ========================================
pause