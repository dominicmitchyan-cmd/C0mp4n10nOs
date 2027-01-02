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
#define MODE_BTN_PIN 0

SPIClass touchSPI(HSPI);
XPT2046_Touchscreen ts(T_CS);
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

enum AppMode { MODE_CLOCK, MODE_CHAR, MODE_SLEEP };
AppMode currentMode = MODE_CLOCK;

bool wifiSynced = false;
bool autoSleepActive = false;
int hours = 18, minutes = 34, seconds = 0;
String currentDateStr = "FRI 01 JAN";
unsigned long lastSecondTick = 0, lastAnimTick = 0, lastBtnPress = 0, lastSwipeTime = 0;
bool isTouching = false;
int touchStartX = 0, touchLastX = 0;

#include "ClockMode.h"
#include "MascotMode.h"

bool isNightSleepHours(int h) {
  // Sleeps at 10:00 PM (22:00) and wakes up at 6:00 AM (06:00)
  return (h >= 22 || h < 6);
}

void switchMode(AppMode newMode) {
  if (newMode == currentMode && newMode != MODE_SLEEP) return;
  currentMode = newMode;
  if (currentMode == MODE_CLOCK) {
    analogWrite(TFT_LED, 255);
    enterClockMode();
    updateClockMode(true);
  } else if (currentMode == MODE_CHAR) {
    enterCharMode(false);
  } else if (currentMode == MODE_SLEEP) {
    if (mascotState == M_AT_DESK) {
      enterCharMode(false);
      startBedtimeWalk();
    } else {
      enterCharMode(true);
    }
  }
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
  else if (cmd == "MODE:SLEEP") {
    if (currentMode != MODE_CHAR && currentMode != MODE_SLEEP) enterCharMode(false);
    currentMode = MODE_SLEEP;
    startBedtimeWalk();
  }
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
  pinMode(TFT_LED, OUTPUT);
  analogWrite(TFT_LED, 255);
  pinMode(MODE_BTN_PIN, INPUT_PULLUP);

  SPI.begin(TFT_CLK, -1, TFT_MOSI, TFT_CS);
  tft.begin(40000000);
  tft.setRotation(1);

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
    if (currentMode == MODE_CLOCK) switchMode(MODE_CHAR);
    else if (currentMode == MODE_CHAR && mascotState == M_AT_DESK) { currentMode = MODE_SLEEP; startBedtimeWalk(); }
    else switchMode(MODE_CLOCK);
  }

  if (!wifiSynced && WiFi.status() == WL_CONNECTED) {
    syncFromNTP();
    if (wifiSynced && currentMode == MODE_CLOCK) updateClockMode(true);
  }

  // Automatic 10:00 PM - 6:00 AM Sleep Schedule
  if (wifiSynced) {
    bool shouldSleep = isNightSleepHours(hours);
    if (shouldSleep && !autoSleepActive) {
      autoSleepActive = true;
      if (currentMode != MODE_CHAR && currentMode != MODE_SLEEP) enterCharMode(false);
      currentMode = MODE_SLEEP;
      startBedtimeWalk();
    } else if (!shouldSleep && autoSleepActive) {
      autoSleepActive = false;
      if (currentMode == MODE_SLEEP || mascotState == M_SLEEPING) {
        currentMode = MODE_CHAR;
        wakeUpToDesk();
      }
    }
  }

  if (millis() - lastAnimTick >= 33) {
    lastAnimTick = millis();
    if (currentMode == MODE_CLOCK) animClockBar();
    else if (currentMode == MODE_CHAR || currentMode == MODE_SLEEP) animCharMode();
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


