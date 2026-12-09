@echo off
rem Configures and builds from a plain terminal (sets up the MSVC environment first).
rem Usage: scripts\build.cmd [debug|release]
setlocal
set PRESET=%1
if "%PRESET%"=="" set PRESET=release

set VSWHERE="%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist %VSWHERE% (
    for /f "usebackq tokens=*" %%i in (`%VSWHERE% -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set VSPATH=%%i
)

rem vswhere does not always see standalone Build Tools installs; scan the default locations.
if not defined VSPATH (
    for /d %%v in ("%ProgramFiles(x86)%\Microsoft Visual Studio\*" "%ProgramFiles%\Microsoft Visual Studio\*") do (
        for /d %%e in ("%%~v\*") do (
            if exist "%%~e\VC\Auxiliary\Build\vcvars64.bat" set VSPATH=%%~e
        )
    )
)

if not defined VSPATH (
    echo MSVC build tools not found.
    exit /b 1
)

call "%VSPATH%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1

rem Configure only a new build: after that Ninja reruns CMake itself when a CMakeLists.txt or a globbed folder changes.
if not exist "%~dp0..\build\%PRESET%\build.ninja" (
    cmake --preset %PRESET% || exit /b 1
)
if "%2"=="" (
    cmake --build --preset %PRESET% || exit /b 1
) else (
    cmake --build --preset %PRESET% --target %2 || exit /b 1
)
