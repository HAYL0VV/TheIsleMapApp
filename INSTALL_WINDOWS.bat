@echo off
echo ========================================
echo   TheIsleMapApp - Installation Windows
echo ========================================
echo.

echo Etape 1: Telechargement des outils...
echo Veuillez telecharger et installer:
echo.
echo 1. WinLibs (GCC pour Windows):
echo    https://winlibs.com/
echo    Choisir: "GCC 13.2.0 + MinGW-w64 11.0.0 (UCRT) - release 6"
echo.
echo 2. CMake:
echo    https://cmake.org/download/
echo    Cocher "Add CMake to system PATH"
echo.
echo Appuyez sur une touche une fois l'installation terminee...
pause

echo.
echo Etape 2: Configuration de l'environnement...
set PATH=%PATH%;C:\mingw64\bin
echo PATH mis a jour avec MinGW

echo.
echo Etape 3: Compilation...
if not exist build mkdir build
cd build

echo Configuration du projet...
cmake -G "MinGW Makefiles" ..

echo Compilation en cours...
cmake --build . --config Release

echo.
echo ========================================
echo   Installation terminee !
echo ========================================
echo.
echo Votre application se trouve dans: build\TheIsleMapApp.exe
echo.
pause