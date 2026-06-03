param(
  [string]$PhraseFile = "test_phrases\panel_phrases.txt"
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

if (-not (Test-Path -LiteralPath $PhraseFile)) {
  throw "Phrase file not found: $PhraseFile"
}

New-Item -ItemType Directory -Force -Path "build" | Out-Null
$exe = "build\voice_calculator_panel_test.exe"
g++ -std=c++17 -O2 tools\simulator.cpp -o $exe

$inputLines = New-Object System.Collections.Generic.List[string]
Get-Content -LiteralPath $PhraseFile | ForEach-Object {
  $line = $_.Trim()
  if ($line.Length -eq 0 -or $line.StartsWith("#")) { return }
  $inputLines.Add($line)
  if ($line -notmatch '^(store|save|recall|what is stored|repeat|say again|clear|reset|help|what commands)') {
    $inputLines.Add("yes")
  }
}
$inputLines.Add("exit")

$input = $inputLines -join "`n"
$output = $input | & ".\$exe"
$output | Set-Content -LiteralPath "build\panel_phrase_test_output.txt" -Encoding UTF8

$unrecognized = @($output | Select-String -Pattern "Command not recognized")
Write-Host "Tested phrases: $((Get-Content -LiteralPath $PhraseFile | Where-Object { $_.Trim().Length -gt 0 -and -not $_.Trim().StartsWith('#') }).Count)"
Write-Host "Unrecognized responses: $($unrecognized.Count)"
Write-Host "Full output: build\panel_phrase_test_output.txt"
if ($unrecognized.Count -gt 0) {
  $unrecognized | Select-Object -First 20 | ForEach-Object { Write-Host $_.Line }
}
