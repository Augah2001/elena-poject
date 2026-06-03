/*
  ESP32 Voice Calculator - Arduino IDE sketch

  Viva demo path:
  - The PC web page handles speech recognition and spoken output.
  - The recognized phrase is sent to ESP32 through USB Serial.
  - ESP32 runs the calculator parser and sends responses back to the web page.
  - Do not use Arduino Serial Monitor during the voice demo.

  Default microphone type: analog mic module with pins VCC, GND, OUT.

  Analog mic wiring:
    Mic VCC -> ESP32 3V3
    Mic GND -> ESP32 GND
    Mic OUT -> ESP32 GPIO34

  Optional push-to-talk button:
    Button one side -> ESP32 GPIO27
    Button other side -> GND

  Upload/debug settings:
    Baud: 115200
*/

#include <Arduino.h>
#include <math.h>
#include <vector>

const int MIC_PIN = 34;
const int BUTTON_PIN = 27;
const bool PC_VOICE_TERMINAL_MODE = true;
const bool USE_PUSH_TO_TALK = false;
const int VOICE_LEVEL_THRESHOLD = 120;

enum OperationType {
  OP_NONE,
  OP_ADD,
  OP_SUBTRACT,
  OP_MULTIPLY,
  OP_DIVIDE,
  OP_SINE,
  OP_COSINE,
  OP_TANGENT,
  OP_SQRT,
  OP_LOG,
  OP_POWER,
  OP_PERCENT,
  OP_RECIPROCAL,
  OP_ABSOLUTE,
  OP_STORE_RESULT,
  OP_RECALL_RESULT,
  OP_CLEAR,
  OP_HELP,
  OP_REPEAT
};

enum SystemState {
  STATE_READY,
  STATE_WAITING_PHRASE,
  STATE_WAITING_CONFIRMATION
};

struct NlpIntent {
  OperationType operation = OP_NONE;
  float confidence = 0.0f;
};

struct ParsedCommand {
  bool valid = false;
  OperationType operation = OP_NONE;
  double number1 = 0;
  double number2 = 0;
  String formattedExpression;
};

SystemState state = STATE_READY;
ParsedCommand pendingCommand;
String lastResponse = "";
double lastResult = 0;
double memoryValue = 0;
bool hasLastResult = false;
bool hasMemoryValue = false;
unsigned long lastVoicePromptMs = 0;

String normalizeText(String input);
std::vector<String> tokenize(String input);
bool containsToken(const std::vector<String> &tokens, const String &target);
bool containsAny(const std::vector<String> &tokens, const char *words[], int count);
NlpIntent detectIntent(const std::vector<String> &tokens);
std::vector<double> extractNumbers(const std::vector<String> &tokens);
int consumeNumberWords(const std::vector<String> &tokens, int start, double &value);
ParsedCommand parseCommand(String phrase);
double executeCommand(const ParsedCommand &cmd, bool &error, String &errorMessage);
String numberToWords(double value);
String formatExpression(const ParsedCommand &cmd);
String operationWord(OperationType op);
String operationName(OperationType op);
bool isYesIntent(String phrase);
bool isNoIntent(String phrase);
bool isRepeatIntent(String phrase);
bool isPauseIntent(String phrase);
bool isFillerOnly(String phrase);
bool hasMathSignal(String phrase);
void handlePhrase(String phrase);
void speak(String text);
void speakHelp();
int readMicLevel();

void setup() {
  Serial.begin(115200);
  delay(500);

  analogReadResolution(12);
  pinMode(MIC_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  speak("Offline calculator ready.");
  if (PC_VOICE_TERMINAL_MODE) {
    speak("PC voice terminal mode ready.");
  } else {
    speak("Microphone activity mode is active.");
  }
}

void loop() {
  if (Serial.available()) {
    String phrase = Serial.readStringUntil('\n');
    phrase.trim();
    if (phrase.length() > 0) {
      handlePhrase(phrase);
    }
  }

  if (PC_VOICE_TERMINAL_MODE) {
    return;
  }

  bool shouldListen = true;
  if (USE_PUSH_TO_TALK) {
    shouldListen = digitalRead(BUTTON_PIN) == LOW;
  }

  if (state == STATE_READY && shouldListen) {
    int level = readMicLevel();
    if (level > VOICE_LEVEL_THRESHOLD && millis() - lastVoicePromptMs > 1500) {
      lastVoicePromptMs = millis();
      state = STATE_WAITING_PHRASE;
      Serial.print("Mic level=");
      Serial.println(level);
      speak("Voice activity detected.");
    }
  }
}

int readMicLevel() {
  const int samples = 160;
  int minValue = 4095;
  int maxValue = 0;

  for (int i = 0; i < samples; i++) {
    int value = analogRead(MIC_PIN);
    if (value < minValue) minValue = value;
    if (value > maxValue) maxValue = value;
    delayMicroseconds(250);
  }

  return maxValue - minValue;
}

void handlePhrase(String phrase) {
  if (isFillerOnly(phrase)) {
    speak("I am listening. Please ask a mathematical question.");
    state = STATE_READY;
    return;
  }

  if (state == STATE_WAITING_CONFIRMATION) {
    if (isPauseIntent(phrase)) {
      speak("Okay. I will wait. Say yes to calculate, no to cancel, or repeat.");
      return;
    }

    if (isYesIntent(phrase)) {
      bool error = false;
      String errorMessage;
      double result = executeCommand(pendingCommand, error, errorMessage);

      if (error) {
        speak("Error. " + errorMessage);
      } else {
        lastResult = result;
        hasLastResult = true;
        speak("The answer is " + numberToWords(result) + ".");
        speak("Do you have another question?");
      }

      pendingCommand = ParsedCommand();
      state = STATE_READY;
      return;
    }

    if (isNoIntent(phrase)) {
      pendingCommand = ParsedCommand();
      state = STATE_READY;
      speak("Cancelled. Please repeat the command.");
      return;
    }

    if (isRepeatIntent(phrase)) {
      speak("I understood " + pendingCommand.formattedExpression + ". Do you want me to continue?");
      return;
    }

    if (hasMathSignal(phrase)) {
      pendingCommand = ParsedCommand();
      state = STATE_READY;
      speak("I heard a new question before confirmation. Please repeat the new question clearly.");
      return;
    }

    speak("I am waiting for confirmation. Please say yes to calculate, no to cancel, or repeat.");
    return;
  }

  if (isPauseIntent(phrase)) {
    speak("Okay. I will wait.");
    state = STATE_READY;
    return;
  }

  if (isYesIntent(phrase)) {
    speak("Please ask your next math question.");
    state = STATE_READY;
    return;
  }

  if (isNoIntent(phrase)) {
    speak("Okay. I am ready when you are.");
    state = STATE_READY;
    return;
  }

  ParsedCommand cmd = parseCommand(phrase);
  Serial.print("NLP intent: ");
  Serial.println(operationName(cmd.operation));

  if (!cmd.valid) {
    if (hasMathSignal(phrase)) {
      speak("I found mathematical words, but not enough information. Please repeat with the operation and numbers.");
    } else {
      speak("Command not recognized. Say help to hear supported commands.");
    }
    state = STATE_READY;
    return;
  }

  switch (cmd.operation) {
    case OP_HELP:
      speakHelp();
      state = STATE_READY;
      return;
    case OP_CLEAR:
      pendingCommand = ParsedCommand();
      state = STATE_READY;
      speak("Cleared. I am ready for a new question.");
      return;
    case OP_REPEAT:
      speak(lastResponse.length() > 0 ? lastResponse : "There is nothing to repeat yet.");
      state = STATE_READY;
      return;
    case OP_STORE_RESULT:
      if (hasLastResult) {
        memoryValue = lastResult;
        hasMemoryValue = true;
        speak("Result stored.");
      } else {
        speak("No result is available to store.");
      }
      state = STATE_READY;
      return;
    case OP_RECALL_RESULT:
      if (hasMemoryValue) {
        speak("Stored result is " + numberToWords(memoryValue) + ".");
      } else {
        speak("No result is stored.");
      }
      state = STATE_READY;
      return;
    default:
      pendingCommand = cmd;
      state = STATE_WAITING_CONFIRMATION;
      speak("I understood " + cmd.formattedExpression + ". Do you want me to continue?");
      return;
  }
}

String normalizeText(String input) {
  input.toLowerCase();
  input.replace("?", " ");
  input.replace(".", " ");
  input.replace(",", " ");
  input.replace("!", " ");
  input.replace(";", " ");
  input.replace(":", " ");
  input.replace("'", "");
  input.replace("-", " ");
  input.replace("_", " ");
  input.replace("+", " plus ");
  input.replace("*", " times ");
  input.replace("/", " divided ");
  input.replace("=", " ");
  input.replace("what's", "what is");
  input.replace("raised to", "power");
  input.replace("raise", "power");
  input.replace("half of", "fifty percent of");
  input.replace("quarter of", "twenty five percent of");
  while (input.indexOf("  ") >= 0) input.replace("  ", " ");
  input.trim();
  return input;
}

std::vector<String> tokenize(String input) {
  std::vector<String> tokens;
  input = normalizeText(input);
  int start = 0;
  while (start < input.length()) {
    int space = input.indexOf(' ', start);
    if (space < 0) space = input.length();
    String token = input.substring(start, space);
    token.trim();
    if (token.length() > 0) tokens.push_back(token);
    start = space + 1;
  }
  return tokens;
}

bool containsToken(const std::vector<String> &tokens, const String &target) {
  for (String token : tokens) {
    if (token == target) return true;
  }
  return false;
}

bool containsAny(const std::vector<String> &tokens, const char *words[], int count) {
  for (int i = 0; i < count; i++) {
    if (containsToken(tokens, words[i])) return true;
  }
  return false;
}

NlpIntent detectIntent(const std::vector<String> &tokens) {
  NlpIntent prediction;

  const char *helpWords[] = {"help", "commands"};
  const char *clearWords[] = {"clear", "reset", "cancel"};
  const char *repeatWords[] = {"repeat", "again"};
  const char *storeWords[] = {"store", "save"};
  const char *recallWords[] = {"recall", "memory", "stored"};
  const char *addWords[] = {"add", "plus", "sum", "total", "together", "altogether", "increase"};
  const char *subWords[] = {"subtract", "minus", "difference", "less", "decrease", "deduct", "takeaway", "take"};
  const char *mulWords[] = {"multiply", "times", "product", "multiplied", "double", "twice"};
  const char *divWords[] = {"divide", "divided", "over", "quotient", "ratio", "split"};
  const char *powerWords[] = {"power", "exponent", "exponentiate", "squared", "cubed"};
  const char *percentWords[] = {"percent", "percentage"};
  const char *reciprocalWords[] = {"reciprocal", "inverse"};
  const char *absoluteWords[] = {"absolute", "modulus", "magnitude"};

  if (containsAny(tokens, helpWords, 2)) { prediction.operation = OP_HELP; prediction.confidence = 0.95f; return prediction; }
  if (containsAny(tokens, clearWords, 3)) { prediction.operation = OP_CLEAR; prediction.confidence = 0.95f; return prediction; }
  if (containsAny(tokens, repeatWords, 2)) { prediction.operation = OP_REPEAT; prediction.confidence = 0.95f; return prediction; }
  if (containsAny(tokens, storeWords, 2) && containsToken(tokens, "result")) { prediction.operation = OP_STORE_RESULT; prediction.confidence = 0.95f; return prediction; }
  if (containsAny(tokens, recallWords, 3)) { prediction.operation = OP_RECALL_RESULT; prediction.confidence = 0.90f; return prediction; }

  for (int i = 0; i + 1 < (int)tokens.size(); i++) {
    if (tokens[i] == "square" && tokens[i + 1] == "root") {
      prediction.operation = OP_SQRT;
      prediction.confidence = 0.96f;
      return prediction;
    }
  }

  if (containsToken(tokens, "root")) { prediction.operation = OP_SQRT; prediction.confidence = 0.88f; }
  else if (containsToken(tokens, "sine") || containsToken(tokens, "sin")) { prediction.operation = OP_SINE; prediction.confidence = 0.94f; }
  else if (containsToken(tokens, "cosine") || containsToken(tokens, "cos")) { prediction.operation = OP_COSINE; prediction.confidence = 0.94f; }
  else if (containsToken(tokens, "tangent") || containsToken(tokens, "tan")) { prediction.operation = OP_TANGENT; prediction.confidence = 0.94f; }
  else if (containsToken(tokens, "log") || containsToken(tokens, "logarithm")) { prediction.operation = OP_LOG; prediction.confidence = 0.94f; }
  else if (containsAny(tokens, powerWords, 5)) { prediction.operation = OP_POWER; prediction.confidence = 0.90f; }
  else if (containsAny(tokens, percentWords, 2)) { prediction.operation = OP_PERCENT; prediction.confidence = 0.88f; }
  else if (containsAny(tokens, reciprocalWords, 2)) { prediction.operation = OP_RECIPROCAL; prediction.confidence = 0.88f; }
  else if (containsAny(tokens, absoluteWords, 3)) { prediction.operation = OP_ABSOLUTE; prediction.confidence = 0.88f; }
  else if (containsAny(tokens, addWords, 7)) { prediction.operation = OP_ADD; prediction.confidence = 0.90f; }
  else if (containsAny(tokens, subWords, 8)) { prediction.operation = OP_SUBTRACT; prediction.confidence = 0.90f; }
  else if (containsAny(tokens, mulWords, 6)) { prediction.operation = OP_MULTIPLY; prediction.confidence = 0.90f; }
  else if (containsAny(tokens, divWords, 6)) { prediction.operation = OP_DIVIDE; prediction.confidence = 0.90f; }

  return prediction;
}

bool isIntegerToken(const String &token) {
  if (token.length() == 0) return false;
  int start = token[0] == '-' ? 1 : 0;
  if (start == token.length()) return false;
  for (int i = start; i < token.length(); i++) {
    if (!isDigit(token[i])) return false;
  }
  return true;
}

int wordValue(const String &token) {
  if (token == "zero") return 0; if (token == "one") return 1; if (token == "two") return 2;
  if (token == "three") return 3; if (token == "four") return 4; if (token == "five") return 5;
  if (token == "six") return 6; if (token == "seven") return 7; if (token == "eight") return 8;
  if (token == "nine") return 9; if (token == "ten") return 10; if (token == "eleven") return 11;
  if (token == "twelve") return 12; if (token == "thirteen") return 13; if (token == "fourteen") return 14;
  if (token == "fifteen") return 15; if (token == "sixteen") return 16; if (token == "seventeen") return 17;
  if (token == "eighteen") return 18; if (token == "nineteen") return 19; if (token == "twenty") return 20;
  if (token == "thirty") return 30; if (token == "forty") return 40; if (token == "fifty") return 50;
  if (token == "sixty") return 60; if (token == "seventy") return 70; if (token == "eighty") return 80;
  if (token == "ninety") return 90;
  return -1;
}

int consumeNumberWords(const std::vector<String> &tokens, int start, double &value) {
  int total = 0;
  bool consumed = false;
  bool negative = false;
  bool usedHundred = false;
  int i = start;

  if (i < (int)tokens.size() && tokens[i] == "negative") {
    negative = true;
    i++;
  }

  while (i < (int)tokens.size()) {
    String token = tokens[i];
    if (isIntegerToken(token)) {
      value = token.toInt();
      return i - start + 1;
    }
    if (token == "and" && usedHundred) {
      i++;
      continue;
    }
    if (token == "hundred" && consumed) {
      total *= 100;
      usedHundred = true;
      i++;
      continue;
    }
    int v = wordValue(token);
    if (v < 0) break;
    total += v;
    consumed = true;
    i++;
  }

  if (!consumed) return 0;
  value = negative ? -total : total;
  return i - start;
}

std::vector<double> extractNumbers(const std::vector<String> &tokens) {
  std::vector<double> nums;
  for (int i = 0; i < (int)tokens.size(); i++) {
    double value = 0;
    int used = consumeNumberWords(tokens, i, value);
    if (used > 0) {
      nums.push_back(value);
      i += used - 1;
    }
  }
  return nums;
}

ParsedCommand parseCommand(String phrase) {
  ParsedCommand cmd;
  std::vector<String> tokens = tokenize(phrase);
  NlpIntent intent = detectIntent(tokens);
  cmd.operation = intent.operation;
  if (intent.confidence < 0.60f || intent.operation == OP_NONE) return cmd;

  OperationType op = intent.operation;
  if (op == OP_HELP || op == OP_CLEAR || op == OP_REPEAT || op == OP_STORE_RESULT || op == OP_RECALL_RESULT) {
    cmd.valid = true;
    return cmd;
  }

  std::vector<double> nums = extractNumbers(tokens);

  if (op == OP_ADD || op == OP_MULTIPLY || op == OP_DIVIDE || op == OP_POWER || op == OP_PERCENT) {
    if (nums.size() >= 2) {
      cmd.number1 = nums[0];
      cmd.number2 = nums[1];
      cmd.valid = true;
    } else if (op == OP_MULTIPLY && nums.size() >= 1 && (containsToken(tokens, "double") || containsToken(tokens, "twice"))) {
      cmd.number1 = nums[0];
      cmd.number2 = 2;
      cmd.valid = true;
    } else if (op == OP_POWER && nums.size() >= 1 && (containsToken(tokens, "squared") || containsToken(tokens, "cubed"))) {
      cmd.number1 = nums[0];
      cmd.number2 = containsToken(tokens, "cubed") ? 3 : 2;
      cmd.valid = true;
    }
  } else if (op == OP_SUBTRACT) {
    if (nums.size() >= 2) {
      bool subtractFrom = containsToken(tokens, "from");
      cmd.number1 = subtractFrom ? nums[1] : nums[0];
      cmd.number2 = subtractFrom ? nums[0] : nums[1];
      cmd.valid = true;
    }
  } else if (op == OP_SINE || op == OP_COSINE || op == OP_TANGENT || op == OP_SQRT || op == OP_LOG || op == OP_RECIPROCAL || op == OP_ABSOLUTE) {
    if (nums.size() >= 1) {
      cmd.number1 = nums[0];
      cmd.valid = true;
    }
  }

  if (cmd.valid) cmd.formattedExpression = formatExpression(cmd);
  return cmd;
}

double executeCommand(const ParsedCommand &cmd, bool &error, String &errorMessage) {
  error = false;
  errorMessage = "";

  switch (cmd.operation) {
    case OP_ADD: return cmd.number1 + cmd.number2;
    case OP_SUBTRACT: return cmd.number1 - cmd.number2;
    case OP_MULTIPLY: return cmd.number1 * cmd.number2;
    case OP_DIVIDE:
      if (cmd.number2 == 0) { error = true; errorMessage = "Division by zero is undefined."; return 0; }
      return cmd.number1 / cmd.number2;
    case OP_SINE: return sin(cmd.number1 * PI / 180.0);
    case OP_COSINE: return cos(cmd.number1 * PI / 180.0);
    case OP_TANGENT: return tan(cmd.number1 * PI / 180.0);
    case OP_SQRT:
      if (cmd.number1 < 0) { error = true; errorMessage = "Square root of a negative number is not supported."; return 0; }
      return sqrt(cmd.number1);
    case OP_LOG:
      if (cmd.number1 <= 0) { error = true; errorMessage = "Logarithm is only defined for positive numbers."; return 0; }
      return log10(cmd.number1);
    case OP_POWER: return pow(cmd.number1, cmd.number2);
    case OP_PERCENT: return (cmd.number1 / 100.0) * cmd.number2;
    case OP_RECIPROCAL:
      if (cmd.number1 == 0) { error = true; errorMessage = "Reciprocal of zero is undefined."; return 0; }
      return 1.0 / cmd.number1;
    case OP_ABSOLUTE: return fabs(cmd.number1);
    default:
      error = true;
      errorMessage = "Unsupported operation.";
      return 0;
  }
}

String smallNumberToWords(int n) {
  const char *ones[] = {"zero","one","two","three","four","five","six","seven","eight","nine","ten","eleven","twelve","thirteen","fourteen","fifteen","sixteen","seventeen","eighteen","nineteen"};
  const char *tens[] = {"","","twenty","thirty","forty","fifty","sixty","seventy","eighty","ninety"};
  if (n < 20) return String(ones[n]);
  int ten = n / 10;
  int one = n % 10;
  if (one == 0) return String(tens[ten]);
  return String(tens[ten]) + " " + String(ones[one]);
}

String intToWords(int n) {
  if (n == 0) return "zero";
  if (n < 0) return "negative " + intToWords(-n);
  if (n < 100) return smallNumberToWords(n);
  if (n < 1000) {
    int hundreds = n / 100;
    int rest = n % 100;
    String out = smallNumberToWords(hundreds) + " hundred";
    if (rest > 0) out += " " + smallNumberToWords(rest);
    return out;
  }
  return String(n);
}

String numberToWords(double value) {
  double roundedInt = round(value);
  if (fabs(value - roundedInt) < 0.0001) return intToWords((int)roundedInt);

  bool negative = value < 0;
  value = fabs(value);
  int whole = (int)value;
  int decimal = (int)round((value - whole) * 100.0);
  if (decimal == 100) { whole += 1; decimal = 0; }

  String out = intToWords(whole);
  if (decimal > 0) {
    if ((decimal % 10) == 0) out += " point " + intToWords(decimal / 10);
    else if (decimal < 10) out += " point zero " + intToWords(decimal);
    else out += " point " + intToWords(decimal / 10) + " " + intToWords(decimal % 10);
  }

  if (negative) out = "negative " + out;
  return out;
}

String operationWord(OperationType op) {
  switch (op) {
    case OP_ADD: return "plus";
    case OP_SUBTRACT: return "minus";
    case OP_MULTIPLY: return "times";
    case OP_DIVIDE: return "divided by";
    case OP_SINE: return "sine of";
    case OP_COSINE: return "cosine of";
    case OP_TANGENT: return "tangent of";
    case OP_SQRT: return "square root of";
    case OP_LOG: return "log of";
    case OP_POWER: return "to the power of";
    case OP_PERCENT: return "percent of";
    case OP_RECIPROCAL: return "reciprocal of";
    case OP_ABSOLUTE: return "absolute value of";
    default: return "";
  }
}

String operationName(OperationType op) {
  switch (op) {
    case OP_ADD: return "OP_ADD";
    case OP_SUBTRACT: return "OP_SUBTRACT";
    case OP_MULTIPLY: return "OP_MULTIPLY";
    case OP_DIVIDE: return "OP_DIVIDE";
    case OP_SINE: return "OP_SINE";
    case OP_COSINE: return "OP_COSINE";
    case OP_TANGENT: return "OP_TANGENT";
    case OP_SQRT: return "OP_SQRT";
    case OP_LOG: return "OP_LOG";
    case OP_POWER: return "OP_POWER";
    case OP_PERCENT: return "OP_PERCENT";
    case OP_RECIPROCAL: return "OP_RECIPROCAL";
    case OP_ABSOLUTE: return "OP_ABSOLUTE";
    case OP_STORE_RESULT: return "OP_STORE_RESULT";
    case OP_RECALL_RESULT: return "OP_RECALL_RESULT";
    case OP_CLEAR: return "OP_CLEAR";
    case OP_HELP: return "OP_HELP";
    case OP_REPEAT: return "OP_REPEAT";
    default: return "OP_NONE";
  }
}

String formatExpression(const ParsedCommand &cmd) {
  String a = numberToWords(cmd.number1);
  String b = numberToWords(cmd.number2);
  switch (cmd.operation) {
    case OP_ADD:
    case OP_SUBTRACT:
    case OP_MULTIPLY:
    case OP_DIVIDE:
    case OP_POWER:
    case OP_PERCENT:
      return a + " " + operationWord(cmd.operation) + " " + b;
    case OP_SINE:
    case OP_COSINE:
    case OP_TANGENT:
    case OP_SQRT:
    case OP_LOG:
    case OP_RECIPROCAL:
    case OP_ABSOLUTE:
      return operationWord(cmd.operation) + " " + a;
    default:
      return "";
  }
}

bool hasIntentWord(String phrase, const char *words[], int count) {
  std::vector<String> tokens = tokenize(phrase);
  return containsAny(tokens, words, count);
}

bool isYesIntent(String phrase) {
  const char *words[] = {"yes", "yeah", "correct", "confirm", "calculate", "proceed", "go", "okay", "ok"};
  return hasIntentWord(phrase, words, 9);
}

bool isNoIntent(String phrase) {
  const char *words[] = {"no", "wrong", "cancel", "stop", "clear"};
  return hasIntentWord(phrase, words, 5);
}

bool isRepeatIntent(String phrase) {
  const char *words[] = {"repeat", "again"};
  return hasIntentWord(phrase, words, 2);
}

bool isPauseIntent(String phrase) {
  const char *words[] = {"wait", "pause", "hold", "moment", "second", "later"};
  return hasIntentWord(phrase, words, 6);
}

bool isFillerOnly(String phrase) {
  std::vector<String> tokens = tokenize(phrase);
  if (tokens.size() == 0) return true;
  const char *fillers[] = {"um","uh","okay","ok","hello","hi","hey","please","can","you","could","would","hmm","mmm","sorry","thanks","thank"};
  for (String token : tokens) {
    bool filler = false;
    for (const char *word : fillers) {
      if (token == word) { filler = true; break; }
    }
    if (!filler) return false;
  }
  return true;
}

bool hasMathSignal(String phrase) {
  std::vector<String> tokens = tokenize(phrase);
  if (extractNumbers(tokens).size() > 0) return true;
  const char *signals[] = {"add","plus","sum","subtract","minus","difference","multiply","times","divide","divided","over","sine","cosine","tangent","root","square","log","logarithm","power","exponent","percent","percentage","reciprocal","inverse","absolute","modulus"};
  return containsAny(tokens, signals, 26);
}

void speak(String text) {
  lastResponse = text;
  Serial.print("Device: ");
  Serial.println(text);
}

void speakHelp() {
  speak("You can ask add, subtract, multiply, divide, power, percent, sine, cosine, tangent, square root, log, reciprocal, or absolute value. You can also say store result, recall result, repeat, clear, or help.");
}
