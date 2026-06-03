Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

$outputDir = Join-Path (Get-Location) "outputs\voice-calculator-viva"
New-Item -ItemType Directory -Force -Path $outputDir | Out-Null
$outputPath = Join-Path $outputDir "offline-voice-scientific-calculator-viva.pptx"

$ppLayoutBlank = 12
$msoTrue = -1
$msoFalse = 0
$msoTextOrientationHorizontal = 1

$ppt = New-Object -ComObject PowerPoint.Application
$ppt.Visible = $msoTrue
$presentation = $ppt.Presentations.Add()
$presentation.PageSetup.SlideWidth = 1280
$presentation.PageSetup.SlideHeight = 720

$colors = @{
    Ink = 0x1E1A16
    Paper = 0xF7F3EA
    Muted = 0x6C6257
    Line = 0xD9CDBD
    Blue = 0xB96A1B
    Teal = 0x7E8F25
    Green = 0x4F8A49
    Red = 0x3F3CA8
    Gold = 0x2AA7D8
    White = 0xFFFFFF
    Dark = 0x26211C
}

function Add-BlankSlide {
    param([string]$Kicker, [string]$Title)
    $slide = $presentation.Slides.Add($presentation.Slides.Count + 1, $ppLayoutBlank)
    $slide.Background.Fill.ForeColor.RGB = $colors.Paper
    Add-Text $slide 58 34 360 26 $Kicker 11 $colors.Muted $true | Out-Null
    Add-Line $slide 58 66 1164 66 $colors.Line 1.2 | Out-Null
    Add-Text $slide 58 84 880 78 $Title 30 $colors.Ink $true | Out-Null
    Add-Footer $slide
    return $slide
}

function Add-Text {
    param(
        $Slide, [double]$X, [double]$Y, [double]$W, [double]$H,
        [string]$Text, [int]$Size, [int]$Color, [bool]$Bold = $false,
        [string]$Font = "Aptos"
    )
    $shape = $Slide.Shapes.AddTextbox($msoTextOrientationHorizontal, $X, $Y, $W, $H)
    $shape.TextFrame.MarginLeft = 0
    $shape.TextFrame.MarginRight = 0
    $shape.TextFrame.MarginTop = 0
    $shape.TextFrame.MarginBottom = 0
    $shape.TextFrame.WordWrap = $msoTrue
    $range = $shape.TextFrame.TextRange
    $range.Text = $Text
    $range.Font.Name = $Font
    $range.Font.Size = $Size
    $range.Font.Color.RGB = $Color
    $range.Font.Bold = if ($Bold) { $msoTrue } else { $msoFalse }
    return $shape
}

function Add-Line {
    param($Slide, [double]$X1, [double]$Y1, [double]$X2, [double]$Y2, [int]$Color, [double]$Weight = 1)
    $shape = $Slide.Shapes.AddLine($X1, $Y1, $X2, $Y2)
    $shape.Line.ForeColor.RGB = $Color
    $shape.Line.Weight = $Weight
    return $shape
}

function Add-Rect {
    param($Slide, [double]$X, [double]$Y, [double]$W, [double]$H, [int]$Fill, [int]$Line = -1)
    $shape = $Slide.Shapes.AddShape(1, $X, $Y, $W, $H)
    $shape.Fill.ForeColor.RGB = $Fill
    if ($Line -ge 0) {
        $shape.Line.Visible = $msoTrue
        $shape.Line.ForeColor.RGB = $Line
    } else {
        $shape.Line.Visible = $msoFalse
    }
    return $shape
}

function Add-Bullets {
    param($Slide, [double]$X, [double]$Y, [double]$W, [double]$H, [string[]]$Items, [int]$Size = 20)
    $text = ($Items | ForEach-Object { "• $_" }) -join "`r"
    $shape = Add-Text $Slide $X $Y $W $H $text $Size $colors.Ink $false
    $shape.TextFrame.TextRange.ParagraphFormat.SpaceAfter = 8
    return $shape
}

function Add-Numbered {
    param($Slide, [double]$X, [double]$Y, [double]$W, [double]$H, [string[]]$Items, [int]$Size = 22)
    $lines = for ($i = 0; $i -lt $Items.Count; $i++) { "$($i + 1). $($Items[$i])" }
    $shape = Add-Text $Slide $X $Y $W $H ($lines -join "`r") $Size $colors.Ink $false
    $shape.TextFrame.TextRange.ParagraphFormat.SpaceAfter = 12
    return $shape
}

function Add-Table {
    param($Slide, [double]$X, [double]$Y, [double]$W, [double]$H, [object[]]$Rows, [int[]]$ColWidths)
    $rowCount = $Rows.Count
    $colCount = $Rows[0].Count
    $tableShape = $Slide.Shapes.AddTable($rowCount, $colCount, $X, $Y, $W, $H)
    $table = $tableShape.Table
    for ($c = 1; $c -le $colCount; $c++) {
        if ($ColWidths.Count -ge $c) { $table.Columns.Item($c).Width = $ColWidths[$c - 1] }
    }
    for ($r = 1; $r -le $rowCount; $r++) {
        for ($c = 1; $c -le $colCount; $c++) {
            $cell = $table.Cell($r, $c).Shape
            $cell.TextFrame.TextRange.Text = [string]$Rows[$r - 1][$c - 1]
            $cell.TextFrame.MarginLeft = 8
            $cell.TextFrame.MarginRight = 8
            $cell.TextFrame.MarginTop = 6
            $cell.TextFrame.MarginBottom = 6
            $cell.TextFrame.TextRange.Font.Name = "Aptos"
            $cell.TextFrame.TextRange.Font.Size = if ($r -eq 1) { 13 } else { 12 }
            $cell.TextFrame.TextRange.Font.Bold = if ($r -eq 1) { $msoTrue } else { $msoFalse }
            $cell.TextFrame.TextRange.Font.Color.RGB = if ($r -eq 1) { $colors.White } else { $colors.Ink }
            $cell.Fill.ForeColor.RGB = if ($r -eq 1) { $colors.Dark } elseif ($r % 2 -eq 0) { 0xFFFCF7 } else { $colors.Paper }
            $cell.Line.ForeColor.RGB = $colors.Line
        }
    }
    return $tableShape
}

function Add-Footer {
    param($Slide)
    $n = $Slide.SlideIndex
    Add-Text $Slide 58 682 520 18 "Offline Voice-Driven Scientific Calculator | ESP32 Prototype" 9 $colors.Muted $false | Out-Null
    Add-Text $Slide 1190 682 40 18 ([string]$n) 9 $colors.Muted $false | Out-Null
}

function Add-Callout {
    param($Slide, [double]$X, [double]$Y, [double]$W, [double]$H, [string]$Title, [string]$Body, [int]$Accent)
    Add-Rect $Slide $X $Y $W $H 0xFFFCF7 $colors.Line | Out-Null
    Add-Rect $Slide $X $Y 7 $H $Accent -1 | Out-Null
    Add-Text $Slide ($X + 18) ($Y + 14) ($W - 30) 26 $Title 15 $Accent $true | Out-Null
    Add-Text $Slide ($X + 18) ($Y + 44) ($W - 32) ($H - 54) $Body 17 $colors.Ink $false | Out-Null
}

# Slide 1
$slide = $presentation.Slides.Add(1, $ppLayoutBlank)
$slide.Background.Fill.ForeColor.RGB = $colors.Dark
Add-Text $slide 70 72 940 54 "OFFLINE VOICE-DRIVEN SCIENTIFIC CALCULATOR" 16 $colors.Gold $true | Out-Null
Add-Text $slide 70 135 980 150 "Accessible scientific computation for visually impaired STEM learners using ESP32" 42 $colors.White $true "Georgia" | Out-Null
Add-Text $slide 72 330 680 150 "Ellen T. Tarenyika`rReg Number: R223702M`rProgram: Hardware Engineering`rSupervisor: Ms Muchanza" 22 $colors.White $false | Out-Null
Add-Rect $slide 840 360 300 140 $colors.Gold -1 | Out-Null
Add-Text $slide 868 390 250 66 "VOICE IN`rVOICE OUT" 27 $colors.Dark $true | Out-Null
Add-Text $slide 868 462 250 36 "Offline prototype workflow" 15 $colors.Dark $false | Out-Null

# Slide 2
$slide = Add-BlankSlide "BACKGROUND AND PROBLEM" "Visual-first calculators block independent STEM computation."
Add-Callout $slide 70 195 500 280 "Background" "Scientific calculators rely on visual displays, small buttons, and silent state changes. For visually impaired learners, this creates dependence on sighted assistance or limited talking calculators." $colors.Blue
Add-Callout $slide 625 195 500 280 "Problem Statement" "Current tools do not provide a low-cost, portable, offline, voice-first scientific calculator that can understand spoken mathematical instructions and return contextual audio feedback." $colors.Red
Add-Text $slide 70 530 1040 55 "The gap is not basic arithmetic; it is accessible, independent, university-level scientific computation." 24 $colors.Ink $true "Georgia" | Out-Null

# Slide 3
$slide = Add-BlankSlide "LITERATURE REVIEW" "Existing work proves pieces of the solution, but not the full embedded calculator."
$rows = @(
    @("Author(s)", "Work / Approach", "Contribution", "Limitation"),
    @("Izotov & Velichko (2025)", "LogNNet speech commands", "Tiny RAM voice recognition", "Small fixed vocabulary"),
    @("Barovic & Moin (2025)", "TinyML keyword spotting", "23-command embedded model", "Keyword spotting, not math parsing"),
    @("Hyeon et al. (2025)", "MathSpeech", "Spoken math to formula", "Not microcontroller-based"),
    @("Ge et al. (2025)", "Phoenix workspace", "Context-aware math voice UI", "Cloud/web dependent"),
    @("Mejia et al. (2021)", "CASVI", "Accessible algebra system", "Desktop and keyboard-bound")
)
Add-Table $slide 52 180 1170 330 $rows @(210, 260, 300, 400) | Out-Null
Add-Text $slide 70 552 1060 54 "Key point: the literature supports voice access and embedded speech, but leaves a gap for a portable offline scientific calculator." 23 $colors.Ink $true | Out-Null

# Slide 4
$slide = Add-BlankSlide "RESEARCH GAP" "No current option combines offline voice interaction, scientific computation, and low-cost portability."
Add-Numbered $slide 95 190 1020 210 @(
    "Cloud-based math voice tools are powerful but fail when internet, privacy, or cost is a constraint.",
    "Embedded speech systems are efficient but usually recognize isolated commands, not mathematical sentence structure.",
    "Desktop accessibility tools support advanced math but are not portable or intuitive for quick classroom use."
) 25 | Out-Null
Add-Callout $slide 115 465 970 105 "Gap Statement" "There is no lightweight, low-cost, voice-only scientific calculator prototype that can extract mathematical intent from English-like speech, confirm the interpreted expression, and deliver spoken answers offline." $colors.Teal

# Slide 5
$slide = Add-BlankSlide "AIM" "Build a self-contained voice-first scientific calculator for accessible STEM learning."
Add-Text $slide 112 205 1000 185 "To design, develop, and validate an offline voice-operated scientific calculator prototype using ESP32 that supports accurate mathematical computation and intuitive audio feedback without relying on visual interfaces or internet connectivity." 32 $colors.Ink $true "Georgia" | Out-Null
Add-Callout $slide 165 470 260 105 "Access" "Voice-first interaction for visually impaired users." $colors.Blue
Add-Callout $slide 510 470 260 105 "Reliability" "Offline flow with deterministic calculator logic." $colors.Green
Add-Callout $slide 855 470 260 105 "Affordability" "Low-cost embedded prototype path." $colors.Gold

# Slide 6
$slide = Add-BlankSlide "OBJECTIVES" "The work turns spoken math into a confirmed executable calculation."
Add-Callout $slide 85 200 335 165 "Objective 1" "Implement a voice-input workflow for spoken mathematical instructions." $colors.Blue
Add-Callout $slide 470 200 335 165 "Objective 2" "Develop audio feedback for confirmations, answers, errors, and follow-up prompts." $colors.Green
Add-Callout $slide 855 200 335 165 "Objective 3" "Create an NLP-style parser that extracts operation, operands, and user intent from English-like phrases." $colors.Gold
Add-Text $slide 120 450 990 70 "The prototype focuses on the complete interaction loop: ask, understand, confirm, calculate, answer, and continue." 28 $colors.Ink $true "Georgia" | Out-Null

# Slide 7
$slide = Add-BlankSlide "OBJECTIVES CONTINUED" "The prototype must be demonstrable, testable, and extensible."
Add-Callout $slide 170 215 390 180 "Objective 4" "Integrate ESP32, microphone pathway, serial bridge, and browser voice terminal into a functional live prototype." $colors.Blue
Add-Callout $slide 705 215 390 180 "Objective 5" "Evaluate supported operations, recognition robustness, confirmation flow, error handling, and response reliability." $colors.Green
Add-Text $slide 160 485 930 58 "Design priority: a reliable viva-ready assistive workflow over a weak or unstable AI claim." 28 $colors.Ink $true "Georgia" | Out-Null

# Slide 8
$slide = Add-BlankSlide "METHODOLOGY" "The project uses artifact construction plus iterative validation."
Add-Callout $slide 90 205 320 165 "Constructive Research" "Builds a working assistive technology artifact and validates that the design solves the stated accessibility problem." $colors.Blue
Add-Callout $slide 480 205 320 165 "Iterative Prototyping" "Hardware, parser, and voice-interface behavior are refined through repeated testing and demonstration feedback." $colors.Green
Add-Callout $slide 870 205 320 165 "Experimental Testing" "Supported phrases, edge cases, operations, and dialogue states are tested with measurable pass/fail outcomes." $colors.Gold
Add-Text $slide 95 485 1040 68 "Justification: the project requires both a built engineering artifact and evidence that the voice-calculator workflow performs reliably." 26 $colors.Ink $true | Out-Null

# Slide 9
$slide = Add-BlankSlide "METHODOLOGICAL MAPPING" "Each objective maps to a concrete build output."
$rows = @(
    @("Objective", "Method Used", "Output"),
    @("Voice input workflow", "Prototype integration", "Browser speech recognition and ESP32 serial bridge"),
    @("Audio feedback", "Iterative dialogue design", "Natural confirmation and answer templates"),
    @("Parser/NLP layer", "Constructive algorithm design", "Rule-based mathematical intent engine"),
    @("Hardware prototype", "Embedded prototyping", "ESP32, microphone path, USB bridge"),
    @("Evaluation", "Scenario testing", "Supported phrase and edge-case results")
)
Add-Table $slide 90 190 1100 360 $rows @(330, 320, 450) | Out-Null

# Slide 10
$slide = Add-BlankSlide "SYSTEM PROTOTYPE" "A practical hybrid demo keeps the assistive loop reliable."
Add-Rect $slide 90 210 235 100 0xFFFCF7 $colors.Line | Out-Null
Add-Text $slide 115 240 185 42 "PC Voice Terminal" 22 $colors.Blue $true | Out-Null
Add-Rect $slide 395 210 235 100 0xFFFCF7 $colors.Line | Out-Null
Add-Text $slide 420 240 185 42 "ESP32 Calculator Engine" 22 $colors.Green $true | Out-Null
Add-Rect $slide 700 210 235 100 0xFFFCF7 $colors.Line | Out-Null
Add-Text $slide 725 240 185 42 "Parser + Math Logic" 22 $colors.Gold $true | Out-Null
Add-Rect $slide 1005 210 185 100 0xFFFCF7 $colors.Line | Out-Null
Add-Text $slide 1030 240 130 42 "Spoken Answer" 22 $colors.Red $true | Out-Null
Add-Line $slide 325 260 395 260 $colors.Muted 2 | Out-Null
Add-Line $slide 630 260 700 260 $colors.Muted 2 | Out-Null
Add-Line $slide 935 260 1005 260 $colors.Muted 2 | Out-Null
Add-Bullets $slide 130 390 970 125 @(
    "PC handles speech recognition and speech output for dependable live interaction.",
    "ESP32 receives cleaned recognized text and returns calculator responses over USB serial.",
    "The architecture preserves the embedded calculator workflow while avoiding unstable on-device speech-to-text."
) 21 | Out-Null

# Slide 11
$slide = Add-BlankSlide "SUPPORTED CALCULATOR BEHAVIOUR" "The prototype handles core scientific operations and dialogue commands."
$rows = @(
    @("Category", "Examples", "Prototype Handling"),
    @("Arithmetic", "5 + 7, 12 - 5, 7 x 8, 5 / 0", "Parses operation, operands, and errors"),
    @("Scientific", "sqrt(81), sin(30), cos(60), tan(45), log(100)", "Maps spoken and symbolic forms"),
    @("Advanced", "2^3, 20% of 50, reciprocal, absolute value", "Normalizes symbols and English phrases"),
    @("Memory", "store result, recall result", "Handles common ASR misreads"),
    @("Dialogue", "yes, no, repeat, help, wait", "Maintains conversational state")
)
Add-Table $slide 70 180 1140 360 $rows @(220, 390, 530) | Out-Null
Add-Text $slide 95 570 980 48 "Main finding: rule-based mathematical NLP is more reliable than a weak synthetic TinyML model for the live prototype." 24 $colors.Ink $true | Out-Null

# Slide 12
$slide = Add-BlankSlide "ROBUSTNESS REFINEMENTS" "The viva prototype was hardened around real speech-recognition mistakes."
Add-Callout $slide 80 195 340 160 "Misheard Words" "store result -> stories out; recall result -> record/rico result; square root -> square route." $colors.Blue
Add-Callout $slide 470 195 340 160 "Symbolic Math" "Supports 5+7, 7*8, 5/0, 2^3, sqrt(81), 20% of 50, and trig notation." $colors.Green
Add-Callout $slide 860 195 340 160 "Dialogue Stability" "Speech queue prevents the answer from being interrupted by follow-up prompts." $colors.Gold
Add-Text $slide 115 455 960 80 "The system now repairs common recognition errors before parsing or sending phrases to the ESP32." 30 $colors.Ink $true "Georgia" | Out-Null

# Slide 13
$slide = Add-BlankSlide "PROTOTYPE DEMONSTRATION" "The live demo proves the full assistive interaction loop."
Add-Numbered $slide 110 185 980 340 @(
    "Open the voice demo and connect the ESP32 over USB.",
    "Ask: 'what is five plus seven' or 'twenty percent of fifty'.",
    "System confirms the interpreted expression.",
    "Say 'yes' to calculate.",
    "System speaks the answer and asks for the next question.",
    "Demonstrate store result, recall result, square root, divide by zero, and help."
) 23 | Out-Null
Add-Callout $slide 165 560 880 60 "Demo focus" "No typing is required during the presentation; the PC is the voice terminal and the ESP32 is the connected calculator engine." $colors.Teal

# Slide 14
$slide = Add-BlankSlide "CONCLUSION" "The project delivers a working accessibility-focused calculator prototype."
Add-Bullets $slide 110 190 980 260 @(
    "A voice-first calculator workflow for visually impaired STEM learners.",
    "A mathematical parser that extracts operations and operands from English-like speech.",
    "A confirmation-based dialogue that reduces wrong calculations.",
    "A functional ESP32-connected live prototype with robust PC voice input/output.",
    "A practical foundation for future TinyML or ESP-SR based on-device speech recognition."
) 24 | Out-Null
Add-Text $slide 145 535 960 75 "Closing line: this prototype moves scientific calculation from a visual, button-driven task to an accessible spoken interaction." 30 $colors.Ink $true "Georgia" | Out-Null

if (Test-Path $outputPath) { Remove-Item $outputPath -Force }
$presentation.SaveAs($outputPath)
$slideCount = $presentation.Slides.Count
$presentation.Close()
$ppt.Quit()
[System.Runtime.InteropServices.Marshal]::ReleaseComObject($presentation) | Out-Null
[System.Runtime.InteropServices.Marshal]::ReleaseComObject($ppt) | Out-Null

Write-Host "Created: $outputPath"
Write-Host "Slides: $slideCount"
