@echo off
echo Compiling MiniDB...
g++ -O2 -std=c++17 main.cpp index/Index.cpp storage/Storage.cpp db/Database.cpp commands/CommandProcessor.cpp -o minidb.exe
if %ERRORLEVEL% EQU 0 (
    echo Compilation successful! Created minidb.exe
) else (
    echo Compilation failed.
)
