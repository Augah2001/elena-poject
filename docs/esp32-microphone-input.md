# ESP32 Microphone Input

This project can use a microphone connected to the ESP32, but first the microphone must be tested.

Important distinction:

```text
Microphone connected to ESP32 = ESP32 receives audio signal
Speech recognition on ESP32   = extra software/model required
```

The current reliable calculator parser expects recognized text. A standard ESP32 can test microphone levels easily, but full English speech-to-text is not realistic without a trained command model or a separate speech-recognition module.

## Step 1: Identify Your Microphone

If the pins are:

```text
VCC, GND, OUT
```

use the analog mic test.

If the pins are:

```text
VDD, GND, SCK, WS, SD, L/R
```

use the I2S mic test.

## Analog Mic Wiring

```text
Mic VCC -> ESP32 3V3
Mic GND -> ESP32 GND
Mic OUT -> ESP32 GPIO34
```

Arduino test sketch:

```text
arduino_tests/analog_mic_level_test/analog_mic_level_test.ino
```

## I2S Mic Wiring

```text
Mic VDD -> ESP32 3V3
Mic GND -> ESP32 GND
Mic SCK -> ESP32 GPIO14
Mic WS  -> ESP32 GPIO15
Mic SD  -> ESP32 GPIO32
Mic L/R -> ESP32 GND
```

Arduino test sketch:

```text
arduino_tests/i2s_mic_level_test/i2s_mic_level_test.ino
```

## Arduino IDE Settings

Use:

```text
Board: ESP32 Dev Module
Baud: 115200
```

Upload the correct test sketch and open Serial Monitor.

When you clap or speak near the microphone, the printed level should increase.

## What This Proves

This proves the ESP32 is receiving audio.

The next step after this is choosing one of these recognition approaches:

```text
1. TinyML keyword recognition on ESP32
2. External speech recognition module
3. Push-to-talk plus controlled command recognition
4. Serial/browser recognized text as fallback
```
