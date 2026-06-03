# ESP32 + Laptop Voice Output Demo

This is the best setup when there is no speaker amplifier.

The ESP32 runs the calculator firmware. The laptop provides:

- speech recognition through the browser microphone
- speech output through the laptop speaker
- USB Serial bridge to the ESP32

Flow:

```text
User speaks to laptop
-> browser recognizes speech
-> browser sends phrase to ESP32 over USB Serial
-> ESP32 parses/calculates
-> ESP32 sends response over Serial
-> browser speaks the ESP32 response
```

This means the calculator logic is still running on the microcontroller.

## 1. Upload Firmware To ESP32

Install PlatformIO in VS Code, open this project folder, then upload:

```powershell
pio run -t upload
```

If using PlatformIO in VS Code:

```text
PlatformIO sidebar -> Project Tasks -> esp32dev -> Upload
```

The firmware is:

```text
src/main.cpp
```

Baud rate:

```text
115200
```

## 2. Start The Voice Demo

Run:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\run_voice_demo.ps1
```

Use Chrome or Microsoft Edge.

## 3. Connect ESP32

On the page:

```text
Connect ESP32
```

Choose the ESP32 COM port.

Then click:

```text
Start Listening
```

## 4. Demo Phrases

Say:

```text
Can you please add five and seven for me?
```

The ESP32 should respond:

```text
I understood five plus seven. Do you want me to continue?
```

Then say:

```text
yes
```

The laptop will speak the ESP32 result.

## Panel Explanation

> The ESP32 runs the embedded rule-based NLP parser and calculation engine. Because no amplifier module is available, the laptop is only acting as the speech input/output terminal over USB Serial. The calculation logic and dialogue state machine are still executing on the microcontroller.
