@echo off
echo Welcome to Echo VST3 Plugin Setup
echo ==================================
echo.

echo Checking system requirements...
echo.

echo Looking for git...
where git >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo X Git not found
    echo Please install from: https://git-scm.com/download/win
    goto :error
) else (
    echo✓ Git found
)

echo Looking for Visual Studio Build Tools...
where cl >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo.
    echo X MSVC Compiler not found
    echo Please install Visual Studio 2022 or Build Tools from:
    echo https://visualstudio.microsoft.com/downloads/
    goto :error
) else (
    echo.
    echo ✓ MSVC Compiler found
)

echo.
echo Looking for CMake...
where cmake >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo X CMake not found
    echo Would you like to download CMake? (y/n)
    set /p choice=
    if /i "%choice%"=="y" (
        echo Opening CMake download page...
        start https://cmake.org/download/
    )
    goto :error
) else (
    for /f "tokens=3" %%i in ('cmake --version ^| findstr /R "cmake version"') do (
        echo ✓ CMake found: %%i
    )
)

echo.
echo All requirements met!
echo.
echo Run "build-all.bat" to build the plugin
pause
exit /b 0

:error
echo.
echo Setup incomplete. Please install missing components and try again.
pause
exit /b 1
