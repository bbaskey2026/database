@echo off
echo Compiling MiniDB...
g++ -O2 -std=c++17 main.cpp index/Index.cpp storage/Storage.cpp db/Database.cpp commands/CommandProcessor.cpp -o minidb.exe
if %ERRORLEVEL% EQU 0 (
    echo Compilation successful!
    echo Launching MiniDB in a new external command prompt window...
    start cmd /k minidb.exe
) else (
    echo Compilation failed.
)
