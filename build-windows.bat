@echo off
setlocal
REM Usage:
REM   build-windows.bat
REM   build-windows.bat D:\Qt\6.5.3\msvc2022_64
set QT_PREFIX=%~1
if "%QT_PREFIX%"=="" set QT_PREFIX=D:\Qt\6.5.3\msvc2022_64
set PATH=C:\Program Files\CMake\bin;%QT_PREFIX%\bin;%PATH%

cmake -B build -G "Visual Studio 18 2026" -A x64 -DCMAKE_PREFIX_PATH=%QT_PREFIX%
if errorlevel 1 (
  echo Fallback to VS 2022 generator...
  cmake -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH=%QT_PREFIX%
)
if errorlevel 1 exit /b 1
cmake --build build --config Release
if errorlevel 1 exit /b 1
echo.
echo Run:
echo   set PATH=%QT_PREFIX%\bin;%%PATH%%
echo   build\Release\RaiseHand.exe
endlocal
