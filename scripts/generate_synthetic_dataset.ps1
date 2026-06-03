param(
  [string]$OutputDir = "data\synthetic_edge_impulse",
  [int]$RepeatsPerPhrase = 2,
  [switch]$KeywordOnly,
  [switch]$CoreOnly,
  [switch]$DemoPhrasesOnly,
  [switch]$PanelPhrasesOnly
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

Add-Type -AssemblyName System.Speech

$root = Join-Path (Get-Location) $OutputDir
New-Item -ItemType Directory -Force -Path $root | Out-Null

$phraseClasses = [ordered]@{
  add = @(
    "add",
    "plus",
    "please add",
    "what is five plus seven",
    "can you add five and seven",
    "calculate five plus seven"
  )
  subtract = @(
    "subtract",
    "minus",
    "please subtract",
    "twelve minus five",
    "subtract five from twelve",
    "calculate twelve minus five"
  )
  multiply = @(
    "multiply",
    "times",
    "please multiply",
    "seven times eight",
    "multiply seven by eight",
    "calculate seven times eight"
  )
  divide = @(
    "divide",
    "divided by",
    "please divide",
    "ten divided by two",
    "divide ten by two",
    "calculate ten over two"
  )
  sine = @(
    "sine",
    "sin",
    "sine of thirty",
    "calculate sine of thirty",
    "what is sine of thirty degrees"
  )
  cosine = @(
    "cosine",
    "cos",
    "cosine of sixty",
    "calculate cosine of sixty",
    "what is cosine of sixty degrees"
  )
  tangent = @(
    "tangent",
    "tan",
    "tangent of forty five",
    "calculate tangent of forty five",
    "what is tangent of forty five degrees"
  )
  sqrt = @(
    "square root",
    "root",
    "square root of eighty one",
    "find the square root of eighty one",
    "calculate square root of eighty one"
  )
  log = @(
    "log",
    "logarithm",
    "log of one hundred",
    "calculate log of one hundred",
    "what is the logarithm of one hundred"
  )
  yes = @(
    "yes",
    "yeah",
    "correct",
    "confirm",
    "okay",
    "proceed",
    "go ahead"
  )
  no = @(
    "no",
    "wrong",
    "cancel",
    "stop",
    "do not calculate",
    "that is wrong"
  )
  help = @(
    "help",
    "commands",
    "what can I say",
    "list commands",
    "help me"
  )
  clear = @(
    "clear",
    "reset",
    "clear all",
    "clear calculation",
    "reset calculator"
  )
  repeat = @(
    "repeat",
    "say again",
    "again",
    "repeat that",
    "say it again"
  )
  store_result = @(
    "store result",
    "save result",
    "store the answer",
    "save the answer",
    "remember result"
  )
  recall_result = @(
    "recall result",
    "stored result",
    "memory",
    "recall memory",
    "what is stored"
  )
  unknown = @(
    "hello",
    "how are you",
    "open the door",
    "today is sunny",
    "this is not mathematics",
    "play music",
    "turn on the lights",
    "university project",
    "background speech"
  )
}

$keywordClasses = [ordered]@{
  add = @("add", "plus", "sum")
  subtract = @("subtract", "minus", "difference")
  multiply = @("multiply", "times", "product")
  divide = @("divide", "divided", "quotient")
  sine = @("sine", "sin")
  cosine = @("cosine", "cos")
  tangent = @("tangent", "tan")
  sqrt = @("square root", "root")
  log = @("log", "logarithm")
  yes = @("yes", "yeah", "correct", "confirm", "okay", "proceed")
  no = @("no", "wrong", "cancel", "stop")
  help = @("help", "commands")
  clear = @("clear", "reset")
  repeat = @("repeat", "again")
  store_result = @("store result", "save result", "store answer", "save answer")
  recall_result = @("recall result", "memory", "stored result", "recall memory")
  unknown = @(
    "hello",
    "how are you",
    "open door",
    "today",
    "music",
    "lights",
    "university",
    "project",
    "background",
    "random"
  )
}

$coreClasses = [ordered]@{
  add = @("add", "plus", "sum")
  subtract = @("subtract", "minus", "difference")
  multiply = @("multiply", "times", "product")
  divide = @("divide", "divided", "quotient")
  sqrt = @("square root", "root")
  yes = @("yes", "yeah", "correct", "confirm", "okay", "proceed")
  no = @("no", "wrong", "cancel", "stop")
  unknown = @(
    "hello",
    "how are you",
    "open door",
    "today",
    "music",
    "lights",
    "university",
    "project",
    "background",
    "random"
  )
}

$demoPhraseClasses = [ordered]@{
  add_five_seven = @(
    "add five and seven",
    "add five plus seven",
    "five plus seven",
    "calculate five plus seven",
    "what is five plus seven",
    "please add five and seven",
    "can you add five and seven",
    "sum of five and seven"
  )
  multiply_seven_eight = @(
    "multiply seven by eight",
    "seven times eight",
    "calculate seven times eight",
    "what is seven times eight",
    "product of seven and eight",
    "please multiply seven by eight",
    "can you multiply seven and eight"
  )
  square_root_eighty_one = @(
    "square root of eighty one",
    "find square root of eighty one",
    "root of eighty one",
    "calculate square root of eighty one",
    "what is the square root of eighty one",
    "please find the square root of eighty one"
  )
  divide_five_zero = @(
    "divide five by zero",
    "five divided by zero",
    "calculate five divided by zero",
    "what is five over zero",
    "please divide five by zero",
    "can you divide five by zero"
  )
  yes = @(
    "yes",
    "yeah",
    "correct",
    "confirm",
    "proceed",
    "okay",
    "calculate",
    "go ahead"
  )
  no = @(
    "no",
    "cancel",
    "wrong",
    "stop",
    "do not calculate",
    "that is wrong",
    "cancel that"
  )
  store_result = @(
    "store result",
    "save result",
    "remember answer",
    "store answer",
    "save the answer",
    "remember result"
  )
  recall_result = @(
    "recall result",
    "stored result",
    "memory",
    "what is stored",
    "recall answer",
    "read memory",
    "what is in memory"
  )
  help = @(
    "help",
    "commands",
    "what can I say",
    "list commands",
    "help me",
    "show commands",
    "available commands"
  )
  unknown = @(
    "hello",
    "how are you",
    "today is sunny",
    "random talking",
    "open the door",
    "play music",
    "turn on the lights",
    "university project",
    "background speech",
    "please",
    "can you",
    "what is",
    "I am waiting",
    "testing one two three",
    "this is not a command",
    "paper noise",
    "chair noise",
    "good morning",
    "thank you",
    "speak louder"
  )
}

$panelPhraseClasses = [ordered]@{
  add_five_seven = @(
    "add five and seven",
    "five plus seven",
    "what is five plus seven",
    "calculate five plus seven",
    "please add five and seven"
  )
  subtract_twelve_five = @(
    "subtract five from twelve",
    "twelve minus five",
    "what is twelve minus five",
    "difference between twelve and five",
    "take five away from twelve"
  )
  multiply_seven_eight = @(
    "multiply seven by eight",
    "seven times eight",
    "what is seven times eight",
    "product of seven and eight",
    "calculate seven times eight"
  )
  divide_ten_two = @(
    "divide ten by two",
    "ten divided by two",
    "what is ten over two",
    "calculate ten divided by two",
    "split ten by two"
  )
  divide_five_zero = @(
    "divide five by zero",
    "five divided by zero",
    "what is five over zero",
    "calculate five divided by zero",
    "please divide five by zero"
  )
  square_root_eighty_one = @(
    "square root of eighty one",
    "root of eighty one",
    "find square root of eighty one",
    "calculate square root of eighty one",
    "what is the square root of eighty one"
  )
  sine_thirty = @(
    "sine of thirty",
    "sine of thirty degrees",
    "calculate sine of thirty",
    "what is sine of thirty",
    "find sine of thirty degrees"
  )
  cosine_sixty = @(
    "cosine of sixty",
    "cosine of sixty degrees",
    "calculate cosine of sixty",
    "what is cosine of sixty",
    "find cosine of sixty degrees"
  )
  log_one_hundred = @(
    "log of one hundred",
    "logarithm of one hundred",
    "calculate log of one hundred",
    "what is log of one hundred",
    "find logarithm of one hundred"
  )
  power_two_three = @(
    "two to the power of three",
    "two raised to three",
    "calculate two power three",
    "what is two to the power of three",
    "two exponent three"
  )
  percent_twenty_fifty = @(
    "twenty percent of fifty",
    "what is twenty percent of fifty",
    "calculate twenty percent of fifty",
    "find twenty percent of fifty",
    "percentage twenty of fifty"
  )
  reciprocal_four = @(
    "reciprocal of four",
    "inverse of four",
    "find reciprocal of four",
    "calculate reciprocal of four",
    "what is the inverse of four"
  )
  yes = @(
    "yes",
    "yeah",
    "correct",
    "confirm",
    "proceed",
    "okay",
    "calculate",
    "go ahead"
  )
  no = @(
    "no",
    "cancel",
    "wrong",
    "stop",
    "do not calculate",
    "that is wrong",
    "cancel that"
  )
  help = @(
    "help",
    "commands",
    "what can I say",
    "list commands",
    "help me",
    "show commands",
    "available commands"
  )
  unknown = @(
    "hello",
    "how are you",
    "today is sunny",
    "random talking",
    "open the door",
    "play music",
    "turn on the lights",
    "university project",
    "background speech",
    "please",
    "can you",
    "what is",
    "I am waiting",
    "testing one two three",
    "this is not a command",
    "good morning",
    "thank you",
    "speak louder"
  )
}

$classes = if ($PanelPhrasesOnly) { $panelPhraseClasses } elseif ($DemoPhrasesOnly) { $demoPhraseClasses } elseif ($CoreOnly) { $coreClasses } elseif ($KeywordOnly) { $keywordClasses } else { $phraseClasses }

$synth = New-Object System.Speech.Synthesis.SpeechSynthesizer
$voices = @($synth.GetInstalledVoices() | Where-Object { $_.Enabled } | ForEach-Object { $_.VoiceInfo.Name })
if ($voices.Count -eq 0) {
  throw "No Windows speech synthesis voices are installed."
}

$rates = @(-2, 0, 2)
$format = New-Object System.Speech.AudioFormat.SpeechAudioFormatInfo(
  16000,
  [System.Speech.AudioFormat.AudioBitsPerSample]::Sixteen,
  [System.Speech.AudioFormat.AudioChannel]::Mono
)

$manifest = New-Object System.Collections.Generic.List[string]
$manifest.Add("path,label,phrase,voice,rate")

function Convert-SafeName([string]$Text) {
  $safe = $Text.ToLowerInvariant() -replace "[^a-z0-9]+", "_"
  $safe = $safe.Trim("_")
  if ([string]::IsNullOrWhiteSpace($safe)) { return "sample" }
  return $safe
}

$total = 0
foreach ($label in $classes.Keys) {
  $labelDir = Join-Path $root $label
  New-Item -ItemType Directory -Force -Path $labelDir | Out-Null

  $phrases = $classes[$label]
  $index = 0
  foreach ($phrase in $phrases) {
    for ($repeat = 0; $repeat -lt $RepeatsPerPhrase; $repeat++) {
      foreach ($voice in $voices) {
        foreach ($rate in $rates) {
          $index++
          $fileName = "{0}_{1:D4}_r{2}_{3}.wav" -f $label, $index, $repeat, (Convert-SafeName $phrase)
          $filePath = Join-Path $labelDir $fileName

          $synth.SelectVoice($voice)
          $synth.Rate = $rate
          $synth.SetOutputToWaveFile($filePath, $format)
          $synth.Speak($phrase)
          $synth.SetOutputToNull()

          $relativePath = Resolve-Path -LiteralPath $filePath -Relative
          $escapedPhrase = $phrase.Replace('"', '""')
          $escapedVoice = $voice.Replace('"', '""')
          $manifest.Add(('"{0}",{1},"{2}","{3}",{4}' -f $relativePath, $label, $escapedPhrase, $escapedVoice, $rate))
          $total++
        }
      }
    }
  }
}

$manifestPath = Join-Path $root "manifest.csv"
$manifest | Set-Content -LiteralPath $manifestPath -Encoding UTF8

Write-Host "Generated $total WAV files."
Write-Host "Dataset folder: $root"
Write-Host "Manifest: $manifestPath"
Write-Host "Import each label folder into Edge Impulse Data acquisition with the matching label."
