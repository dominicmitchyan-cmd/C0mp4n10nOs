#include <SPI.h>
#include <WiFi.h>
#include <time.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <Fonts/FreeSansBold24pt7b.h>
#include <Fonts/FreeSansBold9pt7b.h>
#include <NimBLEDevice.h>

const char* WIFI_SSID = "StarHub_C170";
const char* WIFI_PASS = "3JtF7tFD3f";

const long GMT_OFFSET_SEC = 28800;
const int DAYLIGHT_OFFSET_SEC = 0;

#define SERVICE_UUID "6e400001-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_RX "6e400002-b5a3-f393-e0a9-e50e24dcca9e"

#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8
#define TFT_MOSI 11
#define TFT_CLK  12
#define TFT_LED  13

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

#define BG_COLOR       0x0823
#define CARD_FILL      0x1888
#define CARD_BORDER    0x07FF
#define ACCENT_PINK    0xF8B2
#define DIGIT_COLOR    0xFFFF
#define MUTED_TEXT     0x9DFD

enum AppMode { MODE_CLOCK, MODE_CHAR, MODE_SLEEP };
AppMode currentMode = MODE_CLOCK;

bool macConnected = false;
bool wifiSynced = false;

int hours = 11;
int minutes = 12;
int seconds = 0;
String currentDateStr = "WED 30 DEC";

unsigned long lastSecondTick = 0;
unsigned long lastAnimTick = 0;
int lastRenderedMinute = -1;
int lastRenderedHour = -1;
String lastRenderedDate = "";

const int cardX = 20, cardY = 26, cardW = 280, cardH = 188, cardR = 16;

void switchMode(AppMode newMode);
void handleCommand(String cmd);

void syncFromNTP() {
  struct tm timeinfo;
  if (getLocalTime(&timeinfo, 100)) {
    hours = timeinfo.tm_hour;
    minutes = timeinfo.tm_min;
    seconds = timeinfo.tm_sec;
    lastSecondTick = millis();
    wifiSynced = true;

    char dateBuf[16];
    strftime(dateBuf, sizeof(dateBuf), "%a %d %b", &timeinfo);
    currentDateStr = String(dateBuf);
    currentDateStr.toUpperCase();
  }
}

class ServerCallbacks : public NimBLEServerCallbacks {
  void onConnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo) override {
    macConnected = true;
    if (currentMode == MODE_SLEEP) switchMode(MODE_CLOCK);
  }
  void onDisconnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo, int reason) override {
    macConnected = false;
    NimBLEDevice::startAdvertising();
  }
};

class RxCallbacks : public NimBLECharacteristicCallbacks {
  void onWrite(NimBLECharacteristic* pChar, NimBLEConnInfo& connInfo) override {
    String rxValue = String(pChar->getValue().c_str());
    rxValue.trim();
    if (rxValue.length() > 0) handleCommand(rxValue);
  }
};

void enterClockMode() {
  lastRenderedHour = -1;
  lastRenderedMinute = -1;
  lastRenderedDate = "";

  tft.fillScreen(BG_COLOR);
  tft.fillRoundRect(cardX, cardY, cardW, cardH, cardR, CARD_FILL);
  tft.drawRoundRect(cardX, cardY, cardW, cardH, cardR, CARD_BORDER);
  tft.drawRoundRect(cardX + 1, cardY + 1, cardW - 2, cardH - 2, cardR - 1, CARD_BORDER);

  tft.setFont(&FreeSansBold9pt7b);
  tft.setTextColor(ACCENT_PINK);
  tft.setCursor(cardX + 146, cardY + 24);
  tft.print("CLOCK MODE");

  tft.drawFastHLine(cardX + 16, cardY + 34, cardW - 32, 0x316C);
  tft.fillRoundRect(cardX + 24, cardY + 166, cardW - 48, 8, 4, BG_COLOR);
}

void updateClockMode(bool forceDigits) {
  bool isPM = (hours >= 12);
  int displayHour = hours % 12;
  if (displayHour == 0) displayHour = 12;

  if (forceDigits || displayHour != lastRenderedHour || minutes != lastRenderedMinute) {
    lastRenderedHour = displayHour;
    lastRenderedMinute = minutes;

    tft.fillRect(cardX + 16, cardY + 46, cardW - 32, 82, CARD_FILL);
    tft.setFont(&FreeSansBold24pt7b);
    tft.setTextColor(DIGIT_COLOR);

    char hourStr[4], minStr[4];
    sprintf(hourStr, "%2d", displayHour);
    sprintf(minStr, "%02d", minutes);

    tft.setCursor(cardX + 38, cardY + 106);
    tft.print(hourStr);
    tft.setCursor(cardX + 114, cardY + 106);
    tft.print(minStr);

    int pillX = cardX + 186, pillY = cardY + 72;
    tft.fillRoundRect(pillX, pillY, 50, 32, 8, ACCENT_PINK);
    tft.setFont(&FreeSansBold9pt7b);
    tft.setTextColor(BG_COLOR);
    tft.setCursor(pillX + 11, pillY + 21);
    tft.print(isPM ? "PM" : "AM");
  }

  if (forceDigits || currentDateStr != lastRenderedDate) {
    lastRenderedDate = currentDateStr;
    tft.fillRect(cardX + 60, cardY + 134, 160, 22, CARD_FILL);
    tft.setFont(&FreeSansBold9pt7b);
    tft.setTextColor(MUTED_TEXT);
    tft.setCursor(cardX + 86, cardY + 150);
    tft.print(currentDateStr);
  }

  uint16_t dotColor = (seconds % 2 == 0) ? CARD_BORDER : CARD_FILL;
  tft.fillCircle(cardX + 104, cardY + 80, 4, dotColor);
  tft.fillCircle(cardX + 104, cardY + 98, 4, dotColor);
}

void animClockBar() {
  unsigned long elapsedMs = millis() - lastSecondTick;
  if (elapsedMs > 1000) elapsedMs = 1000;
  int maxBarW = cardW - 48;
  int currentBarW = (int)(((seconds + (elapsedMs / 1000.0f)) / 60.0f) * maxBarW);
  int barX = cardX + 24, barY = cardY + 166;

  if (seconds == 0 && elapsedMs < 50) {
    tft.fillRoundRect(barX, barY, maxBarW, 8, 4, BG_COLOR);
  }
  if (currentBarW > 4) {
    tft.fillRoundRect(barX, barY, currentBarW, 8, 4, CARD_BORDER);
  }
}

void enterCharMode() {
  tft.fillScreen(BG_COLOR);
  tft.fillRoundRect(cardX, cardY, cardW, cardH, cardR, CARD_FILL);
  tft.drawRoundRect(cardX, cardY, cardW, cardH, cardR, ACCENT_PINK);

  tft.setFont(&FreeSansBold9pt7b);
  tft.setTextColor(CARD_BORDER);
  tft.setCursor(cardX + 154, cardY + 24);
  tft.print("CHAR MODE");

  tft.drawRoundRect(cardX + 20, cardY + 36, 136, 136, 10, MUTED_TEXT);
  tft.setCursor(cardX + 42, cardY + 108);
  tft.print("SPRITE HERE");
}

void updateCharMode() {
  int displayHour = hours % 12;
  if (displayHour == 0) displayHour = 12;
  char miniTime[10];
  sprintf(miniTime, "%d:%02d %s", displayHour, minutes, (hours >= 12) ? "PM" : "AM");

  tft.fillRect(cardX + 168, cardY + 80, 96, 30, CARD_FILL);
  tft.setFont(&FreeSansBold9pt7b);
  tft.setTextColor(DIGIT_COLOR);
  tft.setCursor(cardX + 172, cardY + 100);
  tft.print(miniTime);
}

void enterSleepMode() {
  digitalWrite(TFT_LED, LOW);
  tft.fillScreen(0x0000);
}

void exitMode(AppMode oldMode) {
  if (oldMode == MODE_SLEEP) {
    digitalWrite(TFT_LED, HIGH);
  }
}

void enterMode(AppMode newMode) {
  if (newMode == MODE_CLOCK) {
    enterClockMode();
    updateClockMode(true);
  } else if (newMode == MODE_CHAR) {
    enterCharMode();
    updateCharMode();
  } else if (newMode == MODE_SLEEP) {
    enterSleepMode();
  }
}

void switchMode(AppMode newMode) {
  if (newMode == currentMode) return;
  exitMode(currentMode);
  currentMode = newMode;
  enterMode(currentMode);
}

void handleCommand(String cmd) {
  if (cmd.startsWith("TIME:")) {
    String t = cmd.substring(5);
    if (t.length() >= 5 && t.charAt(2) == ':') {
      hours = t.substring(0, 2).toInt();
      minutes = t.substring(3, 5).toInt();
      if (t.length() >= 8) seconds = t.substring(6, 8).toInt();
      lastSecondTick = millis();
      if (currentMode == MODE_CLOCK) updateClockMode(true);
      if (currentMode == MODE_CHAR) updateCharMode();
    }
  } else if (cmd == "MODE:CLOCK") {
    switchMode(MODE_CLOCK);
  } else if (cmd == "MODE:CHAR") {
    switchMode(MODE_CHAR);
  } else if (cmd == "MODE:SLEEP") {
    switchMode(MODE_SLEEP);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(TFT_LED, OUTPUT);
  digitalWrite(TFT_LED, HIGH);

  SPI.begin(TFT_CLK, -1, TFT_MOSI, TFT_CS);
  tft.begin();
  tft.setRotation(1);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC, "sg.pool.ntp.org", "pool.ntp.org");

  NimBLEDevice::init("AnimeClock");
  NimBLEServer* pServer = NimBLEDevice::createServer();
  pServer->setCallbacks(new ServerCallbacks());
  NimBLEService* pService = pServer->createService(SERVICE_UUID);
  NimBLECharacteristic* pRxChar = pService->createCharacteristic(
    CHAR_UUID_RX, NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR
  );
  pRxChar->setCallbacks(new RxCallbacks());
  pService->start();

  NimBLEAdvertising* pAdvertising = NimBLEDevice::getAdvertising();
  pAdvertising->setName("AnimeClock");
  pAdvertising->enableScanResponse(true);
  pAdvertising->start();

  lastSecondTick = millis();
  enterMode(currentMode);
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() > 0) handleCommand(input);
  }

  if (!wifiSynced && WiFi.status() == WL_CONNECTED) {
    syncFromNTP();
    if (wifiSynced) {
      if (currentMode == MODE_CLOCK) updateClockMode(true);
      if (currentMode == MODE_CHAR) updateCharMode();
    }
  }

  if (millis() - lastAnimTick >= 33) {
    lastAnimTick = millis();
    if (currentMode == MODE_CLOCK) {
      animClockBar();
    }
  }

  if (millis() - lastSecondTick >= 1000) {
    lastSecondTick += 1000;
    seconds++;
    if (seconds >= 60) {
      seconds = 0;
      minutes++;
      if (minutes >= 60) {
        minutes = 0;
        hours = (hours + 1) % 24;
        syncFromNTP();
      }
    }
    if (currentMode == MODE_CLOCK) updateClockMode(false);
    if (currentMode == MODE_CHAR) updateCharMode();
  }
}
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() > 0) handleCommand(input);
  }

  // Grab NTP time as soon as Wi-Fi connects
  if (!wifiSynced && WiFi.status() == WL_CONNECTED) {
    syncFromNTP();
    if (wifiSynced) {
      if (currentMode == MODE_CLOCK) updateClockMode(true);
      if (currentMode == MODE_CHAR) updateCharMode();
    }
  }

  if (millis() - lastAnimTick >= 33) {
    lastAnimTick = millis();
    if (currentMode == MODE_CLOCK) {
      animClockBar();
    }
  }

  if (millis() - lastSecondTick >= 1000) {
    lastSecondTick += 1000;
    seconds++;
    if (seconds >= 60) {
      seconds = 0;
      minutes++;
      if (minutes >= 60) {
        minutes = 0;
        hours = (hours + 1) % 24;
        syncFromNTP(); // Auto re-sync every hour so clock never drifts
      }
    }
    if (currentMode == MODE_CLOCK) updateClockMode(false);
    if (currentMode == MODE_CHAR) updateCharMode();
  }
}

    }
    if (currentMode == MODE_CLOCK) updateClockMode(false);
    if (currentMode == MODE_CHAR) updateCharMode();
  }
}
