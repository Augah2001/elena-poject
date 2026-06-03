# Audio Clip Workflow

This is the ESP32-adaptable speech output path.

Instead of running heavy TTS on the standard ESP32, generate WAV clips once on the computer and store them locally on the ESP32 SD card, SPIFFS, or LittleFS.

## Generate Clips

List installed voices:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\list_windows_voices.ps1
```

Generate all required clips:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\generate_audio_clips.ps1
```

Use a specific voice:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\generate_audio_clips.ps1 -VoiceName "Microsoft Zira Desktop"
```

Output:

```text
audio/clips/*.wav
```

Format:

```text
WAV
16 kHz
16-bit
mono
```

## How ESP32 Uses Them

The ESP32 does not synthesize full sentences. It assembles sentences from clips:

```text
i_understood.wav + five.wav + plus.wav + seven.wav + do_you_want_continue.wav
the_answer_is.wav + twelve.wav
error.wav + division_by_zero.wav
```

This keeps speech output:

- offline
- memory-efficient
- natural enough for demonstration
- adaptable to MAX98357A I2S speaker output

## Required Hardware For ESP32 Playback

Recommended:

```text
MicroSD card module or SPIFFS/LittleFS
MAX98357A I2S amplifier
4 ohm / 3W speaker
```

## Panel Explanation

> The ESP32 uses offline template-based speech playback. Voice clips are generated once and stored locally, then the firmware assembles prompts and results dynamically. This avoids cloud services and is more reliable than running full English TTS on a standard ESP32.
