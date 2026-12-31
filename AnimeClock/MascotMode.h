#pragma once
#include <Adafruit_ILI9341.h>
#include <Fonts/FreeSansBold24pt7b.h>
#include <Fonts/FreeSansBold9pt7b.h>

extern Adafruit_ILI9341 tft;
extern int hours, minutes, seconds;
extern String currentDateStr;
extern unsigned long lastSecondTick;

#define BG_COLOR    0x0823
#define CARD_FILL   0x1888
#define CARD_BORDER 0x07FF
#define ACCENT_PINK 0xF8B2
#define DIGIT_COLOR 0xFFFF
#define MUTED_TEXT  0x9DFD

const int cardX = 20, cardY = 26, cardW = 280, cardH = 188, cardR = 16;
int lastRenderedMinute = -1;
int lastRenderedHour = -1;
String lastRenderedDate = "";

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
#pragma once
#include <math.h>
#include <Adafruit_ILI9341.h>

extern Adafruit_ILI9341 tft;

#define BG_COLOR       0x0823
#define BALL_BODY      0x07FF
#define BALL_SHADE     0x04D5
#define BALL_HIGHLIGHT 0xFFFF
#define BALL_LIMB      0xFFFF
#define BALL_CHEEK     0xF8B2

int prevHandX = -1, prevHandY = -1;
int prevElbowX = -1, prevElbowY = -1;
bool prevBlinking = false;

void drawThickLine(int x0, int y0, int x1, int y1, int r, uint16_t color) {
  int steps = max(abs(x1 - x0), abs(y1 - y0));
  if (steps == 0) {
    tft.fillCircle(x0, y0, r, color);
    return;
  }
  for (int i = 0; i <= steps; i += 2) {
    int x = x0 + (x1 - x0) * i / steps;
    int y = y0 + (y1 - y0) * i / steps;
    tft.fillCircle(x, y, r, color);
  }
}

void drawMascotFace(int cx, int cy, bool blinking) {
  tft.fillRect(cx - 28, cy - 18, 56, 20, BALL_BODY);
  if (blinking) {
    tft.fillRoundRect(cx - 22, cy - 8, 14, 4, 2, BG_COLOR);
    tft.fillRoundRect(cx + 8,  cy - 8, 14, 4, 2, BG_COLOR);
  } else {
    tft.fillCircle(cx - 15, cy - 8, 6, BG_COLOR);
    tft.fillCircle(cx + 15, cy - 8, 6, BG_COLOR);
    tft.fillCircle(cx - 17, cy - 10, 2, BALL_HIGHLIGHT);
    tft.fillCircle(cx + 13, cy - 10, 2, BALL_HIGHLIGHT);
  }
  tft.fillRoundRect(cx - 30, cy + 2, 11, 6, 3, BALL_CHEEK);
  tft.fillRoundRect(cx + 19, cy + 2, 11, 6, 3, BALL_CHEEK);
  tft.fillCircle(cx, cy + 8, 6, BG_COLOR);
  tft.fillRect(cx - 7, cy + 1, 14, 7, BALL_BODY);
}

void enterCharMode() {
  prevHandX = -1;
  prevBlinking = false;
  tft.fillScreen(BG_COLOR);

  int cx = 160, cy = 114, r = 46;
  tft.fillRoundRect(cx - 36, cy + r + 22, 72, 8, 4, 0x10A5);

  drawThickLine(cx - 16, cy + r - 4, cx - 20, cy + r + 20, 4, BALL_LIMB);
  tft.fillRoundRect(cx - 30, cy + r + 17, 16, 8, 4, BALL_LIMB);
  drawThickLine(cx + 16, cy + r - 4, cx + 20, cy + r + 20, 4, BALL_LIMB);
  tft.fillRoundRect(cx + 14, cy + r + 17, 16, 8, 4, BALL_LIMB);

  drawThickLine(cx - r + 4, cy + 4, cx - r - 18, cy + 22, 4, BALL_LIMB);
  tft.fillCircle(cx - r - 19, cy + 23, 7, BALL_LIMB);

  tft.fillCircle(cx, cy, r, BALL_SHADE);
  tft.fillCircle(cx - 2, cy - 2, r - 3, BALL_BODY);
  tft.fillCircle(cx - 18, cy - 24, 6, BALL_HIGHLIGHT);
  tft.fillCircle(cx - 26, cy - 14, 3, BALL_HIGHLIGHT);
  drawMascotFace(cx, cy, false);
}

void animCharMode() {
  int cx = 160, cy = 114, r = 46;
  unsigned long t = millis();

  bool blinking = ((t % 3200) < 160);
  if (blinking != prevBlinking) {
    prevBlinking = blinking;
    drawMascotFace(cx, cy, blinking);
  }

  int shoulderX = cx + r - 4, shoulderY = cy - 2;
  float wave = sin(t / 170.0f);
  int elbowX = shoulderX + 18, elbowY = shoulderY - 14;
  int handX  = elbowX + (int)(wave * 16.0f);
  int handY  = elbowY - 24 + (int)(fabs(wave) * 5.0f);

  if (handX != prevHandX || handY != prevHandY) {
    if (prevHandX != -1) {
      drawThickLine(shoulderX, shoulderY, prevElbowX, prevElbowY, 5, BG_COLOR);
      drawThickLine(prevElbowX, prevElbowY, prevHandX, prevHandY, 5, BG_COLOR);
      tft.fillCircle(prevHandX, prevHandY, 9, BG_COLOR);

      tft.fillCircle(cx, cy, r, BALL_SHADE);
      tft.fillCircle(cx - 2, cy - 2, r - 3, BALL_BODY);
      tft.fillCircle(cx - 18, cy - 24, 6, BALL_HIGHLIGHT);
      tft.fillCircle(cx - 26, cy - 14, 3, BALL_HIGHLIGHT);
      drawMascotFace(cx, cy, blinking);
    }
    drawThickLine(shoulderX, shoulderY, elbowX, elbowY, 4, BALL_LIMB);
    drawThickLine(elbowX, elbowY, handX, handY, 4, BALL_LIMB);
    tft.fillCircle(handX, handY, 8, BALL_LIMB);

    prevElbowX = elbowX; prevElbowY = elbowY;
    prevHandX = handX;   prevHandY = handY;
  }
}
#include <SPI.h>
#include <WiFi.h>
#include <time.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>
#include <NimBLEDevice.h>

const char* WIFI_SSID = "StarHub_C170";
const char* WIFI_PASS = "3JtF7tFD3f";
const long GMT_OFFSET_SEC = 28800;

#define SERVICE_UUID "6e400001-b5a3-f393-e0a9-e50e24dcca9e"
#define CHAR_UUID_RX "6e400002-b5a3-f393-e0a9-e50e24dcca9e"

#define TFT_CS 10
#define TFT_DC  9
#define TFT_RST 8
#define TFT_MOSI 11
#define TFT_CLK  12
#define TFT_LED  13

#define T_CLK  4
#define T_CS   5
#define T_DIN  6
#define T_DO   7
#define T_IRQ 15
#define MODE_BTN_PIN 0

SPIClass touchSPI(HSPI);
XPT2046_Touchscreen ts(T_CS, T_IRQ);
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

enum AppMode { MODE_CLOCK, MODE_CHAR, MODE_SLEEP };
AppMode currentMode = MODE_CLOCK;

bool wifiSynced = false;
int hours = 9, minutes = 17, seconds = 0;
String currentDateStr = "THU 31 DEC";
unsigned long lastSecondTick = 0, lastAnimTick = 0, lastBtnPress = 0, lastSwipeTime = 0;
bool isTouching = false;
int touchStartX = 0, touchLastX = 0;

#include "ClockMode.h"
#include "MascotMode.h"

void switchMode(AppMode newMode) {
  if (newMode == currentMode) return;
  if (currentMode == MODE_SLEEP) digitalWrite(TFT_LED, HIGH);
  currentMode = newMode;
  if (currentMode == MODE_CLOCK) { enterClockMode(); updateClockMode(true); }
  else if (currentMode == MODE_CHAR) { enterCharMode(); }
  else { digitalWrite(TFT_LED, LOW); tft.fillScreen(0x0000); }
}

void syncFromNTP() {
  struct tm timeinfo;
  if (getLocalTime(&timeinfo, 100)) {
    hours = timeinfo.tm_hour; minutes = timeinfo.tm_min; seconds = timeinfo.tm_sec;
    lastSecondTick = millis(); wifiSynced = true;
    char dateBuf[16];
    strftime(dateBuf, sizeof(dateBuf), "%a %d %b", &timeinfo);
    currentDateStr = String(dateBuf); currentDateStr.toUpperCase();
  }
}

void handleCommand(String cmd) {
  if (cmd == "MODE:CLOCK" || cmd == "SWIPE:LEFT") switchMode(MODE_CLOCK);
  else if (cmd == "MODE:CHAR" || cmd == "SWIPE:RIGHT") switchMode(MODE_CHAR);
  else if (cmd == "MODE:SLEEP") switchMode(MODE_SLEEP);
}

class RxCallbacks : public NimBLECharacteristicCallbacks {
  void onWrite(NimBLECharacteristic* pChar, NimBLEConnInfo& connInfo) override {
    String rx = String(pChar->getValue().c_str()); rx.trim();
    if (rx.length() > 0) handleCommand(rx);
  }
};

void checkTouchSwipe() {
  if (ts.touched()) {
    int screenX = map(ts.getPoint().x, 300, 3800, 0, 320);
    if (!isTouching) { isTouching = true; touchStartX = screenX; }
    touchLastX = screenX;
  } else if (isTouching) {
    isTouching = false;
    int deltaX = touchLastX - touchStartX;
    if (millis() - lastSwipeTime > 350 && abs(deltaX) > 55) {
      lastSwipeTime = millis();
      if (deltaX > 0) switchMode(MODE_CHAR);
      else switchMode(MODE_CLOCK);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(TFT_LED, OUTPUT); digitalWrite(TFT_LED, HIGH);
  pinMode(MODE_BTN_PIN, INPUT_PULLUP);

  SPI.begin(TFT_CLK, -1, TFT_MOSI, TFT_CS);
  tft.begin(); tft.setRotation(1);

  touchSPI.begin(T_CLK, T_DO, T_DIN, T_CS);
  ts.begin(touchSPI); ts.setRotation(1);

  WiFi.mode(WIFI_STA); WiFi.begin(WIFI_SSID, WIFI_PASS);
  configTime(GMT_OFFSET_SEC, 0, "sg.pool.ntp.org", "pool.ntp.org");

  NimBLEDevice::init("AnimeClock");
  NimBLEServer* pServer = NimBLEDevice::createServer();
  NimBLEService* pService = pServer->createService(SERVICE_UUID);
  pService->createCharacteristic(CHAR_UUID_RX, NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR)->setCallbacks(new RxCallbacks());
  pService->start();
  NimBLEAdvertising* pAdv = NimBLEDevice::getAdvertising();
  pAdv->setName("AnimeClock"); pAdv->enableScanResponse(true); pAdv->start();

  lastSecondTick = millis();
  enterClockMode(); updateClockMode(true);
}

void loop() {
  if (Serial.available()) { String in = Serial.readStringUntil('\n'); in.trim(); if (in.length() > 0) handleCommand(in); }
  checkTouchSwipe();
  if (digitalRead(MODE_BTN_PIN) == LOW && (millis() - lastBtnPress > 350)) {
    lastBtnPress = millis();
    switchMode(currentMode == MODE_CLOCK ? MODE_CHAR : MODE_CLOCK);
  }
  if (!wifiSynced && WiFi.status() == WL_CONNECTED) {
    syncFromNTP();
    if (wifiSynced && currentMode == MODE_CLOCK) updateClockMode(true);
  }
  if (millis() - lastAnimTick >= 33) {
    lastAnimTick = millis();
    if (currentMode == MODE_CLOCK) animClockBar();
    else if (currentMode == MODE_CHAR) animCharMode();
  }
  if (millis() - lastSecondTick >= 1000) {
    lastSecondTick += 1000;
    if (++seconds >= 60) {
      seconds = 0;
      if (++minutes >= 60) { minutes = 0; hours = (hours + 1) % 24; syncFromNTP(); }
    }
    if (currentMode == MODE_CLOCK) updateClockMode(false);
  }
}
