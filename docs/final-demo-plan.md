# Final Demo Plan

## Prototype Identity

Offline voice-style scientific calculator for visually impaired users using a standard ESP32 and lightweight rule-based NLP.

The demo uses Serial input as the recognized speech layer. This keeps the prototype reliable while proving the core assistive workflow:

```text
English-like math question
-> embedded NLP parser
-> confirmation
-> dynamic calculation
-> spoken-style response template
```

## Main Demo

Type each line in the Serial Monitor.

```text
can you please add five and seven for me
yes
could you multiply seven by eight
yes
find the square root of eighty one
yes
store result
recall result
please divide five by zero
yes
help
```

## Extra Lecturer-Style Tests

```text
what would be the result if you subtract five from twelve
yes
could you calculate two to the power of three
yes
what is twenty percent of fifty
yes
please find the reciprocal of four
yes
give me the absolute value of negative five
yes
```

## Stress-Test Phrase Bank

Before the presentation, run:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\test_panel_phrases.ps1
```

The phrase list is in:

```text
test_phrases/panel_phrases.txt
```

Use it to rehearse likely panel questions and identify unsupported phrasing early.

For interruption and awkward conversation testing, run:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\test_conversation_edges.ps1
```

## What To Point Out

- It accepts natural English-like phrases, not only rigid commands.
- It strips filler words such as `please`, `can you`, `for me`, and `what is`.
- It extracts the mathematical operation and operands.
- It confirms before execution for accessibility.
- It calculates dynamically; answers are not hardcoded.
- It handles errors such as division by zero.
- It supports memory storage and recall.
- It supports several scientific calculator operations beyond the core four.

## Panel Explanation

> The initial design targeted ESP32-S3 for heavier speech recognition. Due to standard ESP32 hardware constraints, the final prototype uses a lightweight embedded NLP parser. It extracts scientific calculator intent and operands from English-like commands, confirms the interpretation, and performs the calculation fully offline.

## If Asked About AI

> TinyML was investigated, but the synthetic-only model was not reliable enough for assistive use on the standard ESP32. For the working prototype, deterministic rule-based NLP was selected because reliability is more important than using a weak model. The architecture still allows a trained speech model to be added later.

## Strong Closing Line

> The prototype proves the core accessibility interaction: a visually impaired user can ask a mathematical question, hear what the device understood, confirm it, and receive the answer without relying on a visual display or internet access.
