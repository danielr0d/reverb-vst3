@echo off
echo.
echo Echo VST3 Plugin - Build Script for Windows
echo ==========================================
echo.

where cmake >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: CMake is not installed or not in PATH
    echo.
    echo Please install CMake from: https://cmake.org/download/
    echo Or install via: choco install cmake (if using Chocolatey)
    pause
    exit /b 1
)

where git >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: Git is not installed
    echo Please install Git from: https://git-scm.com/download/win
    pause
    exit /b 1
)

if not exist "vst3sdk" (
    echo Downloading VST3 SDK...
    git clone --depth 1 https://github.com/steinbergmedia/vst3sdk.git
    cd vst3sdk
    echo Initializing submodules...
    git submodule update --init --recursive
    cd ..
) else (
    echo VST3 SDK already present
)

echo.
echo Creating build directory...
if exist "build" rmdir /s /q build
mkdir build
cd build

echo Configuring CMake...
cmake -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release ..

echo.
echo Building...
cmake --build . --config Release

echo.
echo ================================================
echo Build Complete!
echo ================================================
echo.
echo Plugin location:
for /f "delims=" %%A in ('dir /s /b echovy3.dll 2^>nul') do echo   %%A

echo.
echo To install copy the DLL to:
echo   C:\Program Files\Common Files\VST3\
echo.
pause
