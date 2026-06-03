Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

New-Item -ItemType Directory -Force -Path "build" | Out-Null
$exe = "build\voice_calculator_edge_test.exe"
g++ -std=c++17 -O2 tools\simulator.cpp -o $exe

$input = (Get-Content -LiteralPath "test_phrases\conversation_edge_cases.txt") -join "`n"
$input += "`nexit`n"
$output = $input | & ".\$exe"
$output | Set-Content -LiteralPath "build\conversation_edge_test_output.txt" -Encoding UTF8

Write-Host "Conversation edge test complete."
Write-Host "Output: build\conversation_edge_test_output.txt"
Select-String -Path "build\conversation_edge_test_output.txt" -Pattern "Device:" | ForEach-Object { Write-Host $_.Line }
