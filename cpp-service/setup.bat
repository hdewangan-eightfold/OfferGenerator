@echo off
REM C++ Offer Generator Setup Script for Windows

echo Setting up C++ Offer Generator...

REM Check if CMake is installed
cmake --version >nul 2>&1
if %errorlevel% neq 0 (
    echo CMake is required but not installed.
    echo Please install CMake from https://cmake.org/download/
    echo or via Visual Studio Installer
    pause
    exit /b 1
)

REM Create directories
if not exist "external" mkdir external
if not exist "build" mkdir build

echo Dependencies will be automatically downloaded by CMake.
echo Setup complete! Now run:
echo   cd build
echo   cmake .. -G "Visual Studio 16 2019" -A x64
echo   cmake --build . --config Release
echo.
echo Then run the service with:
echo   Release\OfferGenerator.exe

pause
