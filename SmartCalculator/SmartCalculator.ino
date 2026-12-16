#include <LiquidCrystal.h>
#include <Keypad.h>
#include <EEPROM.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// Existing wiring: no I2C and no additional hardware.
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
const byte ROWS = 4, COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','+'},
  {'4','5','6','-'},
  {'7','8','9','*'},
  {'C','0','=','/'}
};
byte rowPins[ROWS] = {10, 9, 8, 7};
byte colPins[COLS] = {6, A0, A1, A2};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// C hold: menu; 0 hold: decimal point; = hold: ANS.
// In HEX input, + - * / and held 0 / held = mean A B C D E F.
enum Mode { MENU, BASIC, SCI_MENU, SCI_INPUT, PROG_MENU, PROG_INPUT, PROG_RESULT, HISTORY };
Mode mode = BASIC;
const byte INPUT_MAX = 6;
char input[INPUT_MAX + 1] = "";
char first[INPUT_MAX + 1] = "";
char op = 0;
byte stage = 0, functionId = 0;
float firstValue = 0, ans = 0;
bool hasAns = false, finished = false;
char resultLine[17] = "";
byte sourceBase = 10, outputBase = 10;
unsigned long progValue = 0;
char progInput[17] = "";
bool heldC = false, held0 = false, heldEqual = false;

// Five newest successful arithmetic/scientific calculations in EEPROM.
const byte HISTORY_SIZE = 5;
const int HISTORY_START = 4;
struct Record { char expression[17]; char result[17]; };
byte historyCount = 0, historyNext = 0, historyIndex = 0;

void line(byte row, const char* s) {
  lcd.setCursor(0, row);
  byte i = 0;
  while (i < 16 && s[i]) { lcd.write(s[i]); ++i; }
  while (i < 16) { lcd.write(' '); ++i; }
}
void screen(const char* top, const char* bottom) {
  line(0, top); line(1, bottom);
}
void initHistory() {
  byte n = EEPROM.read(2), p = EEPROM.read(3);
  if (EEPROM.read(0) == 0x53 && EEPROM.read(1) == 0x32 &&
      n <= HISTORY_SIZE && p < HISTORY_SIZE) {
    historyCount = n; historyNext = p;
  } else {
    EEPROM.update(0, 0x53); EEPROM.update(1, 0x32);
    EEPROM.update(2, 0); EEPROM.update(3, 0);
  }
}
void saveHistory(const char* expression, const char* result) {
  Record rec = {};
  strncpy(rec.expression, expression, 16);
  strncpy(rec.result, result, 16);
  EEPROM.put(HISTORY_START + historyNext * sizeof(Record), rec);
  historyNext = (historyNext + 1) % HISTORY_SIZE;
  if (historyCount < HISTORY_SIZE) ++historyCount;
  EEPROM.update(3, historyNext);
  EEPROM.update(2, historyCount);
}
void showHistory() {
  if (!historyCount) { screen("History: empty", "C: Menu"); return; }
  Record rec;
  byte slot = (historyNext + HISTORY_SIZE - 1 - historyIndex) % HISTORY_SIZE;
  EEPROM.get(HISTORY_START + slot * sizeof(Record), rec);
  rec.expression[16] = 0; rec.result[16] = 0;
  char top[17];
  snprintf(top, sizeof(top), "%u:%.13s", (unsigned)(historyIndex + 1), rec.expression);
  screen(top, rec.result);
}
void showMenu() {
  mode = MENU;
  screen("1Basic 2Science", "3Prog 4History");
}
void resetInput() {
  input[0] = 0; first[0] = 0; op = 0; stage = 0;
  firstValue = 0; finished = false; resultLine[0] = 0;
}
void startBasic() {
  mode = BASIC; resetInput(); screen("Basic Calculator", "Enter number:");
}
void scienceMenu() {
  mode = SCI_MENU; resetInput();
  screen("1sqrt 2pow 3fact", "4pct 5abs");
}
const char* functionName() {
  switch (functionId) {
    case 1: return "sqrt";
    case 2: return "pow";
    case 3: return "fact";
    case 4: return "pct";
    default: return "abs";
  }
}
void startScience(byte id) {
  functionId = id; mode = SCI_INPUT; resetInput();
  screen(functionName(), id == 2 ? "Base then =" : "Number then =");
}
bool isDigitKey(char k) { return k >= '0' && k <= '9'; }
bool validInput() {
  if (!strcmp(input, "ANS") || !strcmp(input, "-ANS")) return hasAns;
  for (byte i = 0; input[i]; ++i) if (isDigitKey(input[i])) return true;
  return false;
}
float inputValue() {
  if (!strcmp(input, "ANS")) return ans;
  if (!strcmp(input, "-ANS")) return -ans;
  return (float)atof(input);
}
bool appendInput(char k) {
  byte n = strlen(input);
  if (n >= INPUT_MAX || strstr(input, "ANS")) return false;
  input[n] = k; input[n + 1] = 0; return true;
}
void expression(char* out) {
  if (mode == BASIC) {
    if (stage) snprintf(out, 17, "%s%c%s", first, op, input);
    else snprintf(out, 17, "%s", input);
  } else if (functionId == 2) {
    if (stage) snprintf(out, 17, "%s^%s", first, input);
    else snprintf(out, 17, "pow(%s)", input);
  } else {
    snprintf(out, 17, "%s(%s)", functionName(), input);
  }
}
void showExpression() {
  char expr[17]; expression(expr); screen(expr, finished ? resultLine : "");
}
void formatValue(float value, char* out) {
  // AVR float has roughly 6-7 significant decimal digits.
  float mag = fabs(value);
  if (mag >= 1000000.0f || (mag > 0 && mag < 0.0001f)) {
    dtostre(value, out, 5, 0); return;
  }
  byte decimals = 4;
  if (mag >= 100000.0f) decimals = 0;
  else if (mag >= 10000.0f) decimals = 1;
  else if (mag >= 1000.0f) decimals = 2;
  else if (mag >= 100.0f) decimals = 3;
  dtostrf(value, 1, decimals, out);
  if (strchr(out, '.')) {
    int n = strlen(out);
    while (n > 0 && out[n - 1] == '0') out[--n] = 0;
    if (n > 0 && out[n - 1] == '.') out[--n] = 0;
  }
  if (!strcmp(out, "-0")) strcpy(out, "0");
}
void endError(const char* message) {
  snprintf(resultLine, sizeof(resultLine), "%s", message);
  finished = true; showExpression();
}
void endResult(float value) {
  if (isnan(value) || isinf(value)) { endError("Math error"); return; }
  if (value == 0) value = 0; // Normalize negative zero.
  char number[24], expr[17];
  formatValue(value, number);
  snprintf(resultLine, sizeof(resultLine), "= %.14s", number);
  ans = value; hasAns = true; finished = true;
  expression(expr); saveHistory(expr, resultLine); showExpression();
}
void calculate() {
  float b = inputValue();
  if (mode == BASIC) {
    switch (op) {
      case '+': endResult(firstValue + b); break;
      case '-': endResult(firstValue - b); break;
      case '*': endResult(firstValue * b); break;
      case '/': if (b == 0) endError("Divide by zero"); else endResult(firstValue / b); break;
    }
  } else {
    switch (functionId) {
      case 1: if (b < 0) endError("Invalid root"); else endResult(sqrt(b)); break;
      case 2: if (firstValue == 0 && b <= 0) endError("Math error"); else endResult(pow(firstValue, b)); break;
      case 3: {
        if (b < 0 || b > 12 || floor(b) != b) { endError("Use integer 0-12"); break; }
        float f = 1;
        for (byte i = 2; i <= (byte)b; ++i) f *= i;
        endResult(f); break;
      }
      case 4: endResult(b / 100.0f); break;
      case 5: endResult(fabs(b)); break;
    }
  }
}
void numericKey(char k, bool held) {
  bool isAns = held && k == '=';
  bool isDot = held && k == '0';
  if (held && !isAns && !isDot) return;
  if (finished) {
    if (!isAns && !isDot && !isDigitKey(k) && k != '-') return;
    resetInput();
  }
  if (isAns) {
    if (hasAns && (!input[0] || !strcmp(input, "-"))) {
      strcat(input, "ANS"); showExpression();
    }
    return;
  }
  if (isDot) {
    if (strchr(input, '.') || strstr(input, "ANS")) return;
    if (!input[0] || !strcmp(input, "-")) appendInput('0');
    if (appendInput('.')) showExpression();
    return;
  }
  if (isDigitKey(k)) { if (appendInput(k)) showExpression(); return; }
  if (k == '-' && !input[0]) { appendInput('-'); showExpression(); return; }
  if (k == '=' && validInput()) {
    if (mode == SCI_INPUT && functionId == 2 && !stage) {
      firstValue = inputValue(); strcpy(first, input); input[0] = 0; stage = 1; showExpression();
    } else if ((mode == BASIC && stage) || (mode == SCI_INPUT && (functionId != 2 || stage))) {
      calculate();
    }
    return;
  }
  if (mode == BASIC && !stage && validInput() && (k == '+' || k == '-' || k == '*' || k == '/')) {
    firstValue = inputValue(); strcpy(first, input); input[0] = 0; op = k; stage = 1; showExpression();
  }
}
const char* baseName(byte b) { return b == 2 ? "BIN" : b == 16 ? "HEX" : "DEC"; }
void programMenu() {
  mode = PROG_MENU; screen("Select input:", "1DEC 2BIN 3HEX");
}
void showProgramInput() {
  char top[17]; snprintf(top, sizeof(top), "%s input:", baseName(sourceBase));
  screen(top, progInput[0] ? progInput : "Enter number");
}
void startProgram(byte base) {
  mode = PROG_INPUT; sourceBase = base; progValue = 0; progInput[0] = 0; showProgramInput();
}
void showProgramResult() {
  char top[17], out[17];
  snprintf(top, sizeof(top), "%s -> %s", baseName(sourceBase), baseName(outputBase));
  ultoa(progValue, out, outputBase);
  for (byte i = 0; out[i]; ++i) if (out[i] >= 'a' && out[i] <= 'f') out[i] -= ('a' - 'A');
  screen(top, out);
}
byte nextBase(byte base) { return base == 10 ? 2 : base == 2 ? 16 : 10; }
byte prevBase(byte base) { return base == 10 ? 16 : base == 16 ? 2 : 10; }
void programKey(char k, bool held) {
  if (mode == PROG_RESULT) {
    if (!held && (k == '=' || k == '+')) { outputBase = nextBase(outputBase); showProgramResult(); }
    else if (!held && k == '-') { outputBase = prevBase(outputBase); showProgramResult(); }
    return;
  }
  if (!held && k == '=') {
    if (progInput[0]) { mode = PROG_RESULT; outputBase = nextBase(sourceBase); showProgramResult(); }
    return;
  }
  char digit = 0;
  if (!held && isDigitKey(k)) digit = k;
  else if (sourceBase == 16) {
    if (held && k == '0') digit = 'E';
    else if (held && k == '=') digit = 'F';
    else if (!held && k == '+') digit = 'A';
    else if (!held && k == '-') digit = 'B';
    else if (!held && k == '*') digit = 'C';
    else if (!held && k == '/') digit = 'D';
  }
  if (!digit) return;
  byte d = digit <= '9' ? digit - '0' : digit - 'A' + 10;
  if (d >= sourceBase) { line(0, "Invalid digit"); return; }
  byte n = strlen(progInput);
  if (n >= 16 || progValue > (65535UL - d) / sourceBase) { line(0, "Max 65535 DEC"); return; }
  progValue = progValue * sourceBase + d;
  progInput[n] = digit; progInput[n+1] = 0; showProgramInput();
}
void handleKey(char k, bool held) {
  if (k == 'C') {
    if (held) { showMenu(); return; }
    switch (mode) {
      case BASIC: startBasic(); break;
      case SCI_INPUT: scienceMenu(); break;
      case PROG_INPUT: startProgram(sourceBase); break;
      case PROG_RESULT: programMenu(); break;
      case MENU: startBasic(); break;
      default: showMenu(); break;
    }
    return;
  }
  switch (mode) {
    case MENU:
      if (!held) {
        if (k == '1') startBasic();
        else if (k == '2') scienceMenu();
        else if (k == '3') programMenu();
        else if (k == '4') { mode = HISTORY; historyIndex = 0; showHistory(); }
      }
      break;
    case BASIC: case SCI_INPUT: numericKey(k, held); break;
    case SCI_MENU: if (!held && k >= '1' && k <= '5') startScience(k - '0'); break;
    case PROG_MENU:
      if (!held && k >= '1' && k <= '3') startProgram(k == '1' ? 10 : k == '2' ? 2 : 16);
      break;
    case PROG_INPUT: case PROG_RESULT: programKey(k, held); break;
    case HISTORY:
      if (!held && historyCount) {
        if (k == '+' || k == '=') historyIndex = (historyIndex + 1) % historyCount;
        else if (k == '-') historyIndex = (historyIndex + historyCount - 1) % historyCount;
        showHistory();
      }
      break;
  }
}
void setup() {
  lcd.begin(16, 2);
  keypad.setHoldTime(1500);
  initHistory();
  screen("SMART CALC V1.0", "");
  lcd.setCursor(0, 1);
  for (byte i = 0; i < 16; ++i) { lcd.write((uint8_t)255); delay(65); }
  startBasic();
}
void loop() {
  if (!keypad.getKeys()) return;
  for (byte i = 0; i < LIST_MAX; ++i) {
    if (!keypad.key[i].stateChanged) continue;
    char k = keypad.key[i].kchar;
    KeyState state = keypad.key[i].kstate;
    // For keys with a second function, wait for release or HOLD.
    if (k == 'C' || k == '0' || k == '=') {
      bool* wasHeld = k == 'C' ? &heldC : k == '0' ? &held0 : &heldEqual;
      if (state == PRESSED) *wasHeld = false;
      else if (state == HOLD) { *wasHeld = true; handleKey(k, true); }
      else if (state == RELEASED && !*wasHeld) handleKey(k, false);
    } else if (state == PRESSED) handleKey(k, false);
  }
}
