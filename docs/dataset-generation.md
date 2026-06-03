# Synthetic Dataset Generation

This project can start with synthetic voice data before real recordings are available.

Run from the project root:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\generate_synthetic_dataset.ps1
```

For Edge Impulse keyword spotting, the better dataset is keyword-only:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\generate_synthetic_dataset.ps1 -OutputDir data\synthetic_keywords_edge_impulse -KeywordOnly -RepeatsPerPhrase 3
```

For a fast first model, use only the core demo classes:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\generate_synthetic_dataset.ps1 -OutputDir data\synthetic_core_edge_impulse -CoreOnly -RepeatsPerPhrase 3
```

For the highest-probability synthetic-only presentation model, generate exact demo phrase classes:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\generate_synthetic_dataset.ps1 -OutputDir data\synthetic_demo_phrases_edge_impulse -DemoPhrasesOnly -RepeatsPerPhrase 4
```

This creates labels:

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

The script creates:

```text
data/synthetic_edge_impulse/<label>/*.wav
data/synthetic_edge_impulse/manifest.csv
```

The `.wav` files are 16 kHz, 16-bit, mono, which is suitable for Edge Impulse audio classification.

## Labels

The generator creates folders for:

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
yes
no
help
clear
repeat
store_result
recall_result
unknown
```

## Edge Impulse Use

1. Open your Edge Impulse project.
2. Go to Data acquisition.
3. Upload the `.wav` files from each label folder.
4. Make sure each upload uses the folder name as the label.
5. Train an audio classification model.
6. Export the trained model as an Arduino library.
7. Add the library to this PlatformIO project.
8. Implement `classifyIntentWithRealTinyML()` in `src/main.cpp`.

## CLI Upload Option

Install the Edge Impulse CLI:

```powershell
npm install -g edge-impulse-cli
```

Log in and select your project when prompted:

```powershell
edge-impulse-uploader --clean
```

Then upload this generated dataset label-by-label:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\upload_to_edge_impulse.ps1 -Training
```

For the fast core dataset:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\upload_to_edge_impulse.ps1 -DatasetDir data\synthetic_core_edge_impulse -Training
```

If your Edge Impulse CLI has trouble with batch uploads, add `-OneByOne`.

For a long overnight upload, use the full keyword dataset with resume logging:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\upload_to_edge_impulse.ps1 -DatasetDir data\synthetic_keywords_edge_impulse -Training -Resume -OneByOne
```

If the upload stops, run the same command again. Files already recorded in `uploaded_training.log` will be skipped.

For the synthetic-only presentation model, upload:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\upload_to_edge_impulse.ps1 -DatasetDir data\synthetic_demo_phrases_edge_impulse -Training -Resume -OneByOne
```

If you want to reserve a separate test set, generate another dataset or copy part of the WAV files into another folder and upload it with `-Testing`.

## Important

Synthetic data is enough to start, but add some real samples before the panel demo. Record at least 10-20 clips per important class using the voice and microphone that will be used during demonstration.

If your model has a poor F1 score with full sentence phrases, use the keyword-only dataset. A 1000 ms audio window works much better for short words like `add`, `divide`, `sine`, `square root`, `yes`, and `no` than for long phrases.
