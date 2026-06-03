Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

$port = 8088
$url = "http://127.0.0.1:$port/"
$root = Split-Path -Parent $PSScriptRoot

Write-Host "Starting voice demo at $url"
Write-Host "Use Chrome or Microsoft Edge and allow microphone access."

$alreadyRunning = $false
try {
    $connection = Get-NetTCPConnection -LocalPort $port -State Listen -ErrorAction Stop | Select-Object -First 1
    $alreadyRunning = $null -ne $connection
} catch {
    $alreadyRunning = $false
}

if (-not $alreadyRunning) {
    Start-Process -FilePath "node" -ArgumentList "tools\serve_voice_demo.js" -WorkingDirectory $root -WindowStyle Hidden
} else {
    Write-Host "Voice demo server is already running on port $port."
}

Start-Sleep -Seconds 1
Start-Process $url
