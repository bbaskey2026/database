Write-Host "Compiling MiniDB..." -ForegroundColor Cyan
g++ -O2 -std=c++17 main.cpp index/Index.cpp storage/Storage.cpp db/Database.cpp commands/CommandProcessor.cpp -o minidb.exe
if ($LASTEXITCODE -eq 0) {
    Write-Host "Compilation successful!" -ForegroundColor Green
    Write-Host "Launching MiniDB in a new external PowerShell window..." -ForegroundColor Cyan
    Start-Process powershell -ArgumentList "-NoExit", "-Command", ".\minidb.exe"
} else {
    Write-Host "Compilation failed." -ForegroundColor Red
}
