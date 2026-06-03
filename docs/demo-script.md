# Panel Demo Script

Use the Serial Monitor as the recognized speech input for the first prototype. Later, the same phrases can come from a microphone/speech input layer.

## Opening Explanation

This prototype uses a standard ESP32, so the language layer is implemented as lightweight rule-based NLP. The pipeline receives a full English-like phrase, detects the mathematical intent, extracts the operands, confirms the interpreted expression, calculates dynamically, and returns the result using response templates.

## Demo Flow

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

## Strong Panel Phrases

- "The answers are not hardcoded. The grammar is controlled, but the arithmetic is dynamic."
- "The confirmation stage is an accessibility safeguard for visually impaired users."
- "Serial input is standing in for recognized speech. The parser does not care where the phrase comes from."
- "A TinyML approach was investigated, but rule-based NLP was selected for the working standard ESP32 prototype because it is more reliable for a live assistive demo."
- "The response templates make the device feel conversational while remaining light enough for a standard ESP32."

## Correction Demo

```text
please add five and seven
no
please add five and seven
yes
```

This shows that the system confirms before calculating and lets the user reject an incorrect interpretation.

## Supported Natural Questions

```text
what is five plus seven
can you multiply seven by eight
please divide ten by two
subtract five from twelve
calculate sine of thirty degrees
what is cosine of sixty
find the square root of eighty one
log of one hundred
```
