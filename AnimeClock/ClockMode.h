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
