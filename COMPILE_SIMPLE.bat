@echo off
REM FORCER LE SCRIPT A S'EXECUTER DEPUIS SON PROPRE REPERTOIRE
cd /d "%~dp0"

echo ========================================
echo   COMPILATION ULTRA-SIMPLE
echo ========================================
echo.
echo Repertoire de travail: %CD%
echo.
echo Cette version utilise les outils deja installes sur Windows
echo.

REM Essayer avec Visual Studio Build Tools si disponibles
where cl >nul 2>nul
if %ERRORLEVEL% == 0 (
    echo Visual Studio detecte ! Utilisation de MSVC...
    goto :vs_build
)

REM Essayer avec MinGW si disponible
where gcc >nul 2>nul
if %ERRORLEVEL% == 0 (
    echo GCC detecte ! Utilisation de MinGW...
    goto :mingw_build
)

echo.
echo ❌ AUCUN COMPILATEUR DETECTE
echo.
echo Veuillez installer l'un de ces outils :
echo 1. Visual Studio Community (gratuit)
echo 2. MinGW-w64 depuis winlibs.com
echo 3. Ou utilisez le script COMPILE_WINDOWS.bat complet
echo.
pause
exit /b 1

:vs_build
echo Compilation avec Visual Studio...
if not exist build mkdir build
cd build
cmake -G "Visual Studio 17 2022" ..
cmake --build . --config Release
goto :check_result

:mingw_build
echo Compilation avec MinGW...
if not exist build mkdir build
cd build
cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ..
cmake --build . --config Release
goto :check_result

:check_result
echo.
if exist TheIsleMapApp.exe (
    echo ✅ SUCCESS! TheIsleMapApp.exe cree dans build\
    dir TheIsleMapApp.exe
) else (
    echo ❌ Echec de la compilation
    echo Contenu du dossier build :
    dir
)
pause