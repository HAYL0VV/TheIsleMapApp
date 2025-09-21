@echo off
setlocal enabledelayedexpansion

REM FORCER LE SCRIPT A S'EXECUTER DEPUIS SON PROPRE REPERTOIRE
cd /d "%~dp0"

echo ========================================
echo   TheIsleMapApp - Compilation Windows
echo ========================================
echo.
echo Repertoire de travail: %CD%
echo.

REM Vérifier si les outils existent déjà
where cmake >nul 2>nul
if %ERRORLEVEL% == 0 (
    echo CMake deja installe !
    goto :check_gcc
)

echo ETAPE 1: Installation de CMake...
echo Telechargement de CMake (portable)...
powershell -Command "Invoke-WebRequest -Uri 'https://github.com/Kitware/CMake/releases/download/v3.28.1/cmake-3.28.1-windows-x86_64.zip' -OutFile 'cmake.zip'"
echo Extraction de CMake...
powershell -Command "Expand-Archive -Path 'cmake.zip' -DestinationPath '.' -Force"
del cmake.zip
set "CMAKE_DIR=%CD%\cmake-3.28.1-windows-x86_64\bin"
set "PATH=%CMAKE_DIR%;%PATH%"

:check_gcc
where gcc >nul 2>nul
if %ERRORLEVEL% == 0 (
    echo GCC deja installe !
    goto :compile
)

echo ETAPE 2: Installation de GCC (MinGW)...
echo Telechargement de WinLibs...
powershell -Command "Invoke-WebRequest -Uri 'https://github.com/brechtsanders/winlibs_mingw/releases/download/13.2.0-16.0.6-11.0.1-msvcrt-r1/winlibs-x86_64-posix-seh-gcc-13.2.0-mingw-w64msvcrt-11.0.1-r1.zip' -OutFile 'winlibs.zip'"
echo Extraction de WinLibs...
powershell -Command "Expand-Archive -Path 'winlibs.zip' -DestinationPath '.' -Force"
del winlibs.zip
set "MINGW_DIR=%CD%\mingw64\bin"
set "PATH=%MINGW_DIR%;%PATH%"

:compile
echo.
echo ETAPE 3: Compilation...

REM Nettoyer build précédent
if exist build (
    echo Nettoyage du build precedent...
    rmdir /s /q build
)
mkdir build
cd build

echo Configuration du projet (version Windows)...
copy ..\CMakeLists_WINDOWS.txt ..\CMakeLists.txt
cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ..
if %ERRORLEVEL% neq 0 (
    echo ERREUR: Configuration echouee !
    echo Verifiez que toutes les dependances sont presentes.
    pause
    exit /b 1
)

echo Compilation en cours...
cmake --build . --config Release
if %ERRORLEVEL% neq 0 (
    echo ERREUR: Compilation echouee !
    pause
    exit /b 1
)

REM Copier les assets
echo Copie des assets...
if not exist assets mkdir assets
xcopy ..\assets assets\ /E /Y /I >nul 2>nul

REM Vérifier que l'exe existe
if exist TheIsleMapApp.exe (
    echo.
    echo ========================================
    echo   ✅ COMPILATION REUSSIE !
    echo ========================================
    echo.
    echo Votre application : %CD%\TheIsleMapApp.exe
    echo Taille du fichier: 
    dir TheIsleMapApp.exe | find "TheIsleMapApp.exe"
    echo.
    echo Pour lancer: double-cliquez sur TheIsleMapApp.exe
    echo.
) else (
    echo.
    echo ========================================
    echo   ❌ ERREUR - EXE NON TROUVE
    echo ========================================
    echo.
    echo L'executable n'a pas ete cree.
    echo Voici le contenu du dossier build:
    dir
    echo.
)

pause