Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

New-Item -ItemType Directory -Force -Path "build" | Out-Null

g++ -std=c++17 -O2 -Wall -Wextra tools\simulator.cpp -o build\voice_calculator_sim.exe

Write-Host "Simulator built: build\voice_calculator_sim.exe"
Write-Host "Type demo phrases, then type yes/no. Type exit to quit."
& build\voice_calculator_sim.exe
