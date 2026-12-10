#include <Keypad.h>
#include <cstdarg>
#include <LiquidCrystal_I2C.h>
#include <LittleFS.h>
#include <cstring>
#include <Wire.h>
#include <Preferences.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <esp_netif.h>
#include <ESPmDNS.h>
#include "web_pages.h"
#include "update_page.h"
#include "theme_css.h"
#include "braillify_icon.h"
#include <Update.h>
#include <WiFiClientSecure.h>
#include <HTTPUpdate.h>
#include <HTTPClient.h>
#include <vector>
#define FIRMWARE_VERSION "1.0.8.8"

Preferences prefs;
uint32_t bootId = 0;
bool isSetupDone = false;

// LCD setup (I2C)
#define I2C_SDA_PIN 19
#define I2C_SCL_PIN 23
#define I2C_ADDR 0x27  
LiquidCrystal_I2C lcd(I2C_ADDR, 16, 2);

#define LCD_BACKLIGHT_PIN 18 // PWM Backlight Control Pin
int lcdBrightness = 100;     // 0 - 100%
unsigned long lcdTimeoutSec = 0;
unsigned long lastActivityMillis = 0;
bool isLcdInStandby = false;
int soundVolume = 100;       // 0 - 100%
int ttsMode = 1;             // 0: OFF, 1: CHAR_AND_WORD, 2: WORD_ONLY, 3: FULL_TEXT
String ttsLang = "auto";
uint32_t readAloudSeq = 0;
int contractionMode = 0;
byte pendingSymbolPrefix = 0;

String lcdBannerLine0 = "";
String lcdBannerLine1 = "";

String serialLogBuffer = "";
const size_t MAX_LOG_BUFFER_SIZE = 4096;

struct BrailleDisplayCell {
  char ch;
  uint8_t bits;
};

byte wifiIcon[8] = {
  0b00000,
  0b01110,
  0b10001,
  0b00100,
  0b01010,
  0b00000,
  0b00100,
  0b00000
};

bool wifiIconsLoaded = false;
void restoreWifiGlyph() {
  wifiIconsLoaded = false;
}

// Custom 5x8 Pixel Wi-Fi Signal Bitmaps (For Physical LCD Only)
byte wifiBar1[8] = { 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00100, 0b00000 }; // 1 Bar
byte wifiBar2[8] = { 0b00000, 0b00000, 0b00000, 0b01110, 0b00000, 0b00000, 0b00100, 0b00000 }; // 2 Bars
byte wifiBar3[8] = { 0b00000, 0b11111, 0b00000, 0b01110, 0b00000, 0b00000, 0b00100, 0b00000 }; // 3 Bars
byte wifiBar4[8] = { 0b01110, 0b10001, 0b00000, 0b01110, 0b00000, 0b00000, 0b00100, 0b00000 }; // 4 Bars
byte wifiAP[8]   = { 0b00100, 0b01101, 0b10101, 0b00100, 0b00100, 0b01110, 0b11111, 0b00000 }; // AP Antenna

bool showBrailleLcd = false;
bool starLongHandled = false;

void buildBrailleGlyph(uint8_t bits, uint8_t glyph[8]) {
  memset(glyph, 0, 8);
  if (bits & 0x01) glyph[1] |= 0x08; // Dot 1
  if (bits & 0x02) glyph[3] |= 0x08; // Dot 2
  if (bits & 0x04) glyph[5] |= 0x08; // Dot 3

  if (bits & 0x08) glyph[1] |= 0x02; // Dot 4
  if (bits & 0x10) glyph[3] |= 0x02; // Dot 5
  if (bits & 0x20) glyph[5] |= 0x02; // Dot 6
}

// Web Server & Captive Portal DNS
WebServer server(80);
DNSServer dnsServer;
const char* IP_PORTAL_URL = "http://192.168.4.1/";
const char* LOCAL_PORTAL_URL = "http://braillify.local/";
const byte DNS_PORT = 53;
const IPAddress apIP(192, 168, 4, 1);
bool autoUpdateOnBoot = true;
unsigned long lastWifiAttempt = 0;
uint8_t wifiRetryCount = 0;
const uint8_t MAX_WIFI_RETRIES = 5;

// Wi-Fi Configuration State
String wifiSSID = "";
String wifiPass = "";
String wifiStatusMsg = "AP Mode Active (192.168.4.1)";
bool isConnecting = false;
bool wifiConnected = false; 
unsigned long wifiConnectStart = 0;
const unsigned long WIFI_TIMEOUT_MS = 10000;
int autoConnectIndex = -1;

String devicePin = "";
String secQuestion = "";
String secAnswer = "";

// Keypad setup
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {32, 33, 25, 26};
byte colPins[COLS] = {27, 14, 12, 13};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);
const int buzzerPin = 15;
const int vibroPin = 4;
enum FeedbackMode {
  SOUND_ONLY = 0,
  VIBRATE_ONLY = 1
};
bool vibActive = false;
unsigned long vibStart = 0;
unsigned int vibDuration = 0;

bool soundActive = false;
unsigned long soundStart = 0;
unsigned int soundDuration = 0;

FeedbackMode feedbackMode = SOUND_ONLY;
bool vibrationEnabled = true;
bool lastButtonState = HIGH;
unsigned long lastBeep = 0;
const unsigned long debounceMillis = 30;

// Storage settings
const int MAX_CHARS = 1024;
int loadingProgress = 0;
unsigned long lastUpdate = 0;

// Braille / editor state & text selection
byte brailleBits = 0;
int cursorPos = 0;
int selectStart = 0;
int selectEnd = 0;
String fullBuffer = "";
int windowStart = 0;
bool hasContraction = false;
bool nextCapital = false;
bool capsLock = false;
bool dot6PressedOnce = false;

bool nextNumber = false;
bool numberLock = false;
bool numPressedOnce = false;

bool nextSpecial = false;
bool specialLock = false;
bool specialPressedOnce = false;

bool nextText = false;
bool textLock = false;
bool textPressedOnce = false;
int indicatorLength = 0;

#define MAX_BUFFER 4096
byte fullBufferBraille[MAX_BUFFER];
byte contractionPrefix = 0;

char lastKey = NO_KEY;
unsigned long keyPressTime = 0;
const unsigned long holdDelay = 800;
const unsigned long repeatRate = 120;
unsigned long nextRepeatTime = 0;
bool key4LongHandled = false;
bool hashPending = false;
unsigned long hashPressTime = 0;
const unsigned long hashDebounceTime = 250;

enum Mode { AUTO, TEXT, NUMBER, SPECIAL };
Mode currentMode = AUTO;
Mode autoSubMode = TEXT;

// Note Frequencies
#define C 2093
#define D 2349
#define E 2637
#define F 2794
#define G 3136
#define A 3520

// Forward declarations
void handleKeyPress(char key);
void handleHashSinglePress();
void handleHashDoublePress();
void showTempIndicator(char ch, int len);
void clearTempIndicator();
int getLcdCursor();
void scrollWindow();
void redrawLCDLine();
void insertAtCursor(char c, byte brailleCell = 0);
void backspaceAtCursor();
void insertSpaceAtCursor();
void moveCursorLeft();
void moveCursorRight();
void cycleMode();
void updateLCDMode();
void updateLCDWifiIcon();
void saveLineToEEPROM();
void loadLineFromEEPROM();
void handleSpaceKeyDirect();
void sound(int freq, int dur);
void vibrate(int durationMs, int strength);
void smartDelay(unsigned long ms);
void startupTone();
void saveTone();
void loadTone();
void enterTone();
void modeTone();
void errorTone();
void scanTone();
void connectionTone();
void updateFirmwareFromGitHub(const String& binUrl);
void checkBootAutoUpdate();
char getHeldKey();
void applyBrightness(int percent);
byte charToBraille(char c);
void handleCaptivePortal();
void autoConnectWifi();
void checkWifiStatus();
void pushUndoState();
void handleApiState();
void showFeedbackMode();
String lookupUebSymbolPair(byte prefix, byte cell);
void readBufferAloud();
void shutdownTone();
void clearBufferTone();
void boundaryTone();
void successTone();
void otaStartTone();
void otaCompleteTone();
void recomputeBufferBraille();
void logSerial(const String &msg);
void logSerialf(const char *format, ...);

void configureSoftApDhcpDns() {
  esp_netif_t* apNetif = esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");
  if (!apNetif) return;
  esp_netif_dhcps_stop(apNetif);
  esp_netif_dns_info_t dnsInfo;
  dnsInfo.ip.u_addr.ip4.addr = static_cast<uint32_t>(apIP);
  dnsInfo.ip.type = ESP_IPADDR_TYPE_V4;
  esp_netif_set_dns_info(apNetif, ESP_NETIF_DNS_MAIN, &dnsInfo);
  dhcps_offer_t opt = OFFER_DNS;
  esp_netif_dhcps_option(apNetif, ESP_NETIF_OP_SET, ESP_NETIF_DOMAIN_NAME_SERVER, &opt, sizeof(opt));
  esp_netif_dhcps_start(apNetif);
}

unsigned long lcdBannerUntil = 0;
volatile bool pendingApConnectBanner = false;
unsigned long pendingBannerDuration = 2000;

void showLcdBanner(const String& line0, const String& line1, unsigned long durationMs) {
  lcdBannerLine0 = line0;
  lcdBannerLine1 = line1;
  lcdBannerUntil = millis() + durationMs;

  lcd.setCursor(0, 0);
  String l0 = line0;
  while (l0.length() < 16) l0 += ' ';
  lcd.print(l0.substring(0, 16));

  lcd.setCursor(0, 1);
  String l1 = line1;
  while (l1.length() < 16) l1 += ' ';
  lcd.print(l1.substring(0, 16));
}

// Text Selection Helpers
bool hasSelection() {
  return selectStart != selectEnd && selectStart >= 0 && selectEnd <= fullBuffer.length() && selectStart < selectEnd;
}

void clearSelection() {
  selectStart = cursorPos;
  selectEnd = cursorPos;
}

void deleteSelection() {
  if (!hasSelection()) return;
  int start = min(selectStart, selectEnd);
  int end = max(selectStart, selectEnd);
  fullBuffer = fullBuffer.substring(0, start) + fullBuffer.substring(end);
  for (int i = start; i < fullBuffer.length(); i++) {
    fullBufferBraille[i] = fullBufferBraille[i + (end - start)];
  }
  cursorPos = start;
  clearSelection();
  scrollWindow();
  redrawLCDLine();
}

// ---------- Special & mapping functions ----------
const char specialOutput[][8] = {
  "?", "!", "&", ",", "-", ".", ";", ":", "\"", "(", ")",
  "/", "\\", "@", "*", "'", "+", "=", "<", ">", "[", "]",
  "{", "}", "$", "%", "#", "_", "cannot", "had", "many",
  "spirit", "their", "world"
};

const byte specialDots[] = {
  38, 22, 47, 2, 36, 50, 6, 18, 52, 35, 28,
  12, 33, 44, 20, 4, 22, 54, 35, 28, 35, 28,
  35, 28, 14, 52, 57, 36, 9, 19, 13,
  14, 46, 58
};

const int specialCount = sizeof(specialDots) / sizeof(specialDots[0]);
String specialFromBraille(byte p) {
  for (int i = 0; i < specialCount; i++) {
    if (p == specialDots[i]) {
      return String(specialOutput[i]);
    }
  }
  return "0";
}

const byte brailleDotsTable[] = {
  1,3,9,25,17,11,27,19,10,26,5,7,13,29,21,15,31,23,14,30,
  37,39,58,45,61,53,47,63,55,46,62,33,35,41,57,49,43,59,42,
  34,28,51,2,6,18,50,22,54,38,52,12,44,16,40
};

const char brailleTextTable[][7] = {
  "a","b","c","d","e","f","g","h","i","j",
  "k","l","m","n","o","p","q","r","s","t",
  "u","v","w","x","y","z",
  "and","for","of","the","with",
  "ch","gh","sh","th","wh","ed","er","ow","en","ar",
  "ou","ea","bb","cc","dd","ff","gg","in","by","st","ing",">","-"
};

struct SimpleContraction {
  const char* abbr;
  const char* full;
};

const SimpleContraction filipinoContractions[] = {
  {"ag", "ang"}, {"mg", "mga"}, {"ng", "ng"}, {"s", "sa"},
  {"ky", "kay"}, {"at", "at"}, {"na", "na"}, {"pa", "pa"},
  {"ba", "ba"}, {"ko", "ko"}, {"mo", "mo"}, {"ni", "ni"},
  {"si", "si"}, {"ix", "ito"}, {"iy", "iyon"}, {"ny", "niya"},
  {"sl", "sila"}, {"km", "kami"}, {"ty", "tayo"}, {"kyo", "kayo"},
  {"hd", "hindi"}, {"oo", "oo"}, {"bk", "bakit"}, {"pn", "paano"},
  {"sn", "saan"}, {"kl", "kailan"}, {"sno", "sino"}, {"an", "ano"}
};
const int filipinoContractionCount = sizeof(filipinoContractions) / sizeof(filipinoContractions[0]);

String brailleToText(byte b) {
  int tableSize = sizeof(brailleDotsTable) / sizeof(brailleDotsTable[0]);
  for (int i = 0; i < tableSize; i++) {
    if (b == brailleDotsTable[i]) {
      return String(brailleTextTable[i]);
    }
  }
  return "~";
}

int buildBrailleDisplayStream(std::vector<BrailleDisplayCell>& out, int& mappedCursor) {
  out.clear();
  mappedCursor = 0;
  int len = fullBuffer.length();
  bool inNumber = false;
  bool inSpecial = false;
  bool inCapsWord = false;
  bool cursorInNumber = false;
  bool cursorInSpecial = false;

  auto pushCell = [&](char ch, uint8_t bits) {
    out.push_back({ch, bits});
  };

  for (int i = 0; i < len; i++) {
    if (i == cursorPos) {
      mappedCursor = out.size();
      cursorInNumber = inNumber;
      cursorInSpecial = inSpecial;
    }

    char c = fullBuffer[i];
    uint8_t baseBits = fullBufferBraille[i];

    // Space untriggers active NUMBER / SPECIAL / CAPS runs back to default AUTO (TEXT)
    if (c == ' ') {
      inNumber = false;
      inSpecial = false;
      inCapsWord = false;
      pushCell(' ', 0);
      continue;
    }

    bool isUpper = (c >= 'A' && c <= 'Z');
    bool isLower = (c >= 'a' && c <= 'z');
    bool isDigit = (c >= '0' && c <= '9');
    bool isSpecial = (!isUpper && !isLower && !isDigit);

    // 1. Numeric indicator (Dots 3-4-5-6 = 60) — once per continuous number run
    if (isDigit) {
      if (!inNumber) {
        pushCell('#', 60);
        inNumber = true;
      }
      inSpecial = false;
      inCapsWord = false;
      pushCell(c, baseBits);
      continue;
    }

    // 2. Special / Symbol indicator (Dots 4-5-6 = 56) — once per continuous symbol run
    if (isSpecial) {
      if (!inSpecial) {
        pushCell('$', 56);
        inSpecial = true;
      }
      inNumber = false;
      inCapsWord = false;
      pushCell(c, baseBits);
      continue;
    }

    // 3. Letters (Word / Text)
    // Emit Text indicator (Dots 5-6 = 48) ONLY when switching directly from NUMBER or SPECIAL
    // without an intervening space
    if (inNumber || inSpecial) {
      pushCell('>', 48);
    }
    inNumber = false;
    inSpecial = false;

    // 4. Capitalization indicator (Dot 6 = 32, or 32+32 for ALL-CAPS word)
    if (isUpper) {
      if (!inCapsWord) {
        bool nextIsUpper = (i + 1 < len && fullBuffer[i + 1] >= 'A' && fullBuffer[i + 1] <= 'Z');
        if (nextIsUpper) {
          pushCell('^', 32);
          pushCell('^', 32);
          inCapsWord = true;
        } else {
          pushCell('^', 32);
        }
      }
      pushCell(c, baseBits);
      continue;
    } else if (isLower && inCapsWord) {
      // Capitals terminator mid-word
      pushCell('>', 48);
      inCapsWord = false;
    }

    pushCell(c, baseBits);
  }

  if (cursorPos >= len) {
    mappedCursor = out.size();
    cursorInNumber = inNumber;
    cursorInSpecial = inSpecial;
  }

  // 5. Show active/pending trigger at the cursor before the next character is entered
  auto insertPendingAtCursor = [&](char ch, uint8_t bits) {
    out.insert(out.begin() + mappedCursor, {ch, bits});
    mappedCursor++;
  };

  if (pendingSymbolPrefix != 0 && !cursorInSpecial) {
    char ind = (pendingSymbolPrefix == 40 || pendingSymbolPrefix == 24) ? '-' : '$';
    insertPendingAtCursor(ind, pendingSymbolPrefix);
  } else if (nextNumber || numberLock || (currentMode == AUTO && autoSubMode == NUMBER && !cursorInNumber)) {
    insertPendingAtCursor('#', 60);
    if (numberLock) insertPendingAtCursor('#', 60);
  } else if (nextSpecial || specialLock || (currentMode == AUTO && autoSubMode == SPECIAL && !cursorInSpecial)) {
    insertPendingAtCursor('$', 56);
    if (specialLock) insertPendingAtCursor('$', 56);
  } else if (nextText || textLock) {
    insertPendingAtCursor('>', 48);
    if (textLock) insertPendingAtCursor('>', 48);
  }

  if (capsLock) {
    insertPendingAtCursor('^', 32);
    insertPendingAtCursor('^', 32);
  } else if (nextCapital) {
    insertPendingAtCursor('^', 32);
  }

  return out.size();
}

String escapeJsonString(String src) {
  src.replace("\\", "\\\\");
  src.replace("\"", "\\\"");
  src.replace("\r", "");
  src.replace("\n", "");
  return src;
}

const byte brailleNumDots[] = {1,3,9,25,17,11,27,19,10,26};
const char brailleNumChars[] = {'1','2','3','4','5','6','7','8','9','0'};

char brailleToNumber(byte b) {
  for (int i = 0; i < 10; i++) {
    if (b == brailleNumDots[i]) {
      return brailleNumChars[i];
    }
  }
  return '?';
}

byte charToBraille(char c) {
  if (c == ' ') return 0;
  char lowerC = c;
  if (lowerC >= 'A' && lowerC <= 'Z') lowerC += 32;

  for (int i = 0; i < 26; i++) {
    if (brailleTextTable[i][0] == lowerC && brailleTextTable[i][1] == '\0') {
      return brailleDotsTable[i];
    }
  }
  for (int i = 0; i < 10; i++) {
    if (brailleNumChars[i] == c) {
      return brailleNumDots[i];
    }
  }
  for (int i = 0; i < specialCount; i++) {
    if (strlen(specialOutput[i]) == 1 && specialOutput[i][0] == c) {
      return specialDots[i];
    }
  }
  return 0;
}

String brailleToChar(byte bits, bool commitState = true) {
  byte pattern = bits;
  String out = "";
  String prefixStr = "";

  // Dot 6 (Capitalization Indicator)
  if (pattern == 32) {
    if (!commitState) return "^";
    if (dot6PressedOnce) {
      capsLock = true;
      nextCapital = false;
      dot6PressedOnce = false;
      showTempIndicator('^', 2);
      return "";
    } else {
      dot6PressedOnce = true;
      nextCapital = true;
      showTempIndicator('^', 1);
      return "";
    }
  }
  if (commitState && pattern != 32) dot6PressedOnce = false;

  // Dot 3-4-5-6 (Number Indicator)
  if (pattern == 60) {
    if (!commitState) return "#";
    if (currentMode == AUTO) {
      autoSubMode = NUMBER;
      numPressedOnce = false;
      nextNumber = false;
      numberLock = false;
      nextSpecial = false;
      specialLock = false;
      specialPressedOnce = false;
      nextText = false;
      textLock = false;
      textPressedOnce = false;
      pendingSymbolPrefix = 0;
      clearTempIndicator();
      updateLCDMode();
      return "";
    }
    if (numPressedOnce) {
      numberLock = true;
      nextNumber = false;
      numPressedOnce = false;
      showTempIndicator('#', 2);
      return "";
    } else {
      numPressedOnce = true;
      nextNumber = true;
      numberLock = false;
      showTempIndicator('#', 1);
      return "";
    }
  }
  if (commitState && pattern != 60) numPressedOnce = false;

  // Special Indicator (Dots 4-5-6)
  if (pattern == 56) {
    if (!commitState) return "$";
    if (currentMode == AUTO) {
      autoSubMode = SPECIAL;
      specialPressedOnce = false;
      nextSpecial = false;
      specialLock = false;
      nextNumber = false;
      numberLock = false;
      numPressedOnce = false;
      nextText = false;
      textLock = false;
      textPressedOnce = false;
      pendingSymbolPrefix = 56;
      clearTempIndicator();
      updateLCDMode();
      return "";
    }
    if (specialPressedOnce) {
      specialLock = true;
      nextSpecial = false;
      specialPressedOnce = false;
      pendingSymbolPrefix = 0;
      showTempIndicator('$', 2);
      return "";
    } else {
      specialPressedOnce = true;
      nextSpecial = true;
      specialLock = false;
      pendingSymbolPrefix = 56;
      showTempIndicator('$', 1);
      return "";
    }
  }
  if (commitState && pattern != 56) specialPressedOnce = false;

  // Text / Grade 1 Indicator (Dots 5-6)
  if (pattern == 48) {
    if (currentMode == AUTO && autoSubMode != TEXT) {
      if (!commitState) return ">";
      autoSubMode = TEXT;
      textPressedOnce = false;
      nextText = false;
      textLock = false;
      nextNumber = false;
      numberLock = false;
      numPressedOnce = false;
      nextSpecial = false;
      specialLock = false;
      specialPressedOnce = false;
      pendingSymbolPrefix = 0;
      clearTempIndicator();
      updateLCDMode();
      return "";
    }
    if (!nextSpecial && !specialLock && currentMode != SPECIAL) {
      if (currentMode == NUMBER || nextNumber || numberLock) {
        if (!commitState) return ">";
        if (textPressedOnce) {
          textLock = true;
          nextText = false;
          textPressedOnce = false;
          showTempIndicator('>', 2);
          return "";
        } else {
          textPressedOnce = true;
          nextText = true;
          textLock = false;
          showTempIndicator('>', 1);
          return "";
        }
      }
      if (!commitState) return ">";
      return ">";
    }
  }
  if (commitState && pattern != 48) textPressedOnce = false;

  // 1. Resolve two-cell UEB symbols ([], {}, <>, (), etc.)
  if (pendingSymbolPrefix != 0) {
    uint8_t usedPrefix = pendingSymbolPrefix;
    if (commitState) {
      pendingSymbolPrefix = 0;
    }
    String pair = lookupUebSymbolPair(usedPrefix, pattern);
    if (pair.length() > 0) {
      return pair;
    }
    if (usedPrefix == 40 || usedPrefix == 24) {
      prefixStr = "-";
    } else if (usedPrefix == 8) {
      prefixStr = "^";
    }
  }

  // 2. Determine active decoding mode (AUTO uses persistent autoSubMode defaulting to TEXT)
  Mode activeMode = (currentMode == AUTO) ? autoSubMode : currentMode;
  if (nextNumber || numberLock) {
    activeMode = NUMBER;
  } else if (nextSpecial || specialLock) {
    activeMode = SPECIAL;
  } else if (nextText || textLock) {
    activeMode = TEXT;
  }

  if (pattern == 8 || pattern == 24 || pattern == 40 || (activeMode == SPECIAL && pattern == 16)) {
    char ind = (pattern == 40 || pattern == 24) ? '-' : '^';
    if (!commitState) return String(ind);
    pendingSymbolPrefix = pattern;
    showTempIndicator(ind, 1);
    return "";
  }

  // 3. Consume single-shot triggers on commit without overwriting AUTO mode
  if (commitState) {
    if (nextNumber) {
      if (currentMode != AUTO) currentMode = NUMBER;
      nextNumber = false;
      clearTempIndicator();
    } else if (numberLock && currentMode != AUTO) {
      currentMode = NUMBER;
    }

    if (nextSpecial) {
      if (currentMode != AUTO) currentMode = SPECIAL;
      nextSpecial = false;
      clearTempIndicator();
    } else if (specialLock && currentMode != AUTO) {
      currentMode = SPECIAL;
    }

    if (nextText) {
      if (currentMode != AUTO) currentMode = TEXT;
      nextText = false;
      clearTempIndicator();
    } else if (textLock && currentMode != AUTO) {
      currentMode = TEXT;
    }
  }

  if (activeMode == TEXT) {
    bool atWordStart = (fullBuffer.length() == 0 || cursorPos == 0 || fullBuffer[cursorPos - 1] == ' ');
    if (pattern == 4 && !(nextCapital || capsLock)) {
      out = "'"; // UEB apostrophe (dot 3)
    } else if (pattern == 36) {
      out = "-"; // UEB hyphen (dots 3-6)
    } else if (atWordStart && pattern == 2) {
      out = ","; // Comma at start/standalone
    } else if (atWordStart && pattern == 18) {
      out = ":"; // Colon at start/standalone
    } else if (atWordStart && pattern == 22) {
      out = "!"; // Exclamation mark at start/standalone (ff cannot start a word in UEB)
    } else if (atWordStart && pattern == 50) {
      out = "."; // Period at start/standalone (dd cannot start a word in UEB)
    } else if (!atWordStart && pattern == 38) {
      out = "?"; // Question mark attached to end of word ("his" must stand alone in UEB)
    } else if (!atWordStart && pattern == 52) {
      out = "\""; // Closing quote attached to end of word ("was" must stand alone in UEB)
    } else if (pattern == 44 && atWordStart) {
      out = "+"; // "ing" cannot start a word or stand alone in UEB
    } else {
      out = brailleToText(pattern);
    }
  } else if (activeMode == SPECIAL) {
    String s = specialFromBraille(pattern);
    if (s != "0") out = String(s);
    else out = brailleToText(pattern);
  } else if (activeMode == NUMBER) {
    char n = brailleToNumber(pattern);
    if (n != '?') {
      out = String(n);
    } else if (pattern == 50) {
      out = "."; // UEB decimal point
    } else if (pattern == 2) {
      out = ","; // UEB numeric comma
    } else if (pattern == 12) {
      out = "/"; // UEB fraction slash
    } else if (pattern == 36) {
      out = "-"; // UEB numeric hyphen/minus
    } else if (pattern == 22) {
      out = "+";
    } else if (pattern == 54) {
      out = "=";
    } else if (pattern == 35) {
      out = "(";
    } else if (pattern == 28) {
      out = ")";
    } else {
      out = "~";
    }
  }

  if ((nextCapital || capsLock) && out.length() > 0) {
    out.toUpperCase();
    if (commitState) {
      nextCapital = false;
      clearTempIndicator();
    }
  }

  if (commitState && (nextCapital || capsLock) && pattern == 4) {
    capsLock = false;
    nextCapital = false;
    clearTempIndicator();
    return "";
  }

  return prefixStr + out;
}

void showTempIndicator(char ch, int len) {
  lcd.setCursor(getLcdCursor(), 1);
  for (int i = 0; i < len && getLcdCursor() + i < 16; i++) {
    lcd.print(ch);
  }
  indicatorLength = len;
  int newCursor = getLcdCursor() + len;
  if (newCursor > 15) newCursor = 15;
  lcd.setCursor(newCursor, 1);
}

void clearTempIndicator() {
  if (indicatorLength <= 0) return;
  int lcdCur = getLcdCursor();
  int start = lcdCur - indicatorLength;
  if (start < 0) start = 0;
  lcd.setCursor(start, 1);
  for (int i = 0; i < indicatorLength; i++) lcd.print(' ');
  lcd.setCursor(start, 1);
  indicatorLength = 0;
}

int getLcdCursor() {
  int lcdCursor = cursorPos - windowStart;
  if (lcdCursor < 0) lcdCursor = 0;
  if (lcdCursor > 15) lcdCursor = 15;
  return lcdCursor;
}

void scrollWindow() {
  if (cursorPos < windowStart + 1) windowStart = cursorPos - 1;
  if (cursorPos >= windowStart + 15) windowStart = cursorPos - 14;
  if (windowStart < 0) windowStart = 0;
}

void updateLCDWifiIcon() {
  if (showBrailleLcd) {
    wifiIconsLoaded = false;
    return;
  }
  if (!wifiIconsLoaded) {
    lcd.createChar(0, wifiBar1);
    lcd.createChar(1, wifiBar2);
    lcd.createChar(2, wifiBar3);
    lcd.createChar(3, wifiBar4);
    lcd.createChar(4, wifiAP);
    wifiIconsLoaded = true;
  }

  lcd.setCursor(15, 0);
  if (WiFi.status() == WL_CONNECTED) {
    int rssi = WiFi.RSSI();
    if (rssi >= -55) lcd.write(3);
    else if (rssi >= -67) lcd.write(2);
    else if (rssi >= -78) lcd.write(1);
    else lcd.write(0);
  } else {
    lcd.write(4);
  }
}

String extractJsonStringField(const String& payload, const String& key) {
  int keyIdx = payload.indexOf("\"" + key + "\"");
  if (keyIdx == -1) return "";
  int colonIdx = payload.indexOf(":", keyIdx + key.length() + 2);
  if (colonIdx == -1) return "";
  int firstQuote = payload.indexOf("\"", colonIdx + 1);
  if (firstQuote == -1) return "";
  int secondQuote = payload.indexOf("\"", firstQuote + 1);
  if (secondQuote == -1) return "";
  String val = payload.substring(firstQuote + 1, secondQuote);
  val.trim();
  return val;
}

bool isNewerVersion(String remoteVer, String localVer) {
  if (remoteVer.startsWith("v") || remoteVer.startsWith("V")) remoteVer.remove(0, 1);
  if (localVer.startsWith("v") || localVer.startsWith("V")) localVer.remove(0, 1);
  if (remoteVer.length() == 0 || remoteVer == localVer) return false;

  int rStart = 0, lStart = 0;
  while (rStart < (int)remoteVer.length() || lStart < (int)localVer.length()) {
    int rDot = remoteVer.indexOf('.', rStart);
    int lDot = localVer.indexOf('.', lStart);
    int rNum = (rStart < (int)remoteVer.length())
                 ? remoteVer.substring(rStart, rDot == -1 ? remoteVer.length() : rDot).toInt()
                 : 0;
    int lNum = (lStart < (int)localVer.length())
                 ? localVer.substring(lStart, lDot == -1 ? localVer.length() : lDot).toInt()
                 : 0;
    if (rNum > lNum) return true;
    if (rNum < lNum) return false;
    rStart = (rDot == -1) ? remoteVer.length() : rDot + 1;
    lStart = (lDot == -1) ? localVer.length() : lDot + 1;
  }
  return false;
}

void checkBootAutoUpdate() {
  if (!autoUpdateOnBoot) return;

  // Wait up to 8s only while an active saved-Wi-Fi connection attempt is in progress
  unsigned long wifiWaitStart = millis();
  while (WiFi.status() != WL_CONNECTED && isConnecting && (millis() - wifiWaitStart < 8000)) {
    checkWifiStatus();
    smartDelay(100);
  }

  // Exit immediately if offline or no saved network connected
  if (WiFi.status() != WL_CONNECTED) return;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Checking Update.");
  lcd.setCursor(0, 1);
  lcd.print("v" FIRMWARE_VERSION " ...");
  const unsigned long checkDeadline = millis() + 6000; // Hard 6-second limit for network check

  WiFiClientSecure client;
  client.setInsecure();
  client.setTimeout(3); // 3-second TLS/socket timeout (in seconds)

  String latestVersion = "";
  HTTPClient http;
  http.setConnectTimeout(3000);
  http.setTimeout(3000);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

  // 1. Try manifest.json first
  String manifestUrl = "https://github.com/Cadlaxa/Braillify/releases/latest/download/manifest.json";
  if (http.begin(client, manifestUrl)) {
    http.addHeader("User-Agent", "Braillify-ESP32");
    dnsServer.processNextRequest();
    server.handleClient();
    int code = http.GET();
    dnsServer.processNextRequest();
    server.handleClient();
    if (code == HTTP_CODE_OK) {
      latestVersion = extractJsonStringField(http.getString(), "version");
    }
    http.end();
  }

  // 2. Only try GitHub Releases API fallback if we still have time remaining before deadline
  if (latestVersion.length() == 0 && millis() < checkDeadline) {
    String apiUrl = "https://api.github.com/repos/Cadlaxa/Braillify/releases/latest";
    if (http.begin(client, apiUrl)) {
      http.addHeader("User-Agent", "Braillify-ESP32");
      if (http.GET() == HTTP_CODE_OK) {
        latestVersion = extractJsonStringField(http.getString(), "tag_name");
      }
      http.end();
    }
  }

  if (latestVersion.startsWith("v") || latestVersion.startsWith("V")) {
    latestVersion = latestVersion.substring(1);
  }

  // Abort if offline/timed out or no newer version is confirmed
  if (!isNewerVersion(latestVersion, FIRMWARE_VERSION)) {
    lcd.clear();
    return;
  }

  String scrollMsg = "    v" + latestVersion + " Ready! ENTER=Update, SPACE=Cancel    ";
  int scrollIdx = 0;
  unsigned long lastScrollMs = 0;
  unsigned long promptStartMs = millis();
  const unsigned long PROMPT_TIMEOUT_MS = 10000; // 10-second prompt timeout
  char prevHeldKey = NO_KEY;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Update v" + latestVersion);

  while (millis() - promptStartMs < PROMPT_TIMEOUT_MS) {
    dnsServer.processNextRequest();
    server.handleClient();

    if (millis() - lastScrollMs >= 280) {
      lastScrollMs = millis();
      String window = scrollMsg.substring(scrollIdx, scrollIdx + 16);
      lcd.setCursor(0, 1);
      lcd.print(window);

      scrollIdx++;
      if (scrollIdx > (int)scrollMsg.length() - 16) {
        scrollIdx = 0;
      }
    }

    char key = getHeldKey();
    if (key != NO_KEY && key != prevHeldKey) {
      prevHeldKey = key;
      if (key == '#') {
        otaStartTone();
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Starting Update ");
        lcd.setCursor(0, 1);
        lcd.print("Please wait...  ");
        updateFirmwareFromGitHub("");
        return;
      } else if (key == '0') {
        sound(600, 80);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Update Cancelled");
        smartDelay(800);
        return;
      }
    } else if (key == NO_KEY) {
      prevHeldKey = NO_KEY;
    }

    delay(15);
  }

  lcd.clear();
}

void redrawLCDLine() {
  lcdBannerLine0 = "";
  lcdBannerLine1 = "";

  if (showBrailleLcd && !hasSelection()) {
    std::vector<BrailleDisplayCell> stream;
    int dispCursor = 0;
    buildBrailleDisplayStream(stream, dispCursor);

    if (brailleBits > 0) {
      stream.insert(stream.begin() + dispCursor, {'_', brailleBits});
    }

    int dispStart = windowStart;
    if (dispCursor < dispStart + 1) dispStart = dispCursor - 1;
    if (dispCursor >= dispStart + 15) dispStart = dispCursor - 14;
    if (dispStart < 0) dispStart = 0;

    // Row 0: 16-char text + trigger window
    lcd.setCursor(0, 0);
    String topLine = "";
    uint8_t rowBits[16];
    for (int i = 0; i < 16; i++) {
      int idx = dispStart + i;
      if (idx < (int)stream.size()) {
        topLine += stream[idx].ch;
        rowBits[i] = stream[idx].bits;
      } else {
        topLine += ' ';
        rowBits[i] = 0;
      }
    }
    lcd.print(topLine);

    // Prioritize 8 hardware CGRAM slots around the cursor
    uint8_t usedBits[8];
    int slotCount = 0;
    int curCol = constrain(dispCursor - dispStart, 0, 15);

    auto assignSlot = [&](uint8_t bits) {
      if (bits == 0 || slotCount >= 8) return;
      for (int s = 0; s < slotCount; s++) {
        if (usedBits[s] == bits) return;
      }
      uint8_t glyph[8];
      buildBrailleGlyph(bits, glyph);
      lcd.createChar(slotCount, glyph);
      usedBits[slotCount++] = bits;
    };

    for (int i = curCol; i >= 0; i--) assignSlot(rowBits[i]);
    for (int i = curCol + 1; i < 16; i++) assignSlot(rowBits[i]);

    // Row 1: 6-dot Braille patterns
    for (int i = 0; i < 16; i++) {
      uint8_t bits = rowBits[i];
      lcd.setCursor(i, 1);
      if (bits == 0) {
        lcd.print(' ');
        continue;
      }
      int slot = -1;
      for (int s = 0; s < slotCount; s++) {
        if (usedBits[s] == bits) { slot = s; break; }
      }
      if (slot != -1) lcd.write((uint8_t)slot);
      else lcd.print((bits & (bits - 1)) ? ':' : '.');
    }
    lcd.setCursor(curCol, 0);
  } else if (hasSelection()) {
    int lcdCur = cursorPos - windowStart;
    if (selectStart >= windowStart && selectStart <= cursorPos) lcdCur++;
    if (selectEnd >= windowStart && selectEnd < cursorPos) lcdCur++;
    lcd.setCursor(constrain(lcdCur, 0, 15), 1);
    int selLen = selectEnd - selectStart;
    String selSub = fullBuffer.substring(selectStart, selectEnd);
    lcd.setCursor(0, 0);
    String l0 = "Sel(" + String(selLen) + "):" + selSub;
    while (l0.length() < 15) l0 += " ";
    if (l0.length() > 15) l0 = l0.substring(0, 15);
    lcd.print(l0);
    updateLCDWifiIcon();

    lcd.setCursor(0, 1);
    String visible = "";
    for (int i = windowStart; i < windowStart + 16 && i <= fullBuffer.length(); i++) {
      if (i == selectStart) visible += "[";
      if (i == selectEnd) visible += "]";
      if (i < fullBuffer.length()) visible += fullBuffer[i];
    }
    while (visible.length() < 16) visible += " ";
    if (visible.length() > 16) visible = visible.substring(0, 16);
    lcd.print(visible);
  } else {
    restoreWifiGlyph();
    updateLCDMode();
    lcd.setCursor(0, 1);
    String visible;
    if (fullBuffer.length() <= windowStart) {
      visible = "";
    } else {
      int end = windowStart + 16;
      if (end > fullBuffer.length()) end = fullBuffer.length();
      visible = fullBuffer.substring(windowStart, end);
    }
    lcd.print(visible);
    for (int i = visible.length(); i < 16; i++) lcd.print(' ');
    lcd.setCursor(getLcdCursor(), 1);
  }
}

void insertAtCursor(char c, byte brailleCell) {
    if (hasSelection()) {
      deleteSelection();
    }
    if (fullBuffer.length() >= MAX_BUFFER) return;
    fullBuffer = fullBuffer.substring(0, cursorPos) + c + fullBuffer.substring(cursorPos);
    for (int i = fullBuffer.length() - 1; i > cursorPos; i--) {
        fullBufferBraille[i] = fullBufferBraille[i - 1];
    }
    if (brailleCell == 0 && c != ' ') {
      brailleCell = charToBraille(c);
    }
    fullBufferBraille[cursorPos] = brailleCell;
    cursorPos++;
    clearSelection();
    scrollWindow();
    redrawLCDLine();
}

void backspaceAtCursor() {
  if (hasSelection()) {
    deleteSelection();
    return;
  }
  if (cursorPos == 0) return;
  fullBuffer = fullBuffer.substring(0, cursorPos - 1) + fullBuffer.substring(cursorPos);
  for (int i = cursorPos - 1; i < fullBuffer.length(); i++) {
    fullBufferBraille[i] = fullBufferBraille[i + 1];
  }
  cursorPos--;
  if (windowStart > 0 && cursorPos < windowStart) windowStart--;
  clearSelection();
  scrollWindow();
  redrawLCDLine();
}

void insertSpaceAtCursor() {
  insertAtCursor(' ', 0);
}

void moveCursorLeft() {
  if (cursorPos > 0) {
      cursorPos--;
      clearSelection();
      scrollWindow();
      redrawLCDLine();
  }
}

void moveCursorRight() {
  if (cursorPos < fullBuffer.length()) {
      cursorPos++;
      clearSelection();
      scrollWindow();
      redrawLCDLine();
  }
}

void cycleMode() {
  if (currentMode == AUTO) currentMode = TEXT;
  else if (currentMode == TEXT) currentMode = SPECIAL;
  else if (currentMode == SPECIAL) currentMode = NUMBER;
  else if (currentMode == NUMBER) currentMode = AUTO;
  else currentMode = AUTO;

  autoSubMode = TEXT;
  nextCapital = false; capsLock = false; dot6PressedOnce = false;
  nextNumber = false; numberLock = false; numPressedOnce = false;
  nextSpecial = false; specialLock = false; specialPressedOnce = false;
  nextText = false; textLock = false; textPressedOnce = false;
  pendingSymbolPrefix = 0;

  clearTempIndicator();
  updateLCDMode();
}

void updateLCDMode() {
  if (showBrailleLcd) {
    redrawLCDLine();
    return;
  }
  lcd.setCursor(0,0);
  switch(currentMode) {
    case AUTO:
      if (autoSubMode == NUMBER)       lcd.print("Mode:Auto (num)");
      else if (autoSubMode == SPECIAL) lcd.print("Mode:Auto (spe)");
      else                             lcd.print("Mode: Auto     ");
      break;
    case TEXT:    lcd.print("Mode: Text     "); break;
    case NUMBER:  lcd.print("Mode: Number   "); break;
    case SPECIAL: lcd.print("Mode: Special  "); break;
  }
  updateLCDWifiIcon();
}

void setupLittleFS() {
    if (!LittleFS.begin(true)) {
        logSerial("LittleFS Mount Failed! Attempting force format...");
        if (LittleFS.format()) {
            logSerial("LittleFS formatted successfully.");
            if (LittleFS.begin(true)) {
                logSerial("LittleFS mounted after formatting!");
                return;
            }
        }
        logSerial("Error: Failed to initialize LittleFS!");
    } else {
        logSerial("LittleFS mounted successfully.");
    }
}

void saveLineToEEPROM() {
    String checkText = fullBuffer;
    checkText.trim();
    if (checkText.length() == 0) {
        lcd.setCursor(0, 0);
        showLcdBanner("Nothing to Save ", "Buffer is Empty ", 1200);
        errorTone();
        smartDelay(1000);
        updateLCDMode();
        lcd.setCursor(getLcdCursor(), 1);
        return;
    }

    File file = LittleFS.open("/buffer.txt", FILE_WRITE);
    if (file) {
        file.print(fullBuffer);
        file.close();
        logSerialf("[MEM] Saved %d chars to /buffer.txt", fullBuffer.length());
    } else {
        logSerial("Failed to open file for writing");
        return;
    }

    lcd.setCursor(0, 0);
    lcd.print("Saved to MEMORY ");
    saveTone();

    int barWidth = 16;
    int speed = 10;
    for (int i = 0; i <= barWidth; i++) {
        lcd.setCursor(0, 1);
        for (int j = 0; j < barWidth; j++) {
            if (j <= i) lcd.print("#");
            else lcd.print(" ");
        }
        smartDelay(speed);
    }
    scrollWindow();
    redrawLCDLine();
    updateLCDMode();
}

void loadLineFromEEPROM() {
    String loaded = "";
    if (LittleFS.exists("/buffer.txt")) {
        File file = LittleFS.open("/buffer.txt", FILE_READ);
        if (file) {
            loaded = file.readString();
            file.close();
        }
    }

    while (loaded.endsWith(" ")) loaded.remove(loaded.length() - 1);
    if (loaded.length() == 0) {
        lcd.setCursor(0, 0);
        lcd.print("No Save Text!   ");
        errorTone();
        smartDelay(1000);
        updateLCDMode();
        lcd.setCursor(getLcdCursor(), 1);
        return;
    }

    pushUndoState();
    clearSelection();

    lcd.setCursor(0, 0);
    lcd.print("Appended MEMORY ");
    loadTone();

    int barWidth = 16;
    int speed = 10;
    for (int i = 0; i <= barWidth; i++) {
        lcd.setCursor(0, 1);
        for (int j = 0; j < barWidth; j++) {
            if (j <= i) lcd.print("#");
            else lcd.print(" ");
        }
        smartDelay(speed);
    }

    String chunk = "";
    if (fullBuffer.length() > 0 && cursorPos > 0 && fullBuffer[cursorPos - 1] != ' ') {
        chunk += ' ';
    }
    chunk += loaded;
    chunk += ' ';

    int oldLen = fullBuffer.length();
    int insertLen = chunk.length();
    if (oldLen + insertLen >= MAX_BUFFER) {
        insertLen = MAX_BUFFER - 1 - oldLen;
        if (insertLen <= 0) return;
        chunk = chunk.substring(0, insertLen);
    }

    fullBuffer = fullBuffer.substring(0, cursorPos) + chunk + fullBuffer.substring(cursorPos);
    cursorPos += insertLen;
    logSerialf("[MEM] Loaded %d chars from /buffer.txt", loaded.length());
    recomputeBufferBraille();

    scrollWindow();
    redrawLCDLine();
    updateLCDMode();
    lcd.setCursor(getLcdCursor(), 1);
}

struct UEBContraction {
    byte prefixDots;
    const char letters[8];
    const char contraction[16];
};

const UEBContraction uebContractions[] = {
  {0, " ab", " about"}, {0, "abv", "above"}, {0, "acc", "according"}, {0, "acr", "across"},
  {0, "adm", "administration"}, {0, " af", " after"}, {0, "afn", "afternoon"}, {0, "afw", "afterward"},
  {0, " ag", " again"}, {12, "agst", "against"}, {0, " alm", " almost"}, {0, "alr", "already"},
  {57, "alth", "although"}, {0, "altg", "altogether"}, {0, "alw", "always"}, {0, " z", " as"},

  {6, "bb", "be"}, {6, "bbc", "because"}, {6, "bbf", "before"}, {6, "bbh", "behind"},
  {6, "bbl", "below"}, {6, "bbn", "beneath"}, {6, "bbs", "beside"}, {6, "bbt", "between"},
  {6, "bby", "beyond"}, {0, " bl", " blind"}, {0, "brl", "braille"}, {0, " b", " but"},

  {0, " c", " can"}, {16, ">ch", "character"}, {33, " ch", " child"}, {33, "chn", "children"},
  {18, "cccv", "conceive"}, {18, "cccvg", "conceiving"}, {0, "cd", "could"},

  {16, ">d", "day"}, {0, "dcv", "deceive"}, {0, "dcvg", "deceiving"}, {0, "dcl", "declare"},
  {0, "dclg", "declaring"}, {0, " d", " do"},

  {0, "ei", "either"}, {34, " en", " enough"}, {16, ">e", "ever"},

  {16, ">f", "father"}, {12, "fst", "first"}, {0, "fr", "friend"}, {0, " f", " from"},

  {0, " g", " go"}, {0, " gd", " good"}, {0, "grt", "great"},

  {0, " h", " have"}, {16, ">h", "here"}, {59, "herf", "herself"}, {0, "hmf", "himself"},
  {38, " in", " his"},

  {0, "imm", "immediate"}, {0, " x", " it"}, {0, " xs", " its"}, {0, "xf", "itself"},

  {0, " j", "just"}, {16, ">k", "know"}, {0, " k", " knowledge"},

  {0, "lr", "letter"}, {0, " l", " like"}, {0, " ll", " little"}, {16, ">l", "lord"},

  {0, " m", " more"}, {16, ">m", "mother"}, {33, "mch", "much"}, {12, "mst", "must"},
  {0, "myf", "myself"},

  {16, ">n", "name"}, {0, "nec", "necessary"}, {0, "nei", "neither"}, {0, " n", " not"},

  {16, ">o", "one"}, {16, ">of", "oneself"}, {0, " m", " more"}, {51, " >ou", " ought"},
  {40, "-d", "ound"}, {40, "-t", "ount"}, {40, "-e", "ance"}, {40, "-n", "sion"}, {40, "-s", "less"},
  {48, ">e", "ence"}, {48, ">g", "ong"}, {48, ">l", "ful"}, {48, ">n", "tion"}, {48, ">t", "ment"}, {48, ">s", "ness"}, {48, ">y", "ity"},
  {51, "ourvs", "ourselves"}, {51, " ou", " out"},

  {0, "pd", "paid"}, {0, " p", " people"}, {59, "percv", "perceive"}, {59, "percvg", "perceiving"},
  {59, "perh", "perhaps"},

  {16, ">q", "question"}, {0, "qk", "quick"}, {0, " q", " quite"},

  {0, " r", " rather"}, {0, "rcv", "receive"}, {0, "rcvg", "receiving"}, {0, "rjc", "rejoice"},
  {0, "rjcg", "rejoicing"}, {16, ">r", "right"},

  {0, "sd", "said"}, {41, " sh", " shall"}, {0, " s", " so"}, {16, ">s", "some"},
  {12, " st", " still"}, {33, "sch", "such"},

  {0, " t", " that"}, {46, "themvs", "themselves"}, {16, ">the", "there"}, {57, " th", " this"},
  {24, "-th", "those"}, {16, ">th", "through"}, {57, "thyf", "thyself"}, {16, ">t", "time"},
  {0, "td", "today"}, {0, "tgr", "together"}, {0, "tm", "tomorrow"}, {0, "tn", "tonight"},

  {16, ">u", "under"}, {0, " u", " us"},

  {0, " v", " very"},

  {52, " by", " was"}, {54, " gg", " were"}, {16, ">wh", "where"}, {49, " wh", " which"},
  {0, " w", " will"}, {16, ">w", "work"}, {0, "wd", "would"},

  {0, " y", " you"}, {16, ">y", "young"}, {0, "yr", "your"}, {0, "yrf", "yourself"},
  {0, "yrvs", "yourselves"},
};

struct UebSymbolPair {
  byte prefix;
  byte cell;
  const char* output;
};

const UebSymbolPair uebSymbolPairs[] = {
  // Dot 4 (8) prefix -> Angle brackets & currency/symbols
  {8,  35, "<"},   // opening angle bracket <
  {8,  28, ">"},   // closing angle bracket >
  {8,  1,  "@"},   // @ sign
  {8,  14, "$"},   // dollar $
  {8,  47, "&"},   // ampersand &

  // Dot 5 (16) prefix -> Round parentheses & math operators
  {16, 35, "("},   // opening round parenthesis (
  {16, 28, ")"},   // closing round parenthesis )
  {16, 36, "-"},   // dash / minus -
  {16, 22, "+"},   // plus +
  {16, 38, "x"},   // multiplication x
  {16, 12, "/"},   // division /
  {16, 54, "="},   // equals =
  {16, 20, "*"},   // asterisk *

  // Dots 4-6 (40) prefix -> Square brackets & percent/underscore
  {40, 35, "["},   // opening square bracket [
  {40, 28, "]"},   // closing square bracket ]
  {40, 36, "_"},   // underscore _
  {40, 52, "%"},   // percent %

  // Dots 4-5-6 (56) prefix -> Curly brackets, slashes, hashtag
  {56, 35, "{"},   // opening curly bracket {
  {56, 28, "}"},   // closing curly bracket }
  {56, 12, "/"},   // forward slash /
  {56, 33, "\\"},  // backward slash \
  {56, 57, "#"}    // hashtag #
};
const int uebSymbolPairCount = sizeof(uebSymbolPairs) / sizeof(uebSymbolPairs[0]);

String lookupUebSymbolPair(byte prefix, byte cell) {
  for (int i = 0; i < uebSymbolPairCount; i++) {
    if (uebSymbolPairs[i].prefix == prefix && uebSymbolPairs[i].cell == cell) {
      return String(uebSymbolPairs[i].output);
    }
  }
  return "";
}

const int contractionCount = sizeof(uebContractions)/sizeof(uebContractions[0]);

int encodeUebAbbrToCells(const String& rawLetters, byte prefixDots, byte* outCells, int maxCells) {
  String pat = rawLetters;
  pat.trim();
  if (pat.length() == 0 || maxCells <= 0) return 0;

  int count = 0;
  if (prefixDots == 24) { // Dots 4-5 prefix (e.g., -th = those)
    if (count < maxCells) outCells[count++] = 24;
    if (count < maxCells) outCells[count++] = 57;
    return count;
  }
  if (prefixDots == 40 || prefixDots == 48) { // Final-letter groupsigns (- or >)
    if (count < maxCells) outCells[count++] = prefixDots;
    if (pat.length() >= 2 && count < maxCells) {
      outCells[count++] = charToBraille(pat[1]);
    }
    return count;
  }

  // Whole-word lower wordsigns
  if (pat == "en") { outCells[0] = 34; return 1; }
  if (pat == "in") { outCells[0] = 38; return 1; }
  if (pat == "by") { outCells[0] = 52; return 1; }

  int pos = 0;
  if (pat[0] == '>') {
    if (count < maxCells) outCells[count++] = 16; // Dot 5 indicator
    pos = 1;
  }

  while (pos < (int)pat.length() && count < maxCells) {
    String rem = pat.substring(pos);
    if (rem.startsWith("the"))      { outCells[count++] = 46; pos += 3; }
    else if (rem.startsWith("ch"))  { outCells[count++] = 33; pos += 2; }
    else if (rem.startsWith("th"))  { outCells[count++] = 57; pos += 2; }
    else if (rem.startsWith("sh"))  { outCells[count++] = 41; pos += 2; }
    else if (rem.startsWith("wh"))  { outCells[count++] = 49; pos += 2; }
    else if (rem.startsWith("ou"))  { outCells[count++] = 51; pos += 2; }
    else if (rem.startsWith("er"))  { outCells[count++] = 59; pos += 2; }
    else if (rem.startsWith("st"))  { outCells[count++] = 12; pos += 2; }
    else if (rem.startsWith("bb"))  { outCells[count++] = 6;  pos += 2; }
    else if (rem.startsWith("cc"))  { outCells[count++] = 18; pos += 2; }
    else if (rem.startsWith("gg"))  { outCells[count++] = 54; pos += 2; }
    else {
      outCells[count++] = charToBraille(pat[pos]);
      pos += 1;
    }
  }
  return count;
}

void recomputeBufferBraille() {
  int len = fullBuffer.length();
  if (len > MAX_BUFFER) len = MAX_BUFFER;

  // Baseline Grade 1 mapping
  for (int i = 0; i < len; i++) {
    fullBufferBraille[i] = charToBraille(fullBuffer[i]);
  }
  if (contractionMode == 2) return; // Grade 1: Uncontracted

  int i = 0;
  while (i < len) {
    while (i < len && fullBuffer[i] == ' ') i++;
    if (i >= len) break;

    int wStart = i;
    while (i < len && fullBuffer[i] != ' ') i++;
    int wEnd = i;

    // Trim leading/trailing punctuation from the word token
    int coreStart = wStart;
    int coreEnd = wEnd;
    while (coreStart < coreEnd && !isAlphaNumeric(fullBuffer[coreStart])) coreStart++;
    while (coreEnd > coreStart && !isAlphaNumeric(fullBuffer[coreEnd - 1])) coreEnd--;

    int coreLen = coreEnd - coreStart;
    if (coreLen <= 0) continue;

    bool hasAdjacentPunct = (coreStart > wStart || coreEnd < wEnd);
    String lowerWord = fullBuffer.substring(coreStart, coreEnd);
    lowerWord.toLowerCase();

    byte cells[16];
    int cellCount = 0;
    int targetStart = coreStart;
    int targetLen = coreLen;

    if (contractionMode == 0) {
      // 1. Check UEB strong wordsigns (and, for, of, the, with)
      if (lowerWord == "and")       { cells[0] = 47; cellCount = 1; }
      else if (lowerWord == "for")  { cells[0] = 63; cellCount = 1; }
      else if (lowerWord == "of")   { cells[0] = 55; cellCount = 1; }
      else if (lowerWord == "the")  { cells[0] = 46; cellCount = 1; }
      else if (lowerWord == "with") { cells[0] = 62; cellCount = 1; }

      // 2. Check UEB whole-word and final-letter contractions
      if (cellCount == 0) {
        for (int c = 0; c < contractionCount; c++) {
          uint8_t prefixDots = *(const uint8_t*)&uebContractions[c];
          String fullWord = String(uebContractions[c].contraction);
          fullWord.trim();

          if (prefixDots == 40 || prefixDots == 48) {
            if (lowerWord.length() > fullWord.length() && lowerWord.endsWith(fullWord)) {
              targetStart = coreEnd - fullWord.length();
              targetLen = fullWord.length();
              cellCount = encodeUebAbbrToCells(uebContractions[c].letters, prefixDots, cells, 16);
              break;
            }
          } else if (lowerWord == fullWord) {
            // UEB Rule 10.6.1: Lower wordsigns (be, enough, his, was, were) cannot touch punctuation
            bool isLowerWordsign = (fullWord == "be" || fullWord == "enough" ||
                                    fullWord == "his" || fullWord == "was" || fullWord == "were");
            if (isLowerWordsign && hasAdjacentPunct) {
              continue;
            }
            cellCount = encodeUebAbbrToCells(uebContractions[c].letters, prefixDots, cells, 16);
            break;
          }
        }
      }

      // 3. Check UEB -ing final groupsign
      if (cellCount == 0 && lowerWord.length() > 3 && lowerWord.endsWith("ing")) {
        targetStart = coreEnd - 3;
        targetLen = 3;
        cells[0] = 44;
        cellCount = 1;
      }
    } else if (contractionMode == 1) {
      // Filipino Grade 2 contractions
      for (int c = 0; c < filipinoContractionCount; c++) {
        if (lowerWord == filipinoContractions[c].full) {
          const char* abbr = filipinoContractions[c].abbr;
          int aLen = strlen(abbr);
          for (int k = 0; k < aLen && k < 16; k++) {
            cells[cellCount++] = charToBraille(abbr[k]);
          }
          break;
        }
      }
    }

    if (cellCount > 0 && cellCount <= targetLen) {
      for (int k = 0; k < targetLen; k++) {
        fullBufferBraille[targetStart + k] = (k < cellCount) ? cells[k] : 0;
      }
    }
  }
}

void handleSpaceKeyDirect() {
    if (fullBuffer.length() == 0 || cursorPos == 0) return;

    int wordStart = cursorPos - 1;
    while (wordStart >= 0 && fullBuffer[wordStart] != ' ') {
        wordStart--;
    }
    wordStart++;

    if (cursorPos <= wordStart) return;

    // UEB rule: opening quote (cell 52) at start of word when followed by letters ("washello" -> "\"hello")
    if (cursorPos - wordStart > 3 && fullBufferBraille[wordStart] == 52) {
        String prefixCheck = fullBuffer.substring(wordStart, wordStart + 3);
        prefixCheck.toLowerCase();
        if (prefixCheck == "was") {
            pushUndoState();
            int oldTailLen = fullBuffer.length() - (wordStart + 3);
            if (oldTailLen > 0 && wordStart + 1 + oldTailLen < MAX_BUFFER) {
                memmove(&fullBufferBraille[wordStart + 1], &fullBufferBraille[wordStart + 3], oldTailLen * sizeof(fullBufferBraille[0]));
            }
            fullBuffer = fullBuffer.substring(0, wordStart) + "\"" + fullBuffer.substring(wordStart + 3);
            fullBufferBraille[wordStart] = 52;
            cursorPos -= 2;
        }
    }

    // UEB rule: middle-only lower groupsigns (ff, dd, ea, bb, cc) at the end of a word become punctuation (!, ., ,, ;, :)
    if (cursorPos - wordStart > 2) {
        byte endCell = fullBufferBraille[cursorPos - 1];
        char endPunct = 0;
        if (endCell == 22 && fullBuffer.substring(cursorPos - 2, cursorPos).equalsIgnoreCase("ff")) endPunct = '!';
        else if (endCell == 50 && fullBuffer.substring(cursorPos - 2, cursorPos).equalsIgnoreCase("dd")) endPunct = '.';
        else if (endCell == 2 && fullBuffer.substring(cursorPos - 2, cursorPos).equalsIgnoreCase("ea")) endPunct = ',';
        else if (endCell == 6 && fullBuffer.substring(cursorPos - 2, cursorPos).equalsIgnoreCase("bb")) endPunct = ';';
        else if (endCell == 18 && fullBuffer.substring(cursorPos - 2, cursorPos).equalsIgnoreCase("cc")) endPunct = ':';

        if (endPunct != 0) {
            pushUndoState();
            int oldTailLen = fullBuffer.length() - cursorPos;
            int newCursor = cursorPos - 1;
            if (oldTailLen > 0 && newCursor + oldTailLen < MAX_BUFFER) {
                memmove(&fullBufferBraille[newCursor], &fullBufferBraille[cursorPos], oldTailLen * sizeof(fullBufferBraille[0]));
            }
            fullBuffer = fullBuffer.substring(0, cursorPos - 2) + String(endPunct) + fullBuffer.substring(cursorPos);
            fullBufferBraille[cursorPos - 2] = endCell;
            cursorPos = newCursor;
        }
    }

    if (contractionMode == 2) return; // Grade 1: Uncontracted spelling

    String targetWord = fullBuffer.substring(wordStart, cursorPos);
    String lowerWord = targetWord;
    lowerWord.toLowerCase();

    String replacement = "";
    int replaceOffset = 0;

    if (contractionMode == 0) {
        for (int i = 0; i < contractionCount; i++) {
            uint8_t prefixDots = *(const uint8_t*)&uebContractions[i];
            String pattern = String(uebContractions[i].letters);
            pattern.trim();

            if (prefixDots == 40 || prefixDots == 48) {
                // Final-letter groupsign (- or >): must follow at least 1 letter
                if (lowerWord.length() > pattern.length() && lowerWord.endsWith(pattern)) {
                    replacement = String(uebContractions[i].contraction);
                    replacement.trim();
                    replaceOffset = lowerWord.length() - pattern.length();
                    break;
                }
            } else {
                // Whole-word or Dot-5 (16) initial-letter contraction
                if (lowerWord == pattern) {
                    replacement = String(uebContractions[i].contraction);
                    replacement.trim();
                    replaceOffset = 0;
                    break;
                }
            }
        }
    } else if (contractionMode == 1) {
        for (int i = 0; i < filipinoContractionCount; i++) {
            if (lowerWord == filipinoContractions[i].abbr) {
                replacement = String(filipinoContractions[i].full);
                replaceOffset = 0;
                break;
            }
        }
    }

    if (replacement.length() > 0) {
        pushUndoState();

        String matchedPart = targetWord.substring(replaceOffset);
        bool allUpper = true;
        bool firstUpper = (matchedPart.length() > 0 && matchedPart[0] >= 'A' && matchedPart[0] <= 'Z');
        for (int k = 0; k < matchedPart.length(); k++) {
            if (!(matchedPart[k] >= 'A' && matchedPart[k] <= 'Z')) { allUpper = false; break; }
        }

        if (allUpper) {
            replacement.toUpperCase();
        } else if (firstUpper) {
            replacement[0] = toupper(replacement[0]);
        }

        int replaceStart = wordStart + replaceOffset;
        int oldTailLen = fullBuffer.length() - cursorPos;
        int newTailStart = replaceStart + replacement.length();

        if (oldTailLen > 0 && newTailStart + oldTailLen < 4096) {
            memmove(&fullBufferBraille[newTailStart], &fullBufferBraille[cursorPos], oldTailLen * sizeof(fullBufferBraille[0]));
        }

        fullBuffer = fullBuffer.substring(0, replaceStart) + replacement + fullBuffer.substring(cursorPos);
        cursorPos = newTailStart;
        ::hasContraction = true;
    }
    recomputeBufferBraille();
}

void applyBrightness(int percent) {
  lcdBrightness = constrain(percent, 0, 100);
  int duty = map(lcdBrightness, 0, 100, 0, 255);
  ledcWrite(1, duty);
  if (lcdBrightness == 0) lcd.noBacklight();
  else lcd.backlight();
}

void startUP() {
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("   Braillify   ");
  startupTone();

  int barWidth = 16;
  int speed = 65;
  for (int i = 0; i <= barWidth; i++) {
      lcd.setCursor(0, 1);
      for (int j = 0; j < barWidth; j++) {
          if (j <= i) lcd.print("#");
          else lcd.print(" ");
      }
      smartDelay(speed);
  }

  updateLCDMode();
  scrollWindow();
  redrawLCDLine();
}

struct WifiCred {
  String ssid;
  String pass;
};
std::vector<WifiCred> knownWifis;

void loadSecurityPreferences() {
  prefs.begin("settings", true);
  showBrailleLcd = prefs.getBool("brlLcd", false);
  devicePin   = prefs.getString("pin", "");
  secQuestion = prefs.getString("secQ", "");
  secAnswer   = prefs.getString("secA", "");
  prefs.end();
}

bool saveSecurityPreferences(const String& newPin, const String& newQ, const String& newA) {
  if (newPin.length() != 4 || newQ.length() == 0 || newA.length() == 0) return false;

  prefs.begin("settings", false);
  devicePin = newPin;
  secQuestion = newQ;
  secAnswer = newA;
  
  prefs.putString("pin", devicePin);
  prefs.putString("secQ", secQuestion);
  prefs.putString("secA", secAnswer);
  prefs.end();
  return true;
}

void handleApiVerifyPin() {
  loadSecurityPreferences();
  if (devicePin.length() == 0) {
    server.send(200, "application/json", "{\"status\":\"success\",\"msg\":\"Connected to Braillify!\"}");
    return;
  }
  if (server.hasArg("pin")) {
    if (server.arg("pin") == devicePin) {
      wakeLcdOnActivity();
      String msg = server.hasArg("msg") ? server.arg("msg") : "Device Connected";
      String sub = server.hasArg("sub") ? server.arg("sub") : "Web App Linked  ";
      logSerial("[SEC] PIN verified from Web UI");
      connectionTone();
      showLcdBanner(msg, sub, 2000);
      server.send(200, "application/json", "{\"status\":\"success\",\"msg\":\"Connected to Braillify!\"}");
      return;
    }
  }
  logSerial("[SEC] Failed PIN verification attempt");
  server.send(401, "application/json", "{\"status\":\"error\",\"msg\":\"Incorrect PIN\"}");
}

void handleApiGetSecQuestion() {
  loadSecurityPreferences();
  String json = "{\"question\":\"" + escapeJsonString(secQuestion) + "\"}";
  server.send(200, "application/json", json);
}

void handleApiResetPin() {
  if (server.hasArg("answer") && server.hasArg("newPin")) {
    loadSecurityPreferences();
    
    String ans = server.arg("answer");
    String newPin = server.arg("newPin");
    
    ans.trim();
    ans.toLowerCase();
    String storedAns = secAnswer;
    storedAns.trim();
    storedAns.toLowerCase();

    if (ans == storedAns && newPin.length() == 4) {
      if (saveSecurityPreferences(newPin, secQuestion, secAnswer)) {
        logSerial("[SEC] Device PIN reset via security question");
        connectionTone();
        server.send(200, "application/json", "{\"status\":\"success\",\"msg\":\"PIN reset successfully!\"}");
        return;
      }
    }
  }
  logSerial("[SEC] Failed PIN reset attempt");
  server.send(400, "application/json", "{\"status\":\"error\",\"msg\":\"Invalid security answer or PIN format\"}");
}

void handleApiSaveSecurity() {
  loadSecurityPreferences();
  if (devicePin.length() == 4 && !isAuthorized()) {
    server.send(401, "application/json", "{\"status\":\"error\",\"msg\":\"Unauthorized\"}");
    return;
  }

  String targetPin = server.hasArg("newPin") ? server.arg("newPin") : (server.hasArg("pin") ? server.arg("pin") : "");

  if (targetPin.length() == 4 && server.hasArg("secQ") && server.hasArg("secA")) {
    if (saveSecurityPreferences(targetPin, server.arg("secQ"), server.arg("secA"))) {
      logSerial("[SEC] Security PIN and recovery question updated");
      server.send(200, "application/json", "{\"status\":\"success\",\"msg\":\"Security preferences saved!\"}");
      successTone();
      return;
    }
  }

  server.send(400, "application/json", "{\"status\":\"error\",\"msg\":\"Invalid PIN or security fields\"}");
}

void appendLogBuffer(const String &line) {
  Serial.println(line);
  serialLogBuffer += line + "\n";
  if (serialLogBuffer.length() > MAX_LOG_BUFFER_SIZE) {
    serialLogBuffer.remove(0, serialLogBuffer.length() - MAX_LOG_BUFFER_SIZE);
  }
}

void logSerial(const String &msg) {
  char ts[16];
  unsigned long now = millis();
  snprintf(ts, sizeof(ts), "[%lu.%lus] ", now / 1000, (now % 1000) / 100);
  appendLogBuffer(String(ts) + msg);
}

void logSerialf(const char *format, ...) {
  char buf[256];
  va_list args;
  va_start(args, format);
  vsnprintf(buf, sizeof(buf), format, args);
  va_end(args);

  String msg(buf);
  msg.trim();
  logSerial(msg);
}

String readJsonStringFromStream(WiFiClient* stream, int maxLen) {
  String out = "";
  out.reserve(min(maxLen, 128));
  unsigned long start = millis();
  while (millis() - start < 4000) {
    if (!stream->available()) {
      if (!stream->connected()) break;
      delay(1);
      continue;
    }
    start = millis();
    char c = (char)stream->read();
    if (c == '"') break;
    if (c == '\\') {
      while (!stream->available() && stream->connected() && millis() - start < 1000) delay(1);
      if (!stream->available()) break;
      char esc = (char)stream->read();
      if (esc == 'n') c = '\n';
      else if (esc == 'r') c = '\r';
      else if (esc == 't') c = '\t';
      else c = esc;
    }
    if ((int)out.length() < maxLen) {
      out += c;
    }
  }
  return out;
}

void handleApiGithubReleases() {
  if (!isAuthorized()) {
    server.send(401, "application/json", "{\"error\":\"Unauthorized\"}");
    return;
  }
  if (WiFi.status() != WL_CONNECTED) {
    server.send(503, "application/json", "{\"error\":\"ESP32 is not connected to Wi-Fi\"}");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();
  client.setTimeout(6);

  HTTPClient http;
  http.useHTTP10(true);
  http.setConnectTimeout(5000);
  http.setTimeout(6000);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

  String apiUrl = "https://api.github.com/repos/Cadlaxa/Braillify/releases?per_page=8";
  if (!http.begin(client, apiUrl)) {
    server.send(502, "application/json", "{\"error\":\"Failed to connect to GitHub\"}");
    return;
  }
  http.addHeader("User-Agent", "Braillify-ESP32");
  http.addHeader("Accept", "application/vnd.github+json");

  int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    http.end();
    server.send(502, "application/json", "{\"error\":\"GitHub API HTTP " + String(httpCode) + "\"}");
    return;
  }

  WiFiClient* stream = http.getStreamPtr();
  String outJson = "[";
  int emittedCount = 0;

  bool isObjStack[16] = { false };
  int depth = -1;
  bool expectingKey = false;
  bool inAssets = false;
  int assetsDepth = -1;
  String currentKey = "";

  String curTag = "", curName = "", curDate = "", curNotes = "", curBinUrl = "", curBinName = "", lastAssetName = "";
  bool curDraft = false;

  auto resetRelease = [&]() {
    curTag = ""; curName = ""; curDate = ""; curNotes = "";
    curBinUrl = ""; curBinName = ""; lastAssetName = "";
    curDraft = false;
  };

  auto flushRelease = [&]() {
    if (!curDraft && curTag.length() > 0 && curBinUrl.length() > 0) {
      if (emittedCount > 0) outJson += ",";
      outJson += "{";
      outJson += "\"tag\":\"" + escapeJsonString(curTag) + "\",";
      outJson += "\"name\":\"" + escapeJsonString(curName.length() > 0 ? curName : curTag) + "\",";
      outJson += "\"date\":\"" + escapeJsonString(curDate) + "\",";
      outJson += "\"notes\":\"" + escapeJsonString(curNotes) + "\",";
      outJson += "\"binUrl\":\"" + escapeJsonString(curBinUrl) + "\",";
      outJson += "\"binName\":\"" + escapeJsonString(curBinName) + "\"";
      outJson += "}";
      emittedCount++;
    }
    resetRelease();
  };

  unsigned long lastDataMs = millis();
  while (millis() - lastDataMs < 5000) {
    if (!stream->available()) {
      if (!stream->connected()) break;
      dnsServer.processNextRequest();
      delay(1);
      continue;
    }
    lastDataMs = millis();
    char c = (char)stream->read();

    if (c == ' ' || c == '\n' || c == '\r' || c == '\t' || c == ':') continue;

    if (c == '{') {
      if (depth < 15) {
        depth++;
        isObjStack[depth] = true;
        expectingKey = true;
        if (depth == 1) resetRelease();
      }
    } else if (c == '[') {
      if (depth < 15) {
        depth++;
        isObjStack[depth] = false;
        expectingKey = false;
        if (depth == 2 && currentKey == "assets") {
          inAssets = true;
          assetsDepth = depth;
        }
      }
    } else if (c == '}' || c == ']') {
      if (c == '}' && depth == 1) flushRelease();
      if (inAssets && depth == assetsDepth) {
        inAssets = false;
        assetsDepth = -1;
      }
      if (depth >= 0) depth--;
      expectingKey = false;
    } else if (c == ',') {
      if (depth >= 0) expectingKey = isObjStack[depth];
    } else if (c == '"') {
      int cap = (depth == 1 && !expectingKey && currentKey == "body") ? 280 : 256;
      String val = readJsonStringFromStream(stream, cap);
      if (expectingKey) {
        currentKey = val;
        expectingKey = false;
      } else {
        if (depth == 1) {
          if (currentKey == "tag_name") curTag = val;
          else if (currentKey == "name") curName = val;
          else if (currentKey == "published_at") curDate = val.substring(0, min(10, (int)val.length()));
          else if (currentKey == "body") curNotes = val;
        } else if (inAssets && depth == 3) {
          if (currentKey == "name") lastAssetName = val;
          else if (currentKey == "browser_download_url") {
            String lower = val;
            lower.toLowerCase();
            if (lower.endsWith(".bin")) {
              curBinUrl = val;
              curBinName = lastAssetName;
            }
          }
        }
      }
    } else if (depth == 1 && !expectingKey && currentKey == "draft" && c == 't') {
      curDraft = true;
    }
  }

  http.end();
  outJson += "]";
  logSerialf("[OTA] Fetched %d GitHub releases for UI", emittedCount);
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", outJson);
}

void handleApiFactoryReset() {
  loadSecurityPreferences();
  if (server.hasArg("pin") && server.arg("pin") == devicePin) {
    logSerial("[SEC] Factory reset authorized; erasing NVS & LittleFS...");
    server.send(200, "application/json", "{\"status\":\"Factory reset authorized. Resetting ESP32...\"}");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" FACTORY RESET ");
    lcd.setCursor(0, 1);
    lcd.print(" Erasing data...");
    errorTone();

    prefs.begin("settings", false);
    prefs.clear();
    prefs.end();

    prefs.begin("wifi", false);
    prefs.clear();
    prefs.end();

    if (LittleFS.exists("/buffer.txt")) LittleFS.remove("/buffer.txt");
    if (LittleFS.exists("/wifis.txt")) LittleFS.remove("/wifis.txt");
    LittleFS.format();

    WiFi.disconnect(true, true);

    smartDelay(2000);
    ESP.restart();
    return;
  }
  server.send(401, "application/json", "{\"status\":\"error\",\"msg\":\"Incorrect PIN for factory reset!\"}");
}

void handleApiInsert() {
  if (server.hasArg("text")) {
    String incoming = server.arg("text");
    wakeLcdOnActivity();
    if (incoming.length() > 0) {
      pushUndoState();
      if (hasSelection()) {
        deleteSelection();
      }

      int oldLen = fullBuffer.length();
      int insertLen = incoming.length();
      if (oldLen + insertLen >= MAX_BUFFER) {
        insertLen = MAX_BUFFER - 1 - oldLen;
        if (insertLen <= 0) {
          handleApiState();
          return;
        }
        incoming = incoming.substring(0, insertLen);
      }

      fullBuffer = fullBuffer.substring(0, cursorPos) + incoming + fullBuffer.substring(cursorPos);
      cursorPos += insertLen;
      if (server.hasArg("cells") && server.arg("cells").length() > 0) {
        for (int i = 0; i < fullBuffer.length() && i < MAX_BUFFER; i++) {
          fullBufferBraille[i] = charToBraille(fullBuffer[i]);
        }
        String csv = server.arg("cells");
        int idx = 0, start = 0;
        while (idx < fullBuffer.length() && start <= (int)csv.length()) {
          int comma = csv.indexOf(',', start);
          String token = (comma == -1) ? csv.substring(start) : csv.substring(start, comma);
          fullBufferBraille[idx++] = (byte)(token.toInt() & 0x3F);
          if (comma == -1) break;
          start = comma + 1;
        }
      } else {
        recomputeBufferBraille();
      }

      clearSelection();
      scrollWindow();
      redrawLCDLine();
    }
  }
  handleApiState();
}

void handleApiCmd() {
  if (server.hasArg("action")) {
    String act = server.arg("action");
    wakeLcdOnActivity();

    if (act == "clear") {
      if (fullBuffer.length() > 0) {
        pushUndoState();
        fullBuffer = "";
        cursorPos = 0;
        windowStart = 0;
        brailleBits = 0;
        sound(2100, 70);
        clearSelection();
        redrawLCDLine();
      }
    } else if (act == "select_all") {
      if (fullBuffer.length() > 0) {
        selectStart = 0;
        selectEnd = fullBuffer.length();
        cursorPos = selectEnd;
        scrollWindow();
        redrawLCDLine();
      }
    } else if (act == "select_word") {
      if (fullBuffer.length() > 0) {
        int s = constrain(cursorPos, 0, fullBuffer.length());
        if (s == fullBuffer.length() && s > 0) s--;
        while (s > 0 && fullBuffer[s - 1] != ' ') s--;
        int e = s;
        while (e < fullBuffer.length() && fullBuffer[e] != ' ') e++;
        selectStart = s;
        selectEnd = e;
        cursorPos = e;
        scrollWindow();
        redrawLCDLine();
      }
    } else if (act == "word_left") {
      if (cursorPos > 0) {
        int p = cursorPos - 1;
        while (p > 0 && fullBuffer[p] == ' ') p--;
        while (p > 0 && fullBuffer[p - 1] != ' ') p--;
        cursorPos = p;
        clearSelection();
        scrollWindow();
        redrawLCDLine();
      }
    } else if (act == "word_right") {
      int len = fullBuffer.length();
      if (cursorPos < len) {
        int p = cursorPos;
        while (p < len && fullBuffer[p] != ' ') p++;
        while (p < len && fullBuffer[p] == ' ') p++;
        cursorPos = p;
        clearSelection();
        scrollWindow();
        redrawLCDLine();
      }
    } else if (act == "prefix_cap") {
      brailleBits = 32;
      handleHashSinglePress();
      brailleBits = 0;
    } else if (act == "prefix_capslock") {
      dot6PressedOnce = true;
      brailleBits = 32;
      handleHashSinglePress();
      brailleBits = 0;
    } else if (act == "prefix_num") {
      brailleBits = 60;
      handleHashSinglePress();
      brailleBits = 0;
    } else if (act == "prefix_spec") {
      brailleBits = 56;
      handleHashSinglePress();
      brailleBits = 0;
    } else if (act == "set_contraction_mode" && server.hasArg("val")) {
      contractionMode = constrain(server.arg("val").toInt(), 0, 2);
      const char* conLabel = (contractionMode == 0) ? "UEB Grade 2     "
                           : (contractionMode == 1) ? "Filipino Braille"
                                                    : "Grade 1 Off     ";
      showLcdBanner("Contraction Mode", conLabel, 1500);
      boundaryTone();
      recomputeBufferBraille();
      prefs.begin("settings", false);
      prefs.putInt("conMode", contractionMode);
      prefs.end();
    } else if (act == "set_braille_lcd" || act == "toggle_braille_lcd") {
      if (act == "set_braille_lcd") {
        String raw = server.hasArg("v") ? server.arg("v") : server.arg("val");
        showBrailleLcd = (raw.toInt() == 1);
      } else {
        showBrailleLcd = !showBrailleLcd;
      }
      prefs.begin("settings", false);
      prefs.putBool("brlLcd", showBrailleLcd);
      prefs.end();
      boundaryTone();

      if (!showBrailleLcd) restoreWifiGlyph();
      showLcdBanner(
        showBrailleLcd ? "Braille Pattern " : "Standard View   ",
        showBrailleLcd ? "LCD Mode: ON    " : "LCD Mode: OFF   ",
        1000
      );
    }
  }
  handleApiState();
}

void handleApiCell() {
  if (server.hasArg("bits")) {
    byte mask = (byte)(server.arg("bits").toInt() & 0x3F);
    brailleBits = mask;
    wakeLcdOnActivity();

    bool shouldCommit = !server.hasArg("commit") || (server.arg("commit").toInt() == 1);
    if (shouldCommit && brailleBits > 0) {
      enterTone();
      handleHashSinglePress();
      brailleBits = 0;
    } else {
      sound(2400, 50);
    }
  }
  handleApiState();
}

void handleApiSlot() {
  int slot = server.hasArg("slot") ? constrain(server.arg("slot").toInt(), 1, 4) : 1;
  String op = server.hasArg("op") ? server.arg("op") : "load";
  String path = (slot == 1) ? "/buffer.txt" : ("/slot" + String(slot) + ".txt");
  wakeLcdOnActivity();

  if (op == "save") {
    String checkText = fullBuffer;
    checkText.trim();
    if (checkText.length() == 0) {
      lcd.setCursor(0, 0);
      lcd.print("Nothing to Save ");
      errorTone();
      smartDelay(900);
      updateLCDMode();
      handleApiState();
      return;
    }
    File f = LittleFS.open(path, FILE_WRITE);
    if (f) {
      f.print(fullBuffer);
      f.close();
      lcd.setCursor(0, 0);
      showLcdBanner("Saved Slot " + String(slot) + "    ", "Memory Updated  ", 1200);
      saveTone();
      logSerialf("[MEM] Saved %d chars to %s", fullBuffer.length(), path.c_str());
      smartDelay(700);
      updateLCDMode();
    }
  } else if (op == "load") {
    String loaded = "";
    if (LittleFS.exists(path)) {
      File f = LittleFS.open(path, FILE_READ);
      if (f) {
        loaded = f.readString();
        f.close();
      }
    }
    while (loaded.endsWith(" ")) loaded.remove(loaded.length() - 1);
    if (loaded.length() == 0) {
      lcd.setCursor(0, 0);
      showLcdBanner("Slot " + String(slot) + " Empty!   ", "No Saved Text   ", 1200);
      errorTone();
      smartDelay(900);
      updateLCDMode();
      handleApiState();
      return;
    }

    pushUndoState();
    clearSelection();

    lcd.setCursor(0, 0);
    lcd.print("Loaded Slot " + String(slot) + "   ");
    logSerialf("[MEM] Loaded %d chars from %s", loaded.length(), path.c_str());
    loadTone();

    int barWidth = 16;
    int speed = 10;
    for (int i = 0; i <= barWidth; i++) {
      lcd.setCursor(0, 1);
      for (int j = 0; j < barWidth; j++) {
        if (j <= i) lcd.print("#");
        else lcd.print(" ");
      }
      smartDelay(speed);
    }

    String chunk = "";
    if (fullBuffer.length() > 0 && cursorPos > 0 && fullBuffer[cursorPos - 1] != ' ') {
      chunk += ' ';
    }
    chunk += loaded;
    chunk += ' ';

    int oldLen = fullBuffer.length();
    int insertLen = chunk.length();
    if (oldLen + insertLen >= MAX_BUFFER) {
      insertLen = MAX_BUFFER - 1 - oldLen;
      if (insertLen <= 0) {
        handleApiState();
        return;
      }
      chunk = chunk.substring(0, insertLen);
    }

    fullBuffer = fullBuffer.substring(0, cursorPos) + chunk + fullBuffer.substring(cursorPos);
    cursorPos += insertLen;
    recomputeBufferBraille();

    scrollWindow();
    redrawLCDLine();
    updateLCDMode();
  }
  handleApiState();
}

void loadKnownWifis() {
  knownWifis.clear();
  if (!LittleFS.exists("/wifis.txt")) return;
  File f = LittleFS.open("/wifis.txt", FILE_READ);
  if (!f) return;
  while (f.available()) {
    String line = f.readStringUntil('\n');
    line.trim();
    if (line.length() == 0) continue;
    int tabIdx = line.indexOf('\t');
    if (tabIdx != -1) {
      WifiCred w;
      w.ssid = line.substring(0, tabIdx);
      w.pass = line.substring(tabIdx + 1);
      knownWifis.push_back(w);
    }
  }
  f.close();
}

void saveKnownWifis() {
  File f = LittleFS.open("/wifis.txt", FILE_WRITE);
  if (!f) return;
  for (const auto& w : knownWifis) {
    f.print(w.ssid);
    f.print('\t');
    f.println(w.pass);
  }
  f.close();
}

void addOrUpdateWifi(String ssid, String pass) {
  bool found = false;
  for (auto& w : knownWifis) {
    if (w.ssid == ssid) {
      w.pass = pass;
      found = true;
      break;
    }
  }
  if (!found) {
    WifiCred w;
    w.ssid = ssid;
    w.pass = pass;
    knownWifis.push_back(w);
  }
  saveKnownWifis();
}

void forgetWifi(String ssid) {
  for (auto it = knownWifis.begin(); it != knownWifis.end(); ++it) {
    if (it->ssid == ssid) {
      knownWifis.erase(it);
      break;
    }
  }
  saveKnownWifis();
}

void startWifiConnection(const String& ssid, const String& pass) {
  wifiSSID = ssid;
  wifiPass = pass;
  logSerialf("[WIFI] Connecting to '%s'...", wifiSSID.c_str());
  
  WiFi.disconnect(false);
  delay(100);

  WiFi.setAutoReconnect(false);
  WiFi.begin(wifiSSID.c_str(), wifiPass.c_str());
  wifiStatusMsg = "Connecting to " + wifiSSID + "...";
  wifiConnectStart = millis();
  isConnecting = true;
}

void startNextAutoConnect() {
  if (knownWifis.empty()) {
    logSerial("[WIFI] No saved networks; staying in AP mode");
    wifiStatusMsg = "AP Mode Active (192.168.4.1)";
    isConnecting = false;
    autoConnectIndex = -1;
    return;
  }
  
  autoConnectIndex++;
  if (autoConnectIndex >= (int)knownWifis.size()) {
    logSerial("[WIFI] All saved networks unreachable; falling back to AP mode");
    // Attempted all saved networks; none were reachable
    autoConnectIndex = -1;
    isConnecting = false;
    WiFi.disconnect(false);
    wifiStatusMsg = "AP Mode Active (Saved Wi-Fi unavailable)";
    return;
  }
  
  // Connect through saved networks starting from newest to oldest
  int targetIdx = knownWifis.size() - 1 - autoConnectIndex;
  startWifiConnection(knownWifis[targetIdx].ssid, knownWifis[targetIdx].pass);
}

void autoConnectWifi() {
  loadKnownWifis();
  autoConnectIndex = -1;
  startNextAutoConnect();
}

unsigned long wifiLostStart = 0;

void checkWifiStatus() {
  if (!isConnecting) {
    if (wifiConnected) {
      if (WiFi.status() != WL_CONNECTED) {
        if (wifiLostStart == 0) {
          wifiLostStart = millis();
        } else if (millis() - wifiLostStart >= 3000) {
          // Connection confirmed lost after 3-second grace period
          wifiLostStart = 0;
          wifiConnected = false;
          wifiStatusMsg = "Connection lost. Switching...";
          logSerial("[WIFI] Connection lost; retrying saved networks...");
          updateLCDMode();
          redrawLCDLine();
          autoConnectWifi();
        }
      } else {
        wifiLostStart = 0;
      }
    }
    return;
  }

  // 2. Monitor an in-progress connection attempt
  if (WiFi.status() == WL_CONNECTED) {
    isConnecting = false;
    wifiLostStart = 0;
    autoConnectIndex = -1;
    wifiStatusMsg = "Connected to: " + WiFi.SSID() + " (" + WiFi.localIP().toString() + ")";
    wifiConnected = true;
    logSerialf("[WIFI] Connected to '%s' | IP: %s | RSSI: %d dBm",
               WiFi.SSID().c_str(), WiFi.localIP().toString().c_str(), WiFi.RSSI());

    modeTone();
    showLcdBanner("WiFi Connected  ", WiFi.SSID(), 2000);
    return;
  } 

  // Allow a 2.5-second grace period for ESP32 Wi-Fi driver to reset state after WiFi.begin()
  bool isTimedOut = (millis() - wifiConnectStart >= WIFI_TIMEOUT_MS);
  bool hasFailed = (millis() - wifiConnectStart > 2500) && 
                   (WiFi.status() == WL_CONNECT_FAILED || WiFi.status() == WL_NO_SSID_AVAIL);

  if (isTimedOut || hasFailed) {
    logSerialf("[WIFI] Connection to '%s' failed (status=%d, timeout=%d)",
               wifiSSID.c_str(), (int)WiFi.status(), isTimedOut ? 1 : 0);
    if (autoConnectIndex >= 0) {
      WiFi.disconnect(false);
      delay(100);
      startNextAutoConnect();
    } else {
      isConnecting = false;
      wifiConnected = false;
      WiFi.disconnect(false);
      wifiStatusMsg = "Failed to connect";
      
      updateLCDMode();
      redrawLCDLine();
    }
  }
}

// ---------- Captive Portal & Web Server Endpoints ----------
bool isCaptiveAssistant() {
  String ua = server.header("User-Agent");
  return ua.indexOf("CaptiveNetworkSupport") >= 0;
}

void sendRedirectTo(const char* targetUrl) {
  server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
  server.sendHeader("Pragma", "no-cache");
  server.sendHeader("Expires", "-1");
  server.sendHeader("Location", targetUrl, true);
  server.send(302, "text/plain", "");
}

void handleAppleCaptive() {
  sendRedirectTo(IP_PORTAL_URL);
}

void handleCaptiveRedirect() {
  sendRedirectTo(isCaptiveAssistant() ? IP_PORTAL_URL : LOCAL_PORTAL_URL);
}

void handleCaptivePortal() {
  String host = server.hostHeader();
  host.toLowerCase();
  String uri = server.uri();

  if (uri == "/hotspot-detect.html" || uri == "/library/test/success.html" || host.indexOf("apple.com") >= 0) {
    handleAppleCaptive();
    return;
  }

  // Redirect regular browsers from 192.168.4.1 to http://braillify.local/
  if (host == "192.168.4.1" || host.startsWith("192.168.4.1:")) {
    if (!isCaptiveAssistant()) {
      sendRedirectTo(LOCAL_PORTAL_URL);
      return;
    }
    server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    server.send_P(200, "text/html", index_html);
    return;
  }

  if (host == "braillify.local" || host == "www.braillify.local") {
    server.sendHeader("Cache-Control", "no-cache, no-store, must-revalidate");
    server.send_P(200, "text/html", index_html);
    return;
  }

  handleCaptiveRedirect();
}

void handleApiSavedWifis() {
  loadKnownWifis();
  String json = "[";
  for (size_t i = 0; i < knownWifis.size(); ++i) {
    json += "{";
    json += "\"ssid\":\"" + escapeJsonString(knownWifis[i].ssid) + "\",";
    json += "\"pass\":\"" + escapeJsonString(knownWifis[i].pass) + "\"";
    json += "}";
    if (i < knownWifis.size() - 1) json += ",";
  }
  json += "]";
  server.send(200, "application/json", json);
}

void handleApiForgetWifi() {
  if (server.hasArg("ssid")) {
    String targetSSID = server.arg("ssid");
    
    forgetWifi(targetSSID);
    logSerialf("[WIFI] Forgot saved network '%s'", targetSSID.c_str());

    if (WiFi.SSID() == targetSSID || wifiSSID == targetSSID || WiFi.status() == WL_CONNECTED) {
      isConnecting = false;
      wifiSSID = "";
      wifiPass = "";
      
      WiFi.setAutoReconnect(false);
      WiFi.disconnect(true, true); 
      delay(100);
      
      WiFi.mode(WIFI_AP_STA);
      WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
      WiFi.softAP("Braillify", "");
      configureSoftApDhcpDns();
      
      wifiStatusMsg = "AP Mode Active (192.168.4.1)";
    }

    server.send(200, "application/json", "{\"status\":\"Network forgotten\"}");
  } else {
    server.send(400, "application/json", "{\"status\":\"Missing SSID\"}");
  }
}

void handleApiConnect() {
  if (server.hasArg("ssid")) {
    String ssid = server.arg("ssid");
    String pass = server.hasArg("pass") ? server.arg("pass") : "";
    addOrUpdateWifi(ssid, pass);
    startWifiConnection(ssid, pass);
  }

  String json = "{\"status\":\"" + wifiStatusMsg + "\"}";
  server.send(200, "application/json", json);
}

void handleApiScan() {
  isConnecting = false;
  autoConnectIndex = -1;

  int scanState = WiFi.scanComplete();

  if (scanState == WIFI_SCAN_RUNNING) {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(202, "application/json", "{\"scanning\":true}");
    return;
  }

  if (scanState == WIFI_SCAN_FAILED || scanState < 0) {
    WiFi.mode(WIFI_AP_STA);
    WiFi.scanDelete();
    logSerial("[WiFi] Starting async scan...");
    // async = true so WebServer keeps servicing sockets during channel hops
    WiFi.scanNetworks(true, false, false, 120);
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(202, "application/json", "{\"scanning\":true}");
    return;
  }

  logSerialf("[WIFI] Scan finished (%d networks found)", scanState);

  String json = "[";
  bool first = true;
  for (int i = 0; i < scanState; ++i) {
    String ssid = WiFi.SSID(i);
    ssid.trim();
    if (ssid.length() == 0) continue;

    if (!first) json += ",";
    first = false;
    json += "{\"ssid\":\"" + escapeJsonString(ssid) + "\",\"rssi\":" + String(WiFi.RSSI(i)) + "}";
  }
  json += "]";

  WiFi.scanDelete();
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", json);
}

void handleApiFinishSetup() {
  prefs.begin("settings", false);
  isSetupDone = true;
  prefs.putBool("setupDone", true);
  prefs.end();
  logSerial("[SYS] First-time setup wizard completed");
  server.send(200, "application/json", "{\"status\":\"Setup completed!\"}");
  showLcdBanner("Setup Complete! ", "Braillify Ready ", 2000);
}

void handleApiSetText() {
  if (server.hasArg("text")) {
    String incoming = server.arg("text");
    wakeLcdOnActivity();

    if (incoming.length() >= MAX_BUFFER) {
      incoming = incoming.substring(0, MAX_BUFFER - 1);
    }
    pushUndoState();
    fullBuffer = incoming;

    if (server.hasArg("pos")) {
      cursorPos = server.arg("pos").toInt();
      if (cursorPos < 0) cursorPos = 0;
      if (cursorPos > fullBuffer.length()) cursorPos = fullBuffer.length();
    } else {
      cursorPos = fullBuffer.length();
    }

    clearSelection();

    if (server.hasArg("cells") && server.arg("cells").length() > 0) {
      for (int i = 0; i < fullBuffer.length() && i < MAX_BUFFER; i++) {
        fullBufferBraille[i] = charToBraille(fullBuffer[i]);
      }
      String csv = server.arg("cells");
      int idx = 0, start = 0;
      while (idx < fullBuffer.length() && start <= (int)csv.length()) {
        int comma = csv.indexOf(',', start);
        String token = (comma == -1) ? csv.substring(start) : csv.substring(start, comma);
        fullBufferBraille[idx++] = (byte)(token.toInt() & 0x3F);
        if (comma == -1) break;
        start = comma + 1;
      }
    } else {
      recomputeBufferBraille();
    }
    scrollWindow();
    redrawLCDLine();
  }
  handleApiState();
}

void handleApiSettings() {
  prefs.begin("settings", false);
  bool volumeUpdated = false;
  bool modeChanged = false;

  if (server.hasArg("autoUpdate")) {
    autoUpdateOnBoot = (server.arg("autoUpdate").toInt() == 1);
    prefs.putBool("autoUpdate", autoUpdateOnBoot);
  }

  if (server.hasArg("brightness")) {
    lcdBrightness = server.arg("brightness").toInt();
    lcdBrightness = constrain(lcdBrightness, 0, 100);
    applyBrightness(lcdBrightness);
    prefs.putInt("bright", lcdBrightness);
  }

  if (server.hasArg("lcdTimeout")) {
    lcdTimeoutSec = server.arg("lcdTimeout").toInt();
    prefs.putULong("lcdTimeout", lcdTimeoutSec);
    wakeLcdOnActivity();
  }

  if (server.hasArg("volume")) {
    int newVol = server.arg("volume").toInt();
    newVol = constrain(newVol, 0, 100);
    FeedbackMode oldMode = feedbackMode;

    if (newVol > 0) {
      soundVolume = newVol;
      feedbackMode = SOUND_ONLY;
    } else {
      feedbackMode = VIBRATE_ONLY;
    }

    if (oldMode != feedbackMode) {
      modeChanged = true;
      prefs.putUInt("fbmode", feedbackMode);
    }

    prefs.putInt("vol", soundVolume);
    volumeUpdated = true;
  }

  if (server.hasArg("ttsMode")) {
    ttsMode = server.arg("ttsMode").toInt();
    prefs.putInt("ttsMode", ttsMode);
  }

  if (server.hasArg("ttsLang")) {
    String langArg = server.arg("ttsLang");
    langArg.trim();
    if (langArg == "auto" || langArg == "en-US" || langArg == "en-GB" || langArg == "fil-PH") {
      ttsLang = langArg;
      prefs.putString("ttsLang", ttsLang);
    }
  }

  prefs.end();

  if (modeChanged) {
    showFeedbackMode();
  } 
  else if (volumeUpdated && feedbackMode == SOUND_ONLY && soundVolume > 0) {
    sound(2200, 70);
    smartDelay(90);
    sound(2800, 100);
  }

  handleApiState();
}

void handleApiPower() {
  if (server.hasArg("state")) {
    String state = server.arg("state");
    if (state == "off") {
      isLcdInStandby = false;
      applyBrightness(0);
      lcd.noDisplay();
      lcd.noBacklight();
    } else if (state == "on") {
      wakeLcdOnActivity();
      lcd.display();
      lcd.backlight();
      applyBrightness(lcdBrightness > 0 ? lcdBrightness : 100);
      updateLCDMode();
      redrawLCDLine();
    }
  }
  handleApiState();
}

void handleApiReboot() {
  server.send(200, "application/json", "{\"status\":\"ESP32 is rebooting...\"}");
  wakeLcdOnActivity();
  logSerial("[SYS] Reboot requested via Web UI");
  showLcdBanner("Braillify is   ", "Rebooting...", 2000);
  shutdownTone();
  smartDelay(1000);
  ESP.restart();
}

void getSystemStateJson(String &jsonOut) {
  jsonOut.reserve(2048);

  String line0 = "";
  if (showBrailleLcd && !hasSelection()) {
    for (int i = 0; i < 16; i++) {
      int idx = windowStart + i;
      if (idx < (int)fullBuffer.length()) line0 += fullBuffer[idx];
      else if (idx == cursorPos && brailleBits > 0) line0 += '_';
      else line0 += ' ';
    }
  } else if (hasSelection()) {
    int selLen = selectEnd - selectStart;
    String selSub = fullBuffer.substring(selectStart, selectEnd);
    line0 = "Sel(" + String(selLen) + "):" + selSub;
    while (line0.length() < 16) line0 += " ";
    if (line0.length() > 16) line0 = line0.substring(0, 16);
  } else {
    switch(currentMode) {
      case AUTO:
        if (autoSubMode == NUMBER)       line0 = "Mode: Auto (num)";
        else if (autoSubMode == SPECIAL) line0 = "Mode: Auto (spe)";
        else                             line0 = "Mode: Auto      ";
        break;
      case TEXT:    line0 = "Mode: Text      "; break;
      case NUMBER:  line0 = "Mode: Number    "; break;
      case SPECIAL: line0 = "Mode: Special   "; break;
    }
  }

  String line1 = "";
  if (fullBuffer.length() <= windowStart) {
    line1 = "";
  } else {
    int end = windowStart + 16;
    if (end > fullBuffer.length()) end = fullBuffer.length();
    line1 = fullBuffer.substring(windowStart, end);
  }
  while (line1.length() < 16) line1 += " ";

  if (lcdBannerUntil > millis()) {
    line0 = lcdBannerLine0;
    line1 = lcdBannerLine1;
    while (line0.length() < 16) line0 += " ";
    while (line1.length() < 16) line1 += " ";
  }

  String preview = brailleToChar(brailleBits, false);
  if (preview == "") preview = " ";

  String safeFullText = fullBuffer;
  safeFullText.replace("\\", "\\\\");
  safeFullText.replace("\"", "\\\"");

  std::vector<BrailleDisplayCell> dispStream;
  int dispCursor = 0;
  buildBrailleDisplayStream(dispStream, dispCursor);

  String dispText = "";
  String jsonBrailleArray = "[";
  jsonBrailleArray.reserve(1024);
  for (size_t i = 0; i < dispStream.size(); i++) {
    char c = dispStream[i].ch;
    if (c == '\\' || c == '"') dispText += '\\';
    dispText += c;
    jsonBrailleArray += String(dispStream[i].bits);
    if (i + 1 < dispStream.size()) jsonBrailleArray += ",";
  }
  jsonBrailleArray += "]";

  bool connected = (WiFi.status() == WL_CONNECTED);
  int currentRssi = connected ? WiFi.RSSI() : -99;

  if (connected) {
    String currentSSID = WiFi.SSID();
    if (currentSSID.length() == 0) currentSSID = wifiSSID;
    wifiStatusMsg = "Connected to: " + currentSSID + " (" + WiFi.localIP().toString() + ")";
  }

  int reportedVolume = (feedbackMode == VIBRATE_ONLY) ? 0 : soundVolume;

  jsonOut = "{";
  jsonOut += "\"bootId\":" + String(bootId) + ",";
  jsonOut += "\"setupDone\":" + String(isSetupDone ? "true" : "false") + ",";
  jsonOut += "\"hasPin\":" + String(devicePin.length() == 4 ? "true" : "false") + ",";
  jsonOut += "\"bits\":" + String(brailleBits) + ",";
  jsonOut += "\"mode\":" + String((int)currentMode) + ",";
  jsonOut += "\"autoSubMode\":" + String((int)autoSubMode) + ",";
  jsonOut += "\"cursor\":" + String(cursorPos) + ",";
  jsonOut += "\"windowStart\":" + String(windowStart) + ",";
  jsonOut += "\"selStart\":" + String(selectStart) + ",";
  jsonOut += "\"selEnd\":" + String(selectEnd) + ",";
  jsonOut += "\"ttsMode\":" + String(ttsMode) + ",";
  jsonOut += "\"contractionMode\":" + String(contractionMode) + ",";
  jsonOut += "\"preview\":\"" + escapeJsonString(preview) + "\",";
  jsonOut += "\"lcd0\":\"" + line0 + "\",";
  jsonOut += "\"lcd1\":\"" + line1 + "\",";
  jsonOut += "\"fullText\":\"" + safeFullText + "\",";
  jsonOut += "\"displayText\":\"" + dispText + "\",";
  jsonOut += "\"displayCursor\":" + String(dispCursor) + ",";
  jsonOut += "\"brailleArray\":" + jsonBrailleArray + ",";
  jsonOut += "\"wifiStatus\":\"" + wifiStatusMsg + "\",";
  jsonOut += "\"wifiConnected\":" + String(connected ? "true" : "false") + ",";
  jsonOut += "\"rssi\":" + String(currentRssi) + ",";
  jsonOut += "\"brightness\":" + String(lcdBrightness) + ",";
  jsonOut += "\"lcdTimeout\":" + String(lcdTimeoutSec) + ",";
  jsonOut += "\"lcdStandby\":" + String(isLcdInStandby ? "true" : "false") + ",";
  jsonOut += "\"volume\":" + String(reportedVolume) + ",";
  jsonOut += "\"feedbackMode\":" + String((int)feedbackMode) + ",";
  jsonOut += "\"autoUpdate\":" + String(autoUpdateOnBoot ? "true" : "false") + ",";
  jsonOut += "\"showBrailleLcd\":" + String(showBrailleLcd ? "true" : "false") + ",";
  jsonOut += "\"ttsLang\":\"" + escapeJsonString(ttsLang) + "\",";
  jsonOut += "\"readAloudSeq\":" + String(readAloudSeq);
  jsonOut += "}";
}

bool isAuthorized() {
  // No PIN configured -> allow access
  if (devicePin.length() != 4) return true;

  // Check query/form parameter "pin"
  if (server.hasArg("pin") && server.arg("pin") == devicePin) {
    return true;
  }

  return false;
}

void handleApiState() {
  String json;
  getSystemStateJson(json);
  server.send(200, "application/json", json);
}

void handleApiKey() {
  if (server.hasArg("k")) {
    String kArg = server.arg("k");
    if (kArg.length() > 0) {
      char key = kArg.charAt(0);
      wakeLcdOnActivity();
      handleKeyPress(key);
    }
  }
  handleApiState();
}

void handleApiSetCursor() {
  if (server.hasArg("start") && server.hasArg("end")) {
    int s = server.arg("start").toInt();
    int e = server.arg("end").toInt();
    s = constrain(s, 0, fullBuffer.length());
    e = constrain(e, 0, fullBuffer.length());
    wakeLcdOnActivity();
    if (s <= e) {
      selectStart = s;
      selectEnd = e;
      cursorPos = e;
    } else {
      selectStart = e;
      selectEnd = s;
      cursorPos = s;
    }
    scrollWindow();
    redrawLCDLine();
  } else if (server.hasArg("pos")) {
    wakeLcdOnActivity();
    int newPos = server.arg("pos").toInt();
    if (newPos >= 0 && newPos <= fullBuffer.length()) {
      cursorPos = newPos;
      if (!server.hasArg("keepSel") && !server.hasArg("wordEnd")) {
        clearSelection();
      }
      scrollWindow();
      if (server.hasArg("wordEnd")) {
        int wEnd = constrain(server.arg("wordEnd").toInt(), cursorPos, (int)fullBuffer.length());
        if (wEnd - cursorPos <= 16 && wEnd > windowStart + 16) {
          windowStart = wEnd - 16;
        }
      }
      redrawLCDLine();
    }
  }
  handleApiState();
}

void updateFirmwareFromGitHub(const String& binUrl) {
  if (WiFi.status() != WL_CONNECTED) {
    lcd.clear();
    wakeLcdOnActivity();
    showLcdBanner(" Connect to     ", " internet first ", 2000);
    logSerial("[OTA] Boot update check skipped (offline)");
    errorTone();
    updateLCDMode();
    redrawLCDLine();
    return;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Checking update");
  logSerial("[OTA] Checking GitHub for boot auto-update...");
  lcd.setCursor(0, 1);
  lcd.print(" v" FIRMWARE_VERSION " ... ");
  scanTone();

  WiFiClientSecure client;
  client.setInsecure();

  String manifestUrl = "https://github.com/Cadlaxa/Braillify/releases/latest/download/manifest.json";
  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.begin(client, manifestUrl);

  int httpCode = http.GET();
  String latestVersion = "";

  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    latestVersion = extractJsonStringField(payload, "version");
  }
  http.end();

  if (latestVersion.startsWith("v")) {
    latestVersion = latestVersion.substring(1);
  }

  if (latestVersion.length() > 0 && latestVersion == FIRMWARE_VERSION) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" Already Up-to- ");
    logSerialf("[OTA] Firmware v%s is up to date (remote: '%s')", FIRMWARE_VERSION, latestVersion.c_str());
    lcd.setCursor(0, 1);
    lcd.print(" Date! (v" FIRMWARE_VERSION ") ");
    sound(2000, 100);
    smartDelay(2500);
    wakeLcdOnActivity();
    scrollWindow();
    redrawLCDLine();
    updateLCDMode();
    return;
  }
  logSerialf("[OTA] Newer firmware available: v%s -> v%s", FIRMWARE_VERSION, latestVersion.c_str());
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Downloading... ");

  httpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  httpUpdate.rebootOnUpdate(false);

  httpUpdate.onProgress([](int current, int total) {
    if (total > 0) {
      int percentage = (current * 100) / total;
      lcd.setCursor(0, 1);
      lcd.print(" Progress: ");
      lcd.print(percentage);
      lcd.print("%   ");
    }
  });

  String targetPayloadUrl = (binUrl.length() > 0) ? binUrl : "https://github.com/Cadlaxa/Braillify/releases/latest/download/firmware.bin";
  t_httpUpdate_return ret = httpUpdate.update(client, targetPayloadUrl);
  logSerialf("[OTA] Manual GitHub update started (current v%s)", FIRMWARE_VERSION);

  switch (ret) {
    case HTTP_UPDATE_FAILED:
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(" Update Failed! ");
      lcd.setCursor(0, 1);
      lcd.print(" Err: ");
      lcd.print(httpUpdate.getLastError());
      logSerialf("[OTA] Update failed (%d): %s", httpUpdate.getLastError(), httpUpdate.getLastErrorString().c_str());
      lcd.print(" ");
      errorTone();
      wakeLcdOnActivity();
      smartDelay(3000);
      break;

    case HTTP_UPDATE_NO_UPDATES:
      lcd.clear();
      lcd.setCursor(0, 0);
      wakeLcdOnActivity();
      lcd.print(" No New Version ");
      logSerial("[OTA] No new update available");
      smartDelay(2000);
      break;

    case HTTP_UPDATE_OK:
      lcd.clear();
      lcd.setCursor(0, 0);
      wakeLcdOnActivity();
      lcd.print(" Update Success!");
      lcd.setCursor(0, 1);
      lcd.print(" Rebooting...   ");
      logSerial("[OTA] Update succeeded; rebooting...");
      shutdownTone();
      smartDelay(2000);
      ESP.restart();
      break;
  }
  scrollWindow();
  redrawLCDLine();
  updateLCDMode();
}

void readBufferAloud() {
  String textToRead = fullBuffer;
  textToRead.trim();

  if (textToRead.length() == 0) {
    errorTone();
    showLcdBanner("Buffer Empty    ", "Nothing to Read ", 1200);
    return;
  }

  readAloudSeq++;
  if (feedbackMode == VIBRATE_ONLY) {
    vibrate(150, 200);
  } else {
    successTone();
  }
  showLcdBanner("Reading on App..", textToRead.substring(0, 16), 1500);
}

void wakeLcdOnActivity() {
  lastActivityMillis = millis();
  if (isLcdInStandby) {
    isLcdInStandby = false;
    lcd.display();
    applyBrightness(lcdBrightness > 0 ? lcdBrightness : 100);
    updateLCDMode();
    redrawLCDLine();
  }
}

// ---------- ESP32 Setup & Loop ----------
void setup() {
  bootId = esp_random();
  Serial.begin(9600);
  
  ledcSetup(0, 2000, 8);
  ledcAttachPin(buzzerPin, 0);

  ledcSetup(1, 5000, 8);
  ledcAttachPin(LCD_BACKLIGHT_PIN, 1);

  pinMode(vibroPin, OUTPUT);
  digitalWrite(vibroPin, LOW);
  Wire.setPins(I2C_SDA_PIN, I2C_SCL_PIN);
  Wire.begin();
  Wire.setClock(400000);
  
  logSerialf("[BOOT] Braillify v%s starting (Boot ID: %lu)", FIRMWARE_VERSION, (unsigned long)bootId);

  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      logSerialf("[I2C] Found device at 0x%02X", addr);
    }
  }

  Wire.beginTransmission(I2C_ADDR);
  byte i2cErr = Wire.endTransmission();
  logSerialf("[I2C] LCD at 0x%02X status: %d (0 = OK)", I2C_ADDR, i2cErr);

  lcd.init();
  lcd.backlight();

  // Create Custom Wi-Fi Bitmaps (Indexes 0..4) on physical LCD
  lcd.createChar(0, wifiBar1);
  lcd.createChar(1, wifiBar2);
  lcd.createChar(2, wifiBar3);
  lcd.createChar(3, wifiBar4);
  lcd.createChar(4, wifiAP);
  lcd.clear();

  keypad.setHoldTime(holdDelay);
  setupLittleFS();

  prefs.begin("settings", false);
  ttsMode = prefs.getInt("ttsMode", 1);
  ttsLang = prefs.getString("ttsLang", "auto");
  feedbackMode = (FeedbackMode)prefs.getUInt("fbmode", 0);
  lcdBrightness = prefs.getInt("bright", 100);
  soundVolume = prefs.getInt("vol", 100);
  contractionMode = prefs.getInt("conMode", 0);
  isSetupDone = prefs.getBool("setupDone", false);
  autoUpdateOnBoot = prefs.getBool("autoUpdate", true);
  lcdTimeoutSec = prefs.getULong("lcdTimeout", 0);
  prefs.end();
  loadSecurityPreferences();
  logSerialf("[SYS] Prefs loaded: setupDone=%d, pinSet=%d, contraction=%d, autoUpdate=%d, timeout=%lus",
              isSetupDone ? 1 : 0,
              devicePin.length() == 4 ? 1 : 0,
              contractionMode,
              autoUpdateOnBoot ? 1 : 0,
              lcdTimeoutSec);
  applyBrightness(lcdBrightness);
  lastActivityMillis = millis();

  WiFi.onEvent([](WiFiEvent_t event, WiFiEventInfo_t info) {
    if (event == ARDUINO_EVENT_WIFI_AP_STACONNECTED) {
      pendingApConnectBanner = true;
    }
  });

  // Initialize Wi-Fi & LwIP TCP/IP stack FIRST
  loadKnownWifis();

  WiFi.persistent(false);
  WiFi.setSleep(false);
  WiFi.mode(WIFI_AP_STA);
  WiFi.setTxPower(WIFI_POWER_15dBm);
  delay(100);

  WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));
  WiFi.softAP("Braillify", "", 1, 0, 4);
  delay(100);
  configureSoftApDhcpDns();
  logSerialf("[WIFI] SoftAP 'Braillify' active at %s", WiFi.softAPIP().toString().c_str());

  // Start DNS & mDNS
  dnsServer.setErrorReplyCode(DNSReplyCode::NoError);
  dnsServer.start(DNS_PORT, "*", apIP);

  if (MDNS.begin("braillify")) {
    MDNS.addService("http", "tcp", 80);
    logSerial("mDNS responder started: http://braillify.local");
  } else {
    logSerial("Error setting up mDNS responder!");
  }

  server.on("/api/logs", HTTP_GET, []() {
    if (!isAuthorized()) {
      server.send(401, "application/json", "{\"error\":\"Unauthorized\"}");
      return;
    }
    if (server.hasArg("clear") && server.arg("clear") == "1") {
      serialLogBuffer = "";
      logSerial("[SYS] Log buffer cleared by user");
    }
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "text/plain", serialLogBuffer);
  });

  // Register WebServer routes (single registration per route)
  server.on("/", HTTP_GET, handleCaptivePortal);
  server.on("/api/state", handleApiState);
  server.on("/api/verify_pin", handleApiVerifyPin);
  server.on("/api/get_sec_question", handleApiGetSecQuestion);
  server.on("/api/reset_pin", handleApiResetPin);
  server.on("/api/save_security", handleApiSaveSecurity);
  server.on("/api/factory_reset", handleApiFactoryReset);
  server.on("/api/github/releases", HTTP_GET, handleApiGithubReleases);

  // Protected control & configuration endpoints
  server.on("/api/key", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiKey(); });
  server.on("/api/setcursor", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiSetCursor(); });
  server.on("/api/scan", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiScan(); });
  server.on("/api/wifi/saved", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiSavedWifis(); });
  server.on("/api/wifi/forget", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiForgetWifi(); });
  server.on("/api/connect", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiConnect(); });
  server.on("/api/settext", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiSetText(); });
  server.on("/api/settings", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiSettings(); });
  server.on("/api/power", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiPower(); });
  server.on("/api/reboot", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiReboot(); });
  server.on("/api/finish_setup", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiFinishSetup(); });
  server.on("/api/insert", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiInsert(); });
  server.on("/api/cmd", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiCmd(); });
  server.on("/api/slot", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiSlot(); });
  server.on("/api/cell", []() { if (!isAuthorized()) return server.send(401, "application/json", "{\"error\":\"Unauthorized\"}"); handleApiCell(); });

  // Captive portal detection & static assets
  server.on("/hotspot-detect.html", handleAppleCaptive);
  server.on("/library/test/success.html", handleAppleCaptive);
  server.on("/generate_204", handleCaptiveRedirect);
  server.on("/gen_204", handleCaptiveRedirect);
  server.on("/connectivity-check.html", handleCaptiveRedirect);
  server.on("/canonical.html", handleCaptiveRedirect);
  server.on("/connecttest.txt", handleCaptiveRedirect);
  server.on("/ncsi.txt", handleCaptiveRedirect);
  server.on("/success.txt", handleCaptiveRedirect);
  server.on("/redirect", handleCaptiveRedirect);
  server.on("/braillify-icon.png", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "public, max-age=86400");
    server.send_P(200, "image/png", (const char*)BRAILLIFY_ICON, BRAILLIFY_ICON_LEN);
  });
  server.on("/theme.css", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "public, max-age=86400");
    server.send_P(200, "text/css", shared_theme_css);
  });

  // OTA endpoints
  server.on("/api/ota_update", HTTP_GET, []() {
    if (!isAuthorized()) {
      server.send(401, "application/json", "{\"error\":\"Unauthorized\"}");
      return;
    }
    String defaultUrl = "https://github.com/Cadlaxa/Braillify/releases/latest/download/firmware.bin";
    String targetUrl = server.hasArg("url") ? server.arg("url") : defaultUrl;
    server.send(200, "application/json", "{\"status\":\"OTA Update Started! Watch ESP32 LCD display.\"}");
    updateFirmwareFromGitHub(targetUrl);
  });

  server.on("/update", HTTP_GET, []() {
    String page = FPSTR(update_html);
    page.replace("%VERSION%", FIRMWARE_VERSION);
    server.send(200, "text/html", page);
  });
  
  server.on("/ota-url", HTTP_POST, []() {
    if (!isAuthorized()) {
      server.send(401, "text/plain", "Unauthorized: Invalid or missing PIN.");
      return;
    }

    if (!server.hasArg("url") || server.arg("url").length() == 0) {
      server.send(400, "text/plain", "Missing firmware URL.");
      return;
    }

    String binUrl = server.arg("url");
    binUrl.trim();
    bool isAllowedHost =
      binUrl.startsWith("https://github.com/") ||
      binUrl.startsWith("https://objects.githubusercontent.com/");

    if (!isAllowedHost) {
      server.send(403, "text/plain", "OTA URL must be hosted on github.com.");
      return;
    }

    if (WiFi.status() != WL_CONNECTED) {
      server.send(503, "text/plain", "ESP32 is not connected to Wi-Fi.");
      return;
    }

    String tag = server.hasArg("tag") ? server.arg("tag") : "OTA";
    logSerialf("[OTA] Flashing release tag '%s' from %s", tag.c_str(), binUrl.c_str());

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("OTA: " + tag.substring(0, 11));
    lcd.setCursor(0, 1);
    lcd.print("Downloading...  ");

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    http.setTimeout(15000);

    if (!http.begin(client, binUrl)) {
      server.send(500, "text/plain", "Failed to initialize HTTPS connection.");
      updateLCDMode();
      redrawLCDLine();
      return;
    }

    int httpCode = http.GET();
    if (httpCode != HTTP_CODE_OK) {
      String errMsg = "GitHub download failed (HTTP " + String(httpCode) + ")";
      http.end();
      errorTone();
      server.send(502, "text/plain", errMsg);
      updateLCDMode();
      redrawLCDLine();
      return;
    }

    int contentLen = http.getSize();
    if (!Update.begin(contentLen > 0 ? contentLen : UPDATE_SIZE_UNKNOWN, U_FLASH)) {
      http.end();
      errorTone();
      server.send(500, "text/plain", "Not enough flash space for firmware.");
      updateLCDMode();
      redrawLCDLine();
      return;
    }

    lcd.setCursor(0, 1);
    lcd.print("Flashing OTA... ");

    WiFiClient* stream = http.getStreamPtr();
    size_t written = Update.writeStream(*stream);
    http.end();

    if ((contentLen > 0 && written != (size_t)contentLen) || !Update.end(true) || Update.hasError()) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(" OTA Failed!    ");
      lcd.setCursor(0, 1);
      lcd.print(" Write Error    ");
      errorTone();
      server.send(500, "text/plain", "Firmware write or verification error.");
      logSerialf("[OTA] Flash write/verify failed (written=%u/%d, err=%u)",
                 (unsigned int)written, contentLen, Update.getError());
      smartDelay(2000);
      updateLCDMode();
      redrawLCDLine();
      return;
    }
    logSerialf("[OTA] Flash complete (%u bytes); rebooting...", (unsigned int)written);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" Update Success!");
    lcd.setCursor(0, 1);
    lcd.print(" Rebooting...   ");
    saveTone();
    server.sendHeader("Connection", "close");
    server.send(200, "text/plain", "Update Success! Rebooting...");
    smartDelay(1200);
    ESP.restart();
  });

  server.on("/update", HTTP_POST, []() {
    if (!isAuthorized()) {
      server.send(401, "text/plain", "Unauthorized: Invalid or missing PIN.");
      return;
    }
    server.sendHeader("Connection", "close");
    server.send(200, "text/plain", (Update.hasError()) ? "Update Failed! Check partition scheme or binary file." : "Update Success! Rebooting...");
    smartDelay(1000);
    ESP.restart();
  }, []() {
    if (!isAuthorized()) return;
    HTTPUpload& upload = server.upload();
    if (upload.status == UPLOAD_FILE_START) {
      logSerialf("[OTA] Local upload started: %s", upload.filename.c_str());
      Update.clearError();
      if (!Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH)) {
        logSerialf("[OTA] Update.begin failed (err=%u)", Update.getError());
        Update.printError(Serial);
      }
    } else if (upload.status == UPLOAD_FILE_WRITE) {
      if (!Update.hasError()) {
        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
          Update.printError(Serial);
        }
      }
    } else if (upload.status == UPLOAD_FILE_END) {
      if (!Update.hasError() && Update.end(true)) {
        logSerialf("[OTA] Local upload success (%u bytes)", upload.totalSize);
      } else {
        logSerialf("[OTA] Local upload failed (err=%u)", Update.getError());
        Update.printError(Serial);
      }
    }
  });

  server.onNotFound(handleCaptivePortal);
  const char* headerKeys[] = { "X-Pin", "User-Agent" };
  server.collectHeaders(headerKeys, 2);
  server.begin();

  // Connect to saved Wi-Fi networks & run boot sequence
  autoConnectWifi();
  startUP();

  // Check for GitHub OTA update on boot if enabled
  checkBootAutoUpdate();

  updateLCDMode();
  redrawLCDLine();
  lcd.setCursor(getLcdCursor(), 1);
  lcd.cursor();
  lcd.blink();
}

void vibrate(int durationMs, int strength) {
  digitalWrite(vibroPin, HIGH);
  vibStart = millis();
  vibDuration = durationMs;
  vibActive = true;
}

void smartDelay(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    dnsServer.processNextRequest();
    server.handleClient();
    if (soundActive && millis() - soundStart >= soundDuration) {
      ledcWriteTone(0, 0);
      ledcWrite(0, 0);
      soundActive = false;
    }
    if (vibActive && millis() - vibStart >= vibDuration) {
      digitalWrite(vibroPin, LOW);
      vibActive = false;
    }
    yield();
  }
}

void sound(int freq, int dur) {
  unsigned long now = millis();
  if (now - lastBeep >= debounceMillis) {
    if (feedbackMode != VIBRATE_ONLY && soundVolume > 0) {
      float normalized = soundVolume / 100.0f;
      int duty = (int)(128.0f * pow(normalized, 2.8f));
      
      if (duty < 1) duty = 1;

      ledcWriteTone(0, freq);
      ledcWrite(0, duty);
      soundStart = now;
      soundDuration = dur;
      soundActive = true;
    }
    if (feedbackMode != SOUND_ONLY) vibrate(200, 230);
    lastBeep = now;
  }
}

void startupTone() {
  sound(1500, 120); smartDelay(150);
  sound(2000, 120); smartDelay(150);
  sound(2500, 160); smartDelay(200);
}
void shutdownTone() {
  sound(2093, 100); smartDelay(120);
  sound(1568, 100); smartDelay(120);
  sound(1047, 220); smartDelay(240);
}
void saveTone() {
  sound(2000, 60); smartDelay(200);
  sound(2400, 60); smartDelay(200);
  sound(2800, 80); smartDelay(300);
}
void loadTone() {
  sound(2800, 60); smartDelay(200);
  sound(2400, 60); smartDelay(200);
  sound(2000, 80); smartDelay(300);
}
void enterTone() {
  sound(1600, 60); smartDelay(100);
  sound(1600, 60); smartDelay(100);
}
void modeTone() {
  sound(2000, 120); smartDelay(150);
  sound(2500, 160); smartDelay(300);
}
void errorTone() {
  sound(400, 150); smartDelay(150);
  sound(300, 250); smartDelay(250);
}
void scanTone() {
  sound(2000, 80); smartDelay(100);
  sound(2600, 80); smartDelay(100);
  sound(3200, 120); smartDelay(150);
}
void connectionTone() {
  sound(1800, 80); smartDelay(100);
  sound(2400, 80); smartDelay(100);
  sound(3000, 140); smartDelay(150);
}
void clearBufferTone() {
  sound(2200, 50);  smartDelay(65);
  sound(1500, 50);  smartDelay(65);
  sound(900,  110); smartDelay(120);
}
void boundaryTone() {
  sound(950, 45);   smartDelay(60);
  sound(950, 45);   smartDelay(50);
}
void successTone() {
  sound(1976, 65);  smartDelay(80);
  sound(2637, 130); smartDelay(145);
}
void otaStartTone() {
  sound(2000, 60);  smartDelay(90);
  sound(2000, 60);  smartDelay(90);
  sound(2800, 100); smartDelay(120);
}
void otaCompleteTone() {
  sound(1568, 75);  smartDelay(90);
  sound(2093, 75);  smartDelay(90);
  sound(2637, 75);  smartDelay(90);
  sound(3136, 220); smartDelay(240);
}

struct UndoState {
  String text;
  int cursor;
  std::vector<byte> braille;
};

std::vector<UndoState> undoStack;
const size_t MAX_UNDO_STEPS = 30;

void pushUndoState() {
  UndoState state;
  state.text = fullBuffer;
  state.cursor = cursorPos;
  state.braille.reserve(fullBuffer.length());
  for (int i = 0; i < fullBuffer.length(); i++) {
    state.braille.push_back(fullBufferBraille[i]);
  }

  if (undoStack.size() >= MAX_UNDO_STEPS) {
    undoStack.erase(undoStack.begin());
  }
  undoStack.push_back(state);
}

void performUndo() {
  if (undoStack.empty()) {
    errorTone();
    lcd.setCursor(0, 0);
    showLcdBanner("Nothing to Undo ", "History Empty   ", 1000);
    smartDelay(700);
    updateLCDMode();
    lcd.setCursor(getLcdCursor(), 1);
    return;
  }

  UndoState prev = undoStack.back();
  undoStack.pop_back();

  fullBuffer = prev.text;
  cursorPos = prev.cursor;
  for (size_t i = 0; i < prev.braille.size() && i < MAX_BUFFER; i++) {
    fullBufferBraille[i] = prev.braille[i];
  }
  recomputeBufferBraille();

  brailleBits = 0;
  clearSelection();
  scrollWindow();
  redrawLCDLine();

  sound(1600, 60);
  smartDelay(70);
  sound(1200, 80);
}

char getHeldKey() {
  for (byte r = 0; r < ROWS; r++) {
      pinMode(rowPins[r], OUTPUT);
      digitalWrite(rowPins[r], LOW); 

      for (byte c = 0; c < COLS; c++) {
          pinMode(colPins[c], INPUT_PULLUP);
          if (digitalRead(colPins[c]) == LOW) {
              pinMode(rowPins[r], INPUT);
              return keys[r][c];
          }
      }
      pinMode(rowPins[r], INPUT);
  }
  return NO_KEY;
}

void loop() {
  if (pendingApConnectBanner) {
    pendingApConnectBanner = false;
    logSerialf("[WIFI] SoftAP client connected (total clients: %d)", WiFi.softAPgetStationNum());
    modeTone();
    showLcdBanner("Device Connected", "AP Client Linked", 2500);
  }

  if (lcdBannerUntil > 0 && millis() >= lcdBannerUntil) {
    lcdBannerUntil = 0;
    updateLCDMode();
    redrawLCDLine();
  }

  if (!isLcdInStandby && lcdTimeoutSec > 0 && lcdBrightness > 0) {
    if (millis() - lastActivityMillis >= (lcdTimeoutSec * 1000UL)) {
      isLcdInStandby = true;
      ledcWrite(1, 0);
      lcd.noBacklight();
      logSerial("[SYS] LCD entered standby");
    }
  }

  dnsServer.processNextRequest();
  server.handleClient();
  checkWifiStatus();

  static unsigned long lastIconRefresh = 0;
  if (millis() - lastIconRefresh >= 3000) {
    lastIconRefresh = millis();
    if (!showBrailleLcd && lcdBannerUntil == 0) {
      updateLCDWifiIcon();
      lcd.setCursor(getLcdCursor(), 1);
    }
  }

  char key = getHeldKey();  
  unsigned long now = millis();

  if (soundActive && millis() - soundStart >= soundDuration) {
    ledcWrite(0, 0);
    soundActive = false;
  }

  if (vibActive && millis() - vibStart >= vibDuration) {
    digitalWrite(vibroPin, LOW);
    vibActive = false;
  }

  if (hashPending && (millis() - hashPressTime >= hashDebounceTime)) {
      hashPending = false;
      handleHashSinglePress();
      brailleBits = 0;
      if (showBrailleLcd && lcdBannerUntil == 0) {
        lcd.setCursor(getLcdCursor(), 0);
      } else if (lcdBannerUntil == 0) {
        lcd.setCursor(getLcdCursor(), 1);
      }
  }
  static bool ignoreUntilRelease = false;

  if (key != NO_KEY) {
    if (isLcdInStandby) {
      wakeLcdOnActivity();
      ignoreUntilRelease = true;
      lastKey = key;
      return;
    }
    if (ignoreUntilRelease) {
      return;
    }
    lastActivityMillis = now;
      if (key != lastKey) {
          lastKey = key;
          keyPressTime = now;
          nextRepeatTime = now + holdDelay;
          key4LongHandled = false;
          starLongHandled = false;

          // Defer '4' and '*' until release (short press) or holdDelay (long press)
          if (key != '4' && key != '*') {
              handleKeyPress(key);
          }

          if (key == '#') lastKey = NO_KEY;
      } else if (key == '4' && !key4LongHandled && (now - keyPressTime >= holdDelay)) {
          key4LongHandled = true;
          readBufferAloud();
      } else if (key == '*' && !starLongHandled && (now - keyPressTime >= holdDelay)) {
          starLongHandled = true;
          showBrailleLcd = !showBrailleLcd;

          prefs.begin("settings", false);
          prefs.putBool("brlLcd", showBrailleLcd);
          prefs.end();

          boundaryTone();
          showLcdBanner(
            showBrailleLcd ? "Braille Pattern " : "Standard View   ",
            showBrailleLcd ? "LCD Mode: ON    " : "LCD Mode: OFF   ",
            1000
          );
      } else if (now >= nextRepeatTime) {
          if (key == '0' || key == 'D' || key == '7' || key == 'C') {
              handleKeyPress(key);
              nextRepeatTime = now + repeatRate;
          }
      }
  } else {
    ignoreUntilRelease = false;
      if (lastKey == '4' && !key4LongHandled) {
          handleKeyPress('4');
      } else if (lastKey == '*' && !starLongHandled) {
          handleKeyPress('*');
      }
      lastKey = NO_KEY;
      key4LongHandled = false;
      starLongHandled = false;
  }
}

void handleHashSinglePress() {
    String out = brailleToChar(brailleBits);

    if (out != "") {
        if (fullBuffer.length() + out.length() >= MAX_BUFFER) return;
        pushUndoState();

        if (fullBuffer.length() == 0 || fullBuffer.endsWith(" ")) {
            contractionPrefix = brailleBits;
        }

        for (int i = 0; i < out.length(); ++i) {
            insertAtCursor(out[i], brailleBits);
        }
    }
}

void handleHashDoublePress() {
    pushUndoState();
    insertAtCursor(' ', 0);
    if (currentMode == AUTO && autoSubMode != TEXT) {
        autoSubMode = TEXT;
        updateLCDMode();
    }
}

void showFeedbackMode() {
  if (feedbackMode == VIBRATE_ONLY) {
    showLcdBanner("===   MUTE   ===", "                ", 1500);
  } else {
    showLcdBanner("===  SOUND   ===", "                ", 1500);
  }
}

void handleKeyPress(char key) {
    switch(key) {
        case '*': 
          cycleMode(); 
          modeTone();
          break;

        case '2': brailleBits |= 1;  sound(C, 70); break; // dot 1
        case '5': brailleBits |= 2;  sound(D, 70); break; // dot 2
        case '8': brailleBits |= 4;  sound(E, 70); break; // dot 3
        case '3': brailleBits |= 8;  sound(F, 70); break; // dot 4
        case '6': brailleBits |= 16; sound(G, 70); break; // dot 5
        case '9': brailleBits |= 32; sound(A, 70); break; // dot 6

        case '4':
          feedbackMode = (FeedbackMode)((feedbackMode + 1) % 2);
          prefs.begin("settings", false);
          prefs.putUInt("fbmode", feedbackMode);
          prefs.end();

          if (feedbackMode == VIBRATE_ONLY) {
            vibrate(300, 200);
          } 
          else if (feedbackMode == SOUND_ONLY) {
            modeTone();
          }
          showFeedbackMode();
          break;

        case '0':
            sound(1800, 70);
            handleSpaceKeyDirect();
            pushUndoState();
            insertSpaceAtCursor();
            if (currentMode == AUTO && autoSubMode != TEXT) {
              autoSubMode = TEXT;
              updateLCDMode();
            }
            capsLock = false;
            nextCapital = false;
            dot6PressedOnce = false;
            nextNumber = false;
            numberLock = false;
            numPressedOnce = false;
            nextSpecial = false;
            specialLock = false;
            specialPressedOnce = false;
            nextText = false;
            textLock = false;
            textPressedOnce = false;
            pendingSymbolPrefix = 0;
            contractionPrefix = 0;
            clearTempIndicator();
            break;

        case '#': {
            enterTone();
            unsigned long now = millis();
            if (hashPending && (now - hashPressTime < hashDebounceTime)) {
                hashPending = false;
                handleHashDoublePress();
                brailleBits = 0;
                break;
            }
            hashPending = true;
            hashPressTime = now;
            break;
        }

        case 'D': sound(2100, 70);
                  if (hasSelection() || cursorPos > 0) {
                    pushUndoState();
                  }
                  backspaceAtCursor();
                  break;
        case '7': sound(1800, 70); moveCursorLeft(); break;
        case 'C': sound(1800, 70); moveCursorRight(); break;

        case 'A': saveLineToEEPROM(); break;
        case 'B': loadLineFromEEPROM(); break;
        
        case '1': 
          performUndo();
          break;

        default: break;
    }
    if (showBrailleLcd && lcdBannerUntil == 0) {
      lcd.setCursor(getLcdCursor(), 0);
    } else {
      lcd.setCursor(getLcdCursor(), 1);
    }
}