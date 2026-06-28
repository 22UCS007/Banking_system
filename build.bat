@echo off
setlocal

echo Building Banking System...

where g++ >nul 2>&1
if errorlevel 1 (
    echo g++ was not found in PATH.
    echo Install MinGW-w64 or MSYS2, then run this script again.
    exit /b 1
)

if not exist build mkdir build

g++ -std=c++17 -Wall -Wextra -Iinclude ^
    src/main.cpp ^
    src/menu.cpp ^
    src/bank.cpp ^
    src/account.cpp ^
    src/savings_account.cpp ^
    src/current_account.cpp ^
    src/transaction.cpp ^
    src/file_manager.cpp ^
    -o build/banking_system.exe

if errorlevel 1 (
    echo Build failed.
    exit /b 1
)

echo.
echo Build successful: build\banking_system.exe
echo Run from project root: build\banking_system.exe
