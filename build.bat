@echo off
echo =========================================================================
echo  Building Agrivoltaic Simulator Using MinGW G++ and FreeGLUT
echo =========================================================================

set CXX=C:\ProgramData\mingw64\mingw64\bin\g++.exe
if not exist "%CXX%" (
    set CXX=g++
)

"%CXX%" -std=c++14 -O2 ^
    src\main.cpp ^
    src\Camera.cpp ^
    src\SunLight.cpp ^
    src\SolarArray.cpp ^
    src\CropSystem.cpp ^
    src\Environment.cpp ^
    src\ShadowMatrix.cpp ^
    src\SimulationEngine.cpp ^
    src\Dashboard.cpp ^
    -Iinclude ^
    -Iexternal\freeglut\include ^
    -Lexternal\freeglut\lib ^
    -lfreeglut -lopengl32 -lglu32 ^
    -o AgrivoltaicSimulator.exe

if %ERRORLEVEL% equ 0 (
    echo.
    echo =========================================================================
    echo  SUCCESS: AgrivoltaicSimulator.exe created successfully!
    echo =========================================================================
) else (
    echo.
    echo [ERROR] Compilation failed.
)
