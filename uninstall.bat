@echo off
:: ============================================================
:: MiniDB Uninstaller - Removes MiniDB from your system
:: ============================================================

echo.
echo    +================================================+
echo    ^|          MiniDB Uninstaller                     ^|
echo    +================================================+
echo.

set "INSTALL_DIR=%USERPROFILE%\minidb"

:: Step 1: Remove the install directory
if exist "%INSTALL_DIR%" (
    echo  [1/2] Removing %INSTALL_DIR%...
    rmdir /S /Q "%INSTALL_DIR%"
    echo  [OK] Removed installation folder.
) else (
    echo  [!] Installation folder not found at %INSTALL_DIR%.
)

:: Step 2: Remove from user PATH
echo.
echo  [2/2] Removing MiniDB from your PATH...

for /f "tokens=2*" %%A in ('reg query "HKCU\Environment" /v Path 2^>nul') do set "CURRENT_PATH=%%B"
if defined CURRENT_PATH (
    :: Remove the minidb path entry
    set "NEW_PATH=%CURRENT_PATH%"
    call set "NEW_PATH=%%NEW_PATH:;%INSTALL_DIR%=%%"
    call set "NEW_PATH=%%NEW_PATH:%INSTALL_DIR%;=%%"
    call set "NEW_PATH=%%NEW_PATH:%INSTALL_DIR%=%%"
    setx PATH "%NEW_PATH%" >nul
    echo  [OK] Removed from PATH.
) else (
    echo  [!] Could not read PATH. You may need to remove it manually.
)

echo.
echo    +================================================+
echo    ^|          MiniDB has been uninstalled.           ^|
echo    +================================================+
echo.
pause
