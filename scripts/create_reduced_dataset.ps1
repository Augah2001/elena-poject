param(
  [string]$SourceDir = "data\synthetic_core_edge_impulse",
  [string]$OutputDir = "data\synthetic_core_fast_edge_impulse",
  [int]$MaxFilesPerLabel = 40
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

if (-not (Test-Path -LiteralPath $SourceDir)) {
  throw "Source dataset folder not found: $SourceDir"
}

if (Test-Path -LiteralPath $OutputDir) {
  Remove-Item -LiteralPath $OutputDir -Recurse -Force
}
New-Item -ItemType Directory -Force -Path $OutputDir | Out-Null

$manifest = New-Object System.Collections.Generic.List[string]
$manifest.Add("path,label,source")
$total = 0

Get-ChildItem -LiteralPath $SourceDir -Directory | Sort-Object Name | ForEach-Object {
  $label = $_.Name
  $targetDir = Join-Path $OutputDir $label
  New-Item -ItemType Directory -Force -Path $targetDir | Out-Null

  $files = Get-ChildItem -LiteralPath $_.FullName -Filter "*.wav" -File |
    Sort-Object Name |
    Select-Object -First $MaxFilesPerLabel

  foreach ($file in $files) {
    $targetPath = Join-Path $targetDir $file.Name
    Copy-Item -LiteralPath $file.FullName -Destination $targetPath
    $relativePath = Resolve-Path -LiteralPath $targetPath -Relative
    $sourcePath = Resolve-Path -LiteralPath $file.FullName -Relative
    $manifest.Add(('"{0}",{1},"{2}"' -f $relativePath, $label, $sourcePath))
    $total++
  }

  Write-Host "Copied $($files.Count) files for label '$label'."
}

$manifestPath = Join-Path $OutputDir "manifest.csv"
$manifest | Set-Content -LiteralPath $manifestPath -Encoding UTF8

Write-Host "Reduced dataset created with $total WAV files."
Write-Host "Output folder: $OutputDir"
