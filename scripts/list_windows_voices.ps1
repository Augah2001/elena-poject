Add-Type -AssemblyName System.Speech
$synth = New-Object System.Speech.Synthesis.SpeechSynthesizer
$synth.GetInstalledVoices() |
  Where-Object { $_.Enabled } |
  ForEach-Object {
    [pscustomobject]@{
      Name = $_.VoiceInfo.Name
      Culture = $_.VoiceInfo.Culture
      Gender = $_.VoiceInfo.Gender
      Age = $_.VoiceInfo.Age
    }
  } |
  Format-Table -AutoSize
