@echo off
echo ========================================================
echo  Compilare: Craciun la UniTBV - GameManager
echo ========================================================

set RAYLIB_GCC="C:\raylib\w64devkit\bin\g++.exe"

if not exist %RAYLIB_GCC% (
    echo [EROARE] Nu s-a gasit g++ in C:\raylib\w64devkit\bin\g++.exe!
    echo Incerc compilatorul standard de pe sistem...
    set RAYLIB_GCC=g++
)

%RAYLIB_GCC% src/main.cpp -Isrc -o CraciunLaUniTBV.exe -O2 -lraylib -lopengl32 -lgdi32 -lwinmm

if %ERRORLEVEL% EQU 0 (
    echo.
    echo [SUCCES] Jocul s-a compilat cu succes in "CraciunLaUniTBV.exe"!
    echo Poti rula jocul dand dublu-click pe CraciunLaUniTBV.exe sau executand run.bat
    echo.
) else (
    echo.
    echo [EROARE] A aparut o eroare la compilare.
    echo.
)

pause
