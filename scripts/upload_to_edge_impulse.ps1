param(
  [string]$DatasetDir = "data\synthetic_edge_impulse",
  [switch]$Training,
  [switch]$Testing,
  [switch]$OneByOne,
  [switch]$Resume,
  [int]$Retries = 2,
  [int]$RetryDelaySeconds = 10
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

$uploader = Get-Command edge-impulse-uploader -ErrorAction SilentlyContinue
if (-not $uploader) {
  throw "edge-impulse-uploader is not installed. Install it with: npm install -g edge-impulse-cli"
}

if (-not (Test-Path -LiteralPath $DatasetDir)) {
  throw "Dataset folder not found: $DatasetDir"
}

$categoryArgs = @()
if ($Training) { $categoryArgs = @("--category", "training") }
if ($Testing) { $categoryArgs = @("--category", "testing") }

$labelDirs = Get-ChildItem -LiteralPath $DatasetDir -Directory | Sort-Object Name
$logName = if ($Training) { "uploaded_training.log" } elseif ($Testing) { "uploaded_testing.log" } else { "uploaded.log" }
$logPath = Join-Path $DatasetDir $logName
$uploaded = New-Object 'System.Collections.Generic.HashSet[string]'

if ($Resume -and (Test-Path -LiteralPath $logPath)) {
  Get-Content -LiteralPath $logPath | Where-Object { $_.Trim().Length -gt 0 } | ForEach-Object {
    [void]$uploaded.Add($_.Trim())
  }
  Write-Host "Resume enabled. Loaded $($uploaded.Count) uploaded file records from $logPath"
} elseif ($Resume) {
  Write-Host "Resume enabled. New upload log will be created at $logPath"
}

function Invoke-Upload {
  param(
    [string]$Label,
    [string[]]$Paths,
    [string[]]$CategoryArgs
  )

  for ($attempt = 1; $attempt -le ($Retries + 1); $attempt++) {
    if ($CategoryArgs.Count -gt 0) {
      & edge-impulse-uploader --label $Label @CategoryArgs @Paths
    } else {
      & edge-impulse-uploader --label $Label @Paths
    }

    if ($LASTEXITCODE -eq 0) {
      return $true
    }

    if ($attempt -le $Retries) {
      Write-Warning "Upload failed for label '$Label' on attempt $attempt. Retrying in $RetryDelaySeconds seconds..."
      Start-Sleep -Seconds $RetryDelaySeconds
    }
  }

  return $false
}

foreach ($dir in $labelDirs) {
  $files = Get-ChildItem -LiteralPath $dir.FullName -Filter "*.wav" -File
  if ($Resume) {
    $files = @($files | Where-Object { -not $uploaded.Contains($_.FullName) })
  }

  if ($files.Count -eq 0) {
    Write-Host "Skipping $($dir.Name), no WAV files to upload."
    continue
  }

  Write-Host "Uploading $($files.Count) files as label '$($dir.Name)'..."
  if ($OneByOne) {
    foreach ($file in $files) {
      $ok = Invoke-Upload -Label $dir.Name -Paths @($file.FullName) -CategoryArgs $categoryArgs
      if (-not $ok) {
        throw "Upload failed after retries: $($file.FullName)"
      }
      if ($Resume) {
        Add-Content -LiteralPath $logPath -Value $file.FullName
        [void]$uploaded.Add($file.FullName)
      }
    }
  } else {
    $filePaths = @($files | ForEach-Object { $_.FullName })
    $ok = Invoke-Upload -Label $dir.Name -Paths $filePaths -CategoryArgs $categoryArgs
    if (-not $ok) {
      throw "Batch upload failed after retries for label '$($dir.Name)'. Rerun with -OneByOne -Resume to continue safely."
    }
    if ($Resume) {
      foreach ($file in $files) {
        Add-Content -LiteralPath $logPath -Value $file.FullName
        [void]$uploaded.Add($file.FullName)
      }
    }
  }
}

Write-Host "Upload complete."
