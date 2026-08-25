@echo off
:: ============================================================
:: MiniDB Installer - Adds MiniDB to your system PATH
:: Run this script as Administrator for system-wide install,
:: or as a normal user for user-level install.
:: ============================================================

echo.
echo    +================================================+
echo    ^|          MiniDB Deployment Script               ^|
echo    +================================================+
echo.

:: Step 1: Compile the latest source
echo  [1/3] Compiling MiniDB...
g++ -O2 -std=c++17 main.cpp index/Index.cpp storage/Storage.cpp db/Database.cpp commands/CommandProcessor.cpp -o minidb.exe
if %ERRORLEVEL% NEQ 0 (
    echo  [X] Compilation failed. Fix errors and try again.
    pause
    exit /b 1
)
echo  [OK] Compilation successful.

:: Step 2: Create deployment folder
set "INSTALL_DIR=%USERPROFILE%\minidb"
echo.
echo  [2/3] Creating deployment folder at: %INSTALL_DIR%
if not exist "%INSTALL_DIR%" mkdir "%INSTALL_DIR%"
copy /Y minidb.exe "%INSTALL_DIR%\minidb.exe" >nul
echo  [OK] Copied minidb.exe to %INSTALL_DIR%

:: Step 3: Add to user PATH (if not already there)
echo.
echo  [3/3] Adding MiniDB to your PATH...

:: Check if already in PATH
echo %PATH% | findstr /I /C:"%INSTALL_DIR%" >nul
if %ERRORLEVEL% EQU 0 (
    echo  [OK] MiniDB is already in your PATH.
) else (
    :: Add to user-level PATH using setx
    for /f "tokens=2*" %%A in ('reg query "HKCU\Environment" /v Path 2^>nul') do set "CURRENT_PATH=%%B"
    if defined CURRENT_PATH (
        setx PATH "%CURRENT_PATH%;%INSTALL_DIR%" >nul
    ) else (
        setx PATH "%INSTALL_DIR%" >nul
    )
    echo  [OK] Added %INSTALL_DIR% to your user PATH.
)

echo.
echo    +================================================+
echo    ^|          Installation Complete!                 ^|
echo    +================================================+
echo.
echo    You can now open a NEW terminal and type:
echo.
echo        minidb
echo.
echo    to launch MiniDB from anywhere on your system.
echo.
echo    Install location: %INSTALL_DIR%
echo    To uninstall, remove that folder and its PATH entry.
echo.
pause
