# Edge Impulse Final Demo Model

Use this dataset for the presentation model:

```text
data/synthetic_demo_final_strong_edge_impulse
```

It has:

```text
7 labels
100 files per label
700 WAV files total
```

## Labels

```text
add_five_seven
multiply_seven_eight
square_root_eighty_one
divide_five_zero
yes
no
unknown
```

## Expanded Strong Dataset

If you want more classes and more data per class, use:

```text
data/synthetic_demo_expanded_strong_edge_impulse
```

It has:

```text
10 labels
150 files per label
1500 WAV files total
```

Labels:

```text
add_five_seven
multiply_seven_eight
square_root_eighty_one
divide_five_zero
yes
no
store_result
recall_result
help
unknown
```

Upload:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\upload_to_edge_impulse.ps1 -DatasetDir data\synthetic_demo_expanded_strong_edge_impulse -Training -Resume -OneByOne
```

Packaged ZIP:

```text
artifacts/synthetic_demo_expanded_strong_edge_impulse_dataset.zip
```

## 16-Class Panel Dataset

If you need more mathematical coverage for panel questions, use:

```text
data/synthetic_panel_phrases_16class_edge_impulse
```

It has:

```text
16 labels
120 files per label
1920 WAV files total
```

Labels:

```text
add_five_seven
subtract_twelve_five
multiply_seven_eight
divide_ten_two
divide_five_zero
square_root_eighty_one
sine_thirty
cosine_sixty
log_one_hundred
power_two_three
percent_twenty_fifty
reciprocal_four
yes
no
help
unknown
```

Upload:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\upload_to_edge_impulse.ps1 -DatasetDir data\synthetic_panel_phrases_16class_edge_impulse -Training -Resume -OneByOne
```

Packaged ZIP:

```text
artifacts/synthetic_panel_phrases_16class_edge_impulse_dataset.zip
```

Warning: this has broader coverage but more classes, so it may train less reliably than the 7-class and 10-class sets. Use it if you need coverage; use the smaller sets if you need maximum demo reliability.

## Upload Command

Use a new clean Edge Impulse project, then run:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\upload_to_edge_impulse.ps1 -DatasetDir data\synthetic_demo_final_strong_edge_impulse -Training -Resume -OneByOne
```

## Edge Impulse Settings

```text
Input block: Time series data
Window size: 1500 ms
Window increase: 500 ms
Processing block: MFCC
Learning block: Classification
```

If 1500 ms performs poorly, try:

```text
Window size: 2000 ms
Window increase: 500 ms
```

## Demo Phrases

Use these exact phrases during live testing:

```text
add five and seven
multiply seven by eight
square root of eighty one
divide five by zero
yes
no
```

Also acceptable:

```text
what is five plus seven
seven times eight
find square root of eighty one
five divided by zero
confirm
cancel
```

## Demo Flow

```text
User: add five and seven
Device: I understood five plus seven. Do you want me to continue?
User: yes
Device: The answer is twelve.

User: multiply seven by eight
Device: I understood seven times eight. Do you want me to continue?
User: yes
Device: The answer is fifty six.

User: square root of eighty one
Device: I understood square root of eighty one. Do you want me to continue?
User: yes
Device: The answer is nine.

User: divide five by zero
Device: I understood five divided by zero. Do you want me to continue?
User: yes
Device: Error. Division by zero is undefined.
```

## Important

This is not a general English speech model. It is a constrained offline presentation command model.

Panel wording:

> The embedded voice model uses a constrained offline command vocabulary for reliable demonstration on standard ESP32 hardware. The broader parser supports more mathematical phrasing, while the speech model focuses on a reliable live prototype flow.
