# Real TinyML Model Plan

The current firmware is ready for a real model, but the model itself must be trained from examples. The switch is in [src/main.cpp](../src/main.cpp):

```cpp
#define USE_REAL_TINYML_MODEL 0
```

Keep it at `0` while testing the demo. Change it to `1` after an Edge Impulse or TensorFlow Lite Micro model is exported and linked.

## Recommended Model Scope

Train the model only for scientific calculator intent classification:

```text
add
subtract
multiply
divide
sine
cosine
tangent
sqrt
log
store_result
recall_result
clear
help
repeat
unknown
```

The model should not solve the math and should not try to understand unlimited English. It only answers:

```text
What calculator intent is present in this phrase?
```

The existing firmware then extracts numbers, confirms the expression, and calculates.

## Edge Impulse Route

1. Create a new Edge Impulse project.
2. Record short voice samples for each class, ideally 30-50 samples per class.
3. Include different speakers if possible.
4. Include an `unknown` class with non-math speech and background noise.
5. Train an audio classification model.
6. Export as an Arduino library.
7. Add the exported library to PlatformIO.
8. Implement `classifyIntentWithRealTinyML()` in `src/main.cpp`.
9. Set `USE_REAL_TINYML_MODEL` to `1`.

## Demo-Friendly Phrases To Record

Use short class phrases first:

```text
add
plus
subtract
minus
multiply
times
divide
sine
cosine
tangent
square root
log
store result
recall result
clear
help
repeat
```

Then add natural sentence variants:

```text
please add five and seven
what is five plus seven
subtract five from twelve
multiply seven by eight
divide ten by two
calculate sine of thirty
find the square root of eighty one
log of one hundred
```

## Integration Contract

The real model must return:

```cpp
IntentPrediction {
  operation: OP_SQRT,
  confidence: 0.92,
  source: "edge-impulse-tinyml"
}
```

Everything after that already exists:

```text
intent prediction
-> number extraction
-> confirmation
-> calculation
-> answer template
```

## Panel Explanation

> The ESP32 runs a constrained TinyML classifier for scientific calculator intent recognition. The AI model identifies the mathematical intent, while deterministic embedded logic extracts operands and performs the calculation for reliability.
