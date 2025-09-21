@echo off
echo ========================================
echo   TheIsleMapApp - Compilation Windows
echo ========================================
echo.
echo ETAPE 1: Installation automatique des outils...
echo.

REM Téléchargement automatique de CMake
echo Telechargement de CMake...
powershell -Command "Invoke-WebRequest -Uri 'https://github.com/Kitware/CMake/releases/download/v3.28.1/cmake-3.28.1-windows-x86_64.msi' -OutFile 'cmake-installer.msi'"
echo Installation de CMake...
start /wait msiexec /i cmake-installer.msi /quiet ADD_CMAKE_TO_PATH=System
del cmake-installer.msi

REM Téléchargement de WinLibs
echo Telechargement de WinLibs (GCC Windows)...
powershell -Command "Invoke-WebRequest -Uri 'https://github.com/brechtsanders/winlibs_mingw/releases/download/13.2.0-16.0.6-11.0.1-msvcrt-r1/winlibs-x86_64-posix-seh-gcc-13.2.0-mingw-w64msvcrt-11.0.1-r1.zip' -OutFile 'winlibs.zip'"
echo Extraction de WinLibs...
powershell -Command "Expand-Archive -Path 'winlibs.zip' -DestinationPath 'C:\' -Force"
del winlibs.zip

echo.
echo ETAPE 2: Configuration de l'environnement...
set PATH=%PATH%;C:\mingw64\bin;C:\Program Files\CMake\bin

echo.
echo ETAPE 3: Compilation...
if not exist build mkdir build
cd build

echo Configuration du projet...
cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release ..

echo Compilation (cela peut prendre quelques minutes)...
cmake --build . --config Release --parallel 4

echo.
echo ========================================
echo   COMPILATION TERMINEE !
echo ========================================
echo.
echo Votre application : build\TheIsleMapApp.exe
echo.
echo Pour lancer : double-cliquez sur TheIsleMapApp.exe
echo.
pause