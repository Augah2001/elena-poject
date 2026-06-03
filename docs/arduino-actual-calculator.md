# Arduino IDE Actual Calculator Sketch

Use this sketch when the microphone is connected to the ESP32 and Arduino IDE is being used.

Sketch:

```text
arduino_tests/voice_calculator_actual/voice_calculator_actual.ino
```

## What It Does

- Reads microphone level from ESP32 GPIO34.
- Detects voice activity.
- Runs the calculator parser and dialogue on the ESP32.
- Uses Serial Monitor for text output because no amplifier is available.
- Uses Serial Monitor for the recognized phrase because standard ESP32 is not doing full English speech-to-text.

Flow:

```text
speak near mic
-> ESP32 detects voice activity
-> Serial says: Voice activity detected
-> type recognized phrase in Serial Monitor
-> ESP32 parses/calculates
-> ESP32 prints response
```

## Wiring For Analog Microphone

```text
Mic VCC -> ESP32 3V3
Mic GND -> ESP32 GND
Mic OUT -> ESP32 GPIO34
```

With your known breadboard rows:

```text
ESP32 3V3 = 60I
ESP32 GND = 59I
```

So:

```text
Mic VCC -> row 60 or red rail
Mic GND -> row 59 or blue rail
Mic OUT -> GPIO34
```

## Optional Push-To-Talk Button

The sketch includes optional push-to-talk support on GPIO27.

Default:

```cpp
const bool USE_PUSH_TO_TALK = false;
```

If you add a button:

```text
Button one side -> GPIO27
Button other side -> GND
```

Then change:

```cpp
const bool USE_PUSH_TO_TALK = true;
```

## Arduino IDE Settings

```text
Board: ESP32 Dev Module
Port: your ESP32 COM port
Serial Monitor baud: 115200
Line ending: Newline
```

## Demo

Speak or clap near the microphone. You should see:

```text
Mic level=...
Device: Voice activity detected. Type the recognized math phrase now.
```

Then type:

```text
can you please add five and seven for me
```

Then type:

```text
yes
```

Expected:

```text
Device: I understood five plus seven. Do you want me to continue?
Device: The answer is twelve.
Device: Do you have another question?
```

## Honest Panel Explanation

> The microphone is connected to the ESP32 and voice activity is detected on-device. The calculator parser and dialogue logic run on the ESP32. Full English speech-to-text is not implemented on the standard ESP32, so the current prototype uses recognized text through Serial while preserving the embedded calculator workflow.
