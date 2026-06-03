param(
  [string]$Manifest = "audio\clip_manifest.csv",
  [string]$OutputDir = "audio\clips",
  [string]$VoiceName = "",
  [int]$Rate = -1
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

if (-not (Test-Path -LiteralPath $Manifest)) {
  throw "Manifest not found: $Manifest"
}

Add-Type -AssemblyName System.Speech

$synth = New-Object System.Speech.Synthesis.SpeechSynthesizer
$voices = @($synth.GetInstalledVoices() | Where-Object { $_.Enabled } | ForEach-Object { $_.VoiceInfo.Name })
if ($voices.Count -eq 0) {
  throw "No Windows speech synthesis voices are installed."
}

if ([string]::IsNullOrWhiteSpace($VoiceName)) {
  $preferred = @(
    "Microsoft Jenny Online",
    "Microsoft Aria Online",
    "Microsoft Michelle Online",
    "Microsoft Zira Desktop",
    "Microsoft David Desktop"
  )
  foreach ($candidate in $preferred) {
    if ($voices -contains $candidate) {
      $VoiceName = $candidate
      break
    }
  }
  if ([string]::IsNullOrWhiteSpace($VoiceName)) {
    $VoiceName = $voices[0]
  }
}

if (-not ($voices -contains $VoiceName)) {
  Write-Host "Available voices:"
  $voices | ForEach-Object { Write-Host "  $_" }
  throw "Voice not found: $VoiceName"
}

New-Item -ItemType Directory -Force -Path $OutputDir | Out-Null

$format = New-Object System.Speech.AudioFormat.SpeechAudioFormatInfo(
  16000,
  [System.Speech.AudioFormat.AudioBitsPerSample]::Sixteen,
  [System.Speech.AudioFormat.AudioChannel]::Mono
)

$synth.SelectVoice($VoiceName)
$synth.Rate = $Rate

$rows = Import-Csv -LiteralPath $Manifest
$count = 0
foreach ($row in $rows) {
  $target = Join-Path $OutputDir $row.filename
  $synth.SetOutputToWaveFile($target, $format)
  $synth.Speak($row.text)
  $synth.SetOutputToNull()
  $count++
}

Write-Host "Generated $count audio clips."
Write-Host "Voice: $VoiceName"
Write-Host "Output: $OutputDir"
Write-Host "Format: WAV, 16 kHz, 16-bit, mono"
