# ESP32 Offline Voice Calculator Prototype

Prototype firmware for a standard ESP32 that demonstrates an offline voice-style scientific calculator for visually impaired users.

The current implementation uses Serial input as the "recognized speech" layer and a deterministic rule-based NLP parser. This is the reliable demo path for a standard ESP32: it extracts calculator intent and operands from English-like math phrases, confirms the interpretation, calculates dynamically, and responds with varied templates.

## What It Demonstrates

- Natural English-like math phrases
- Lightweight embedded NLP through rule-based intent and operand extraction
- Confirmation before execution
- Dynamic result calculation, not hardcoded answers
- Randomized response templates
- Help, repeat, clear, store result, and recall result
- Errors for division by zero, invalid square root, and invalid logarithm

## Build

Open this folder in PlatformIO and upload to an ESP32 dev board.

```powershell
pio run -t upload
pio device monitor -b 115200
```

If PlatformIO is not installed, install it in VS Code using the PlatformIO extension.

## Serial Demo

In the Serial Monitor, type a phrase and press Enter:

```text
please add five and seven
yes
multiply seven by eight
yes
find the square root of eighty one
yes
store result
recall result
divide five by zero
yes
help
```

For each full math phrase, the monitor also prints an `NLP intent:` debug line showing the detected calculator intent before confirmation.

## Supported Math

- Addition: `add five and seven`, `what is five plus seven`
- Subtraction: `subtract five from twelve`, `twelve minus five`
- Multiplication: `multiply seven by eight`, `seven times eight`
- Division: `divide ten by two`, `ten over two`
- Scientific: `sine of thirty`, `cosine of sixty`, `square root of eighty one`, `log of one hundred`
- Extra operations: `two to the power of three`, `twenty percent of fifty`, `reciprocal of four`, `absolute value of negative five`

Numbers are supported as digits or English words from zero to nine hundred ninety nine.

The parser is designed to tolerate common filler language such as `can you`, `please`, `calculate`, `find`, `what is`, and `for me`. It is not a general chatbot; it handles English statements that contain supported calculator operations and numeric operands.

## Prototype Framing

This is an offline rule-based NLP scientific calculator for a standard ESP32. It accepts natural English-like mathematical commands within a supported scientific vocabulary, extracts the operation and operands, asks for confirmation, calculates dynamically, and responds using dynamic speech templates.

Serial I/O is deliberately isolated so it can later be replaced by microphone input and audio clip playback.

## NLP Layer

The key intent function is:

```cpp
NlpIntent detectScientificIntent(String phrase);
```

It uses keyword and phrase rules to detect calculator intent:

```text
full English-like phrase
-> normalize text
-> detect operation keywords
-> extract number words/digits
-> confirm interpreted expression
-> calculate
```

Panel-safe explanation:

> The prototype uses lightweight embedded NLP through rule-based scientific intent extraction. This was selected for the standard ESP32 because it is offline, deterministic, memory-efficient, and reliable for assistive use.

See [docs/tinyml-model-plan.md](docs/tinyml-model-plan.md) for the optional TinyML experiment/future enhancement.

To generate synthetic voice datasets for the optional TinyML experiment, see [docs/dataset-generation.md](docs/dataset-generation.md).

For ESP32-adaptable speech output using generated WAV clips, see [docs/audio-clips.md](docs/audio-clips.md).

If you have no amplifier and need laptop audio output while still running the logic on ESP32, see [docs/esp32-laptop-output-demo.md](docs/esp32-laptop-output-demo.md).

For microphone wiring and Arduino mic tests, see [docs/esp32-microphone-input.md](docs/esp32-microphone-input.md).

For the Arduino IDE calculator sketch with microphone activity detection, see [docs/arduino-actual-calculator.md](docs/arduino-actual-calculator.md).

For the final Edge Impulse presentation model dataset and demo flow, see [docs/edge-impulse-final-demo-model.md](docs/edge-impulse-final-demo-model.md).
