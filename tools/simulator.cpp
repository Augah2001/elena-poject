#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using std::string;
using std::vector;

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

struct NlpIntent {
  OperationType operation = OP_NONE;
  float confidence = 0.0f;
  string source = "rule-based-nlp";
};

struct ParsedCommand {
  bool valid = false;
  OperationType operation = OP_NONE;
  double number1 = 0;
  double number2 = 0;
  string formattedExpression;
};

ParsedCommand pendingCommand;
string lastResponse;
double lastResult = 0;
double memoryValue = 0;
bool hasLastResult = false;
bool hasMemoryValue = false;
bool waitingConfirmation = false;
const double PI_VALUE = 3.14159265358979323846;

string lower(string s) {
  for (char &c : s) c = (char)std::tolower((unsigned char)c);
  return s;
}

void replaceAll(string &s, const string &from, const string &to) {
  size_t pos = 0;
  while ((pos = s.find(from, pos)) != string::npos) {
    s.replace(pos, from.length(), to);
    pos += to.length();
  }
}

string normalize(string s) {
  s = lower(s);
  for (char &c : s) {
    if (c == '?' || c == '.' || c == ',' || c == '!' || c == ';' || c == ':' || c == '-' || c == '_' || c == '\'') c = ' ';
  }
  replaceAll(s, "what s", "what is");
  replaceAll(s, "raised to", "power");
  replaceAll(s, "raise", "power");
  replaceAll(s, "half of", "fifty percent of");
  replaceAll(s, "quarter of", "twenty five percent of");
  replaceAll(s, "+", " plus ");
  replaceAll(s, "*", " times ");
  replaceAll(s, "/", " divided ");
  while (s.find("  ") != string::npos) replaceAll(s, "  ", " ");
  return s;
}

vector<string> tokenize(const string &s) {
  std::istringstream in(normalize(s));
  vector<string> tokens;
  string token;
  while (in >> token) tokens.push_back(token);
  return tokens;
}

bool contains(const vector<string> &tokens, const string &word) {
  for (const auto &token : tokens) if (token == word) return true;
  return false;
}

bool containsAny(const vector<string> &tokens, std::initializer_list<const char *> words) {
  for (const char *word : words) if (contains(tokens, word)) return true;
  return false;
}

string operationName(OperationType op) {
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

NlpIntent detectIntent(const vector<string> &tokens) {
  NlpIntent p;
  if (containsAny(tokens, {"help", "commands"})) { p.operation = OP_HELP; p.confidence = 0.95f; return p; }
  if (containsAny(tokens, {"clear", "reset", "cancel"})) { p.operation = OP_CLEAR; p.confidence = 0.95f; return p; }
  if (containsAny(tokens, {"repeat", "again"})) { p.operation = OP_REPEAT; p.confidence = 0.95f; return p; }
  if (containsAny(tokens, {"store", "save"}) && contains(tokens, "result")) { p.operation = OP_STORE_RESULT; p.confidence = 0.95f; return p; }
  if (containsAny(tokens, {"recall", "memory", "stored"})) { p.operation = OP_RECALL_RESULT; p.confidence = 0.90f; return p; }
  for (size_t i = 0; i + 1 < tokens.size(); i++) {
    if (tokens[i] == "square" && tokens[i + 1] == "root") { p.operation = OP_SQRT; p.confidence = 0.96f; return p; }
  }
  if (contains(tokens, "root")) { p.operation = OP_SQRT; p.confidence = 0.88f; return p; }
  if (containsAny(tokens, {"sine", "sin"})) { p.operation = OP_SINE; p.confidence = 0.94f; return p; }
  if (containsAny(tokens, {"cosine", "cos"})) { p.operation = OP_COSINE; p.confidence = 0.94f; return p; }
  if (containsAny(tokens, {"tangent", "tan"})) { p.operation = OP_TANGENT; p.confidence = 0.94f; return p; }
  if (containsAny(tokens, {"log", "logarithm"})) { p.operation = OP_LOG; p.confidence = 0.94f; return p; }
  if (containsAny(tokens, {"power", "exponent", "exponentiate", "squared", "cubed"})) { p.operation = OP_POWER; p.confidence = 0.90f; return p; }
  if (containsAny(tokens, {"percent", "percentage"})) { p.operation = OP_PERCENT; p.confidence = 0.88f; return p; }
  if (containsAny(tokens, {"reciprocal", "inverse"})) { p.operation = OP_RECIPROCAL; p.confidence = 0.88f; return p; }
  if (containsAny(tokens, {"absolute", "modulus", "magnitude"})) { p.operation = OP_ABSOLUTE; p.confidence = 0.88f; return p; }
  if (containsAny(tokens, {"add", "plus", "sum", "total", "together", "altogether", "increase"})) { p.operation = OP_ADD; p.confidence = 0.90f; return p; }
  if (containsAny(tokens, {"subtract", "minus", "difference", "less", "decrease", "deduct", "takeaway", "take"})) { p.operation = OP_SUBTRACT; p.confidence = 0.90f; return p; }
  if (containsAny(tokens, {"multiply", "times", "product", "multiplied", "double", "twice"})) { p.operation = OP_MULTIPLY; p.confidence = 0.90f; return p; }
  if (containsAny(tokens, {"divide", "divided", "over", "quotient", "ratio", "split"})) { p.operation = OP_DIVIDE; p.confidence = 0.90f; return p; }
  return p;
}

int wordValue(const string &t) {
  if (t == "zero") return 0; if (t == "one") return 1; if (t == "two") return 2; if (t == "three") return 3;
  if (t == "four") return 4; if (t == "five") return 5; if (t == "six") return 6; if (t == "seven") return 7;
  if (t == "eight") return 8; if (t == "nine") return 9; if (t == "ten") return 10; if (t == "eleven") return 11;
  if (t == "twelve") return 12; if (t == "thirteen") return 13; if (t == "fourteen") return 14; if (t == "fifteen") return 15;
  if (t == "sixteen") return 16; if (t == "seventeen") return 17; if (t == "eighteen") return 18; if (t == "nineteen") return 19;
  if (t == "twenty") return 20; if (t == "thirty") return 30; if (t == "forty") return 40; if (t == "fifty") return 50;
  if (t == "sixty") return 60; if (t == "seventy") return 70; if (t == "eighty") return 80; if (t == "ninety") return 90;
  return -1;
}

bool integerToken(const string &s) {
  if (s.empty()) return false;
  size_t start = s[0] == '-' ? 1 : 0;
  if (start == s.size()) return false;
  for (size_t i = start; i < s.size(); i++) if (!std::isdigit((unsigned char)s[i])) return false;
  return true;
}

int consumeNumber(const vector<string> &tokens, int start, double &value) {
  int total = 0;
  bool consumed = false, negative = false, usedHundred = false;
  int i = start;
  if (i < (int)tokens.size() && tokens[i] == "negative") { negative = true; i++; }
  while (i < (int)tokens.size()) {
    string token = tokens[i];
    if (integerToken(token)) { value = std::stod(token); return i - start + 1; }
    if (token == "and" && usedHundred) { i++; continue; }
    if (token == "hundred" && consumed) { total *= 100; usedHundred = true; i++; continue; }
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

vector<double> extractNumbers(const vector<string> &tokens) {
  vector<double> nums;
  for (int i = 0; i < (int)tokens.size(); i++) {
    double value = 0;
    int used = consumeNumber(tokens, i, value);
    if (used > 0) { nums.push_back(value); i += used - 1; }
  }
  return nums;
}

string intWords(int n) {
  const char *ones[] = {"zero","one","two","three","four","five","six","seven","eight","nine","ten","eleven","twelve","thirteen","fourteen","fifteen","sixteen","seventeen","eighteen","nineteen"};
  const char *tens[] = {"","","twenty","thirty","forty","fifty","sixty","seventy","eighty","ninety"};
  if (n < 0) return "negative " + intWords(-n);
  if (n < 20) return ones[n];
  if (n < 100) return n % 10 ? string(tens[n / 10]) + " " + ones[n % 10] : tens[n / 10];
  if (n < 1000) return n % 100 ? string(ones[n / 100]) + " hundred " + intWords(n % 100) : string(ones[n / 100]) + " hundred";
  return std::to_string(n);
}

string numberWords(double v) {
  if (std::fabs(v - std::round(v)) < 0.0001) return intWords((int)std::round(v));
  bool neg = v < 0; v = std::fabs(v);
  int whole = (int)v;
  int dec = (int)std::round((v - whole) * 100.0);
  if (dec == 100) {
    whole += 1;
    dec = 0;
  }
  string out = intWords(whole);
  if (dec > 0) {
    if (dec % 10 == 0) out += " point " + intWords(dec / 10);
    else if (dec < 10) out += " point zero " + intWords(dec);
    else out += " point " + intWords(dec / 10) + " " + intWords(dec % 10);
  }
  return neg ? "negative " + out : out;
}

string opWord(OperationType op) {
  switch (op) {
    case OP_ADD: return "plus"; case OP_SUBTRACT: return "minus"; case OP_MULTIPLY: return "times"; case OP_DIVIDE: return "divided by";
    case OP_SINE: return "sine of"; case OP_COSINE: return "cosine of"; case OP_TANGENT: return "tangent of"; case OP_SQRT: return "square root of"; case OP_LOG: return "log of";
    case OP_POWER: return "to the power of"; case OP_PERCENT: return "percent of"; case OP_RECIPROCAL: return "reciprocal of"; case OP_ABSOLUTE: return "absolute value of";
    default: return "";
  }
}

string formatExpression(const ParsedCommand &cmd) {
  if (cmd.operation == OP_ADD || cmd.operation == OP_SUBTRACT || cmd.operation == OP_MULTIPLY || cmd.operation == OP_DIVIDE || cmd.operation == OP_POWER || cmd.operation == OP_PERCENT) {
    return numberWords(cmd.number1) + " " + opWord(cmd.operation) + " " + numberWords(cmd.number2);
  }
  return opWord(cmd.operation) + " " + numberWords(cmd.number1);
}

ParsedCommand parse(const string &phrase, const NlpIntent &intent) {
  ParsedCommand cmd;
  if (intent.confidence < 0.60f || intent.operation == OP_NONE) return cmd;
  cmd.operation = intent.operation;
  if (cmd.operation == OP_HELP || cmd.operation == OP_CLEAR || cmd.operation == OP_REPEAT || cmd.operation == OP_STORE_RESULT || cmd.operation == OP_RECALL_RESULT) {
    cmd.valid = true;
    return cmd;
  }
  vector<string> tokens = tokenize(phrase);
  vector<double> nums = extractNumbers(tokens);
  if (cmd.operation == OP_ADD || cmd.operation == OP_MULTIPLY || cmd.operation == OP_DIVIDE || cmd.operation == OP_POWER || cmd.operation == OP_PERCENT) {
    if (nums.size() >= 2) { cmd.number1 = nums[0]; cmd.number2 = nums[1]; cmd.valid = true; }
    else if (cmd.operation == OP_MULTIPLY && nums.size() >= 1 && (contains(tokens, "double") || contains(tokens, "twice"))) {
      cmd.number1 = nums[0]; cmd.number2 = 2; cmd.valid = true;
    }
    else if (cmd.operation == OP_POWER && nums.size() >= 1 && (contains(tokens, "squared") || contains(tokens, "cubed"))) {
      cmd.number1 = nums[0]; cmd.number2 = contains(tokens, "cubed") ? 3 : 2; cmd.valid = true;
    }
  } else if (cmd.operation == OP_SUBTRACT) {
    if (nums.size() >= 2) { bool from = contains(tokens, "from"); cmd.number1 = from ? nums[1] : nums[0]; cmd.number2 = from ? nums[0] : nums[1]; cmd.valid = true; }
  } else if (!nums.empty()) {
    cmd.number1 = nums[0]; cmd.valid = true;
  }
  if (cmd.valid) cmd.formattedExpression = formatExpression(cmd);
  return cmd;
}

void speak(const string &msg) {
  lastResponse = msg;
  std::cout << "Device: " << msg << "\n";
}

bool yes(const string &s) { auto t = tokenize(s); return containsAny(t, {"yes","yeah","correct","confirm","calculate","proceed","go","okay","ok"}); }
bool no(const string &s) { auto t = tokenize(s); return containsAny(t, {"no","wrong","cancel","stop","clear"}); }
bool repeat(const string &s) { auto t = tokenize(s); return containsAny(t, {"repeat","again"}); }
bool pauseIntent(const string &s) { auto t = tokenize(s); return containsAny(t, {"wait","pause","hold","moment","second","later"}); }

bool fillerOnly(const string &s) {
  auto tokens = tokenize(s);
  if (tokens.empty()) return true;
  for (const auto &token : tokens) {
    if (!containsAny(vector<string>{token}, {"um","uh","okay","ok","hello","hi","hey","please","can","you","could","would","hmm","mmm","sorry","thanks","thank"})) {
      return false;
    }
  }
  return true;
}

bool hasMathSignal(const string &s) {
  auto tokens = tokenize(s);
  if (!extractNumbers(tokens).empty()) return true;
  return containsAny(tokens, {
    "add","plus","sum","subtract","minus","difference","multiply","times",
    "divide","divided","over","sine","cosine","tangent","root","square",
    "log","logarithm","power","exponent","percent","percentage","reciprocal",
    "inverse","absolute","modulus"
  });
}

double execute(const ParsedCommand &cmd, bool &err, string &errMsg) {
  err = false;
  switch (cmd.operation) {
    case OP_ADD: return cmd.number1 + cmd.number2;
    case OP_SUBTRACT: return cmd.number1 - cmd.number2;
    case OP_MULTIPLY: return cmd.number1 * cmd.number2;
    case OP_DIVIDE: if (cmd.number2 == 0) { err = true; errMsg = "Division by zero is undefined."; return 0; } return cmd.number1 / cmd.number2;
    case OP_SINE: return std::sin(cmd.number1 * PI_VALUE / 180.0);
    case OP_COSINE: return std::cos(cmd.number1 * PI_VALUE / 180.0);
    case OP_TANGENT: return std::tan(cmd.number1 * PI_VALUE / 180.0);
    case OP_SQRT: if (cmd.number1 < 0) { err = true; errMsg = "Square root of a negative number is not supported."; return 0; } return std::sqrt(cmd.number1);
    case OP_LOG: if (cmd.number1 <= 0) { err = true; errMsg = "Logarithm is only defined for positive numbers."; return 0; } return std::log10(cmd.number1);
    case OP_POWER: return std::pow(cmd.number1, cmd.number2);
    case OP_PERCENT: return (cmd.number1 / 100.0) * cmd.number2;
    case OP_RECIPROCAL: if (cmd.number1 == 0) { err = true; errMsg = "Reciprocal of zero is undefined."; return 0; } return 1.0 / cmd.number1;
    case OP_ABSOLUTE: return std::fabs(cmd.number1);
    default: err = true; errMsg = "Unsupported operation."; return 0;
  }
}

void handle(const string &line) {
  if (fillerOnly(line)) {
    speak("I am listening. Please ask a mathematical question.");
    return;
  }

  if (waitingConfirmation) {
    if (pauseIntent(line)) {
      speak("Okay. I will wait. Say yes to calculate, no to cancel, or repeat.");
      return;
    }

    if (yes(line)) {
      bool err = false; string errMsg;
      double result = execute(pendingCommand, err, errMsg);
      if (err) speak("Error. " + errMsg);
      else { lastResult = result; hasLastResult = true; speak("The answer is " + numberWords(result) + "."); speak("Do you have another question?"); }
      waitingConfirmation = false;
      return;
    }
    if (no(line)) { waitingConfirmation = false; speak("Cancelled. Please repeat the command."); return; }
    if (repeat(line)) { speak("I understood " + pendingCommand.formattedExpression + ". Do you want me to continue?"); return; }
    if (hasMathSignal(line)) {
      pendingCommand = ParsedCommand();
      waitingConfirmation = false;
      speak("I heard a new question before confirmation. Please repeat the new question clearly.");
      return;
    }
    speak("I am waiting for confirmation. Please say yes to calculate, no to cancel, or repeat.");
    return;
  }

  if (pauseIntent(line)) {
    speak("Okay. I will wait.");
    return;
  }

  if (yes(line)) {
    speak("Please ask your next math question.");
    return;
  }
  if (no(line)) {
    speak("Okay. I am ready when you are.");
    return;
  }

  NlpIntent intent = detectIntent(tokenize(line));
  std::cout << "NLP intent: " << operationName(intent.operation) << " confidence=" << std::fixed << std::setprecision(2) << intent.confidence << " source=" << intent.source << "\n";
  ParsedCommand cmd = parse(line, intent);
  if (!cmd.valid) {
    if (hasMathSignal(line)) speak("I found mathematical words, but not enough information. Please repeat with the operation and numbers.");
    else speak("Command not recognized. Say help to hear supported commands.");
    return;
  }
  if (cmd.operation == OP_HELP) { speak("You can ask add, subtract, multiply, divide, power, percent, sine, cosine, tangent, square root, log, reciprocal, or absolute value. You can also say store result, recall result, repeat, clear, or help."); return; }
  if (cmd.operation == OP_CLEAR) { waitingConfirmation = false; speak("Cleared. I am ready for a new question."); return; }
  if (cmd.operation == OP_REPEAT) { speak(lastResponse.empty() ? "There is nothing to repeat yet." : lastResponse); return; }
  if (cmd.operation == OP_STORE_RESULT) { if (hasLastResult) { memoryValue = lastResult; hasMemoryValue = true; speak("Result stored."); } else speak("No result is available to store."); return; }
  if (cmd.operation == OP_RECALL_RESULT) { speak(hasMemoryValue ? "Stored result is " + numberWords(memoryValue) + "." : "No result is stored."); return; }
  pendingCommand = cmd;
  waitingConfirmation = true;
  speak("I understood " + cmd.formattedExpression + ". Do you want me to continue?");
}

int main() {
  std::srand((unsigned)std::time(nullptr));
  speak("Offline calculator ready.");
  speak("Type a full English math question, or type help for examples.");
  string line;
  while (std::getline(std::cin, line)) {
    if (line == "exit" || line == "quit") break;
    if (!line.empty()) handle(line);
  }
  return 0;
}
