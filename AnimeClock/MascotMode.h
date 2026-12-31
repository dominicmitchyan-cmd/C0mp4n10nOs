#pragma once
#include <math.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>
#include "Room3D.h"

extern Adafruit_ILI9341 tft;
extern XPT2046_Touchscreen ts;

GFXcanvas16 mascotCanvas(130, 130);
const int CANV_X = 148;
const int CANV_Y = 38;

unsigned long waveUntil = 0;
bool prevBlinking = false;

#define M_HEAD_FILL   0x2965
#define M_OUTLINE     0x0000
#define M_SHIRT_CYAN  0x065F
#define M_PANTS_PINK  0xF8B2
#define M_SHOE_WHITE  0xFFFF
#define M_HAND_GREY   0x4208

template <typename GFX>
void drawThickSeg(GFX& g, int x0, int y0, int x1, int y1, int r, uint16_t col) {
  int steps = max(abs(x1 - x0), abs(y1 - y0));
  if (steps == 0) { g.fillCircle(x0, y0, r, col); return; }
  for (int i = 0; i <= steps; i++) {
    int x = x0 + (x1 - x0) * i / steps;
    int y = y0 + (y1 - y0) * i / steps;
    g.fillCircle(x, y, r, col);
  }
}

void drawOutlinedSpike(int x0, int y0, int x1, int y1, int x2, int y2) {
  mascotCanvas.fillTriangle(x0, y0, x1, y1, x2, y2, M_HEAD_FILL);
  mascotCanvas.drawLine(x0, y0, x1, y1, M_OUTLINE);
  mascotCanvas.drawLine(x0, y0, x2, y2, M_OUTLINE);
}

void renderMascotOnCanvas(bool blinking, float waveAngle, bool isWaving) {
  renderRoomSlice(mascotCanvas, CANV_X, CANV_Y);

  int cx = 216 - CANV_X;
  int cy = 102 - CANV_Y;

  mascotCanvas.fillRoundRect(cx - 24, cy + 54, 48, 6, 3, 0x9CD3);

  // Hot-Pink Shorts
  mascotCanvas.fillRect(cx - 14, cy + 26, 9, 13, M_PANTS_PINK);
  mascotCanvas.drawRect(cx - 14, cy + 26, 9, 13, M_OUTLINE);
  mascotCanvas.fillRect(cx + 5, cy + 26, 9, 13, M_PANTS_PINK);
  mascotCanvas.drawRect(cx + 5, cy + 26, 9, 13, M_OUTLINE);

  // Black Legs & White Sneakers with Laces
  mascotCanvas.fillRect(cx - 11, cy + 39, 4, 12, M_OUTLINE);
  mascotCanvas.fillRect(cx + 7,  cy + 39, 4, 12, M_OUTLINE);

  mascotCanvas.fillRoundRect(cx - 17, cy + 49, 14, 11, 5, M_SHOE_WHITE);
  mascotCanvas.drawRoundRect(cx - 17, cy + 49, 14, 11, 5, M_OUTLINE);
  mascotCanvas.drawFastHLine(cx - 13, cy + 53, 6, M_OUTLINE);
  mascotCanvas.drawFastHLine(cx - 13, cy + 56, 6, M_OUTLINE);

  mascotCanvas.fillRoundRect(cx + 3, cy + 49, 14, 11, 5, M_SHOE_WHITE);
  mascotCanvas.drawRoundRect(cx + 3, cy + 49, 14, 11, 5, M_OUTLINE);
  mascotCanvas.drawFastHLine(cx + 7, cy + 53, 6, M_OUTLINE);
  mascotCanvas.drawFastHLine(cx + 7, cy + 56, 6, M_OUTLINE);

  // Left Resting Arm
  drawThickSeg(mascotCanvas, cx - 22, cy + 16, cx - 30, cy + 24, 2, M_OUTLINE);
  drawThickSeg(mascotCanvas, cx - 30, cy + 24, cx - 26, cy + 32, 2, M_OUTLINE);
  mascotCanvas.fillCircle(cx - 26, cy + 32, 5, M_HAND_GREY);
  mascotCanvas.drawCircle(cx - 26, cy + 32, 5, M_OUTLINE);

  // Right Waving Arm (waves smoothly on tap!)
  int rHdX = cx + 33 + (isWaving ? (int)(waveAngle * 8.0f) : 0);
  int rHdY = cy + 7  + (isWaving ? (int)(fabs(waveAngle) * 3.0f) : 0);
  drawThickSeg(mascotCanvas, cx + 22, cy + 16, cx + 31, cy + 18, 2, M_OUTLINE);
  drawThickSeg(mascotCanvas, cx + 31, cy + 18, rHdX, rHdY, 2, M_OUTLINE);
  mascotCanvas.fillCircle(rHdX, rHdY, 5, M_HAND_GREY);
  mascotCanvas.drawCircle(rHdX, rHdY, 5, M_OUTLINE);

  // Cyan T-Shirt with Sleeves & V-Hem
  mascotCanvas.fillTriangle(cx - 16, cy + 8, cx - 28, cy + 16, cx - 18, cy + 21, M_SHIRT_CYAN);
  mascotCanvas.drawLine(cx - 16, cy + 8, cx - 28, cy + 16, M_OUTLINE);
  mascotCanvas.drawLine(cx - 28, cy + 16, cx - 18, cy + 21, M_OUTLINE);

  mascotCanvas.fillTriangle(cx + 16, cy + 8, cx + 28, cy + 16, cx + 18, cy + 21, M_SHIRT_CYAN);
  mascotCanvas.drawLine(cx + 16, cy + 8, cx + 28, cy + 16, M_OUTLINE);
  mascotCanvas.drawLine(cx + 28, cy + 16, cx + 18, cy + 21, M_OUTLINE);

  mascotCanvas.fillRect(cx - 18, cy + 8, 36, 17, M_SHIRT_CYAN);
  mascotCanvas.fillTriangle(cx - 18, cy + 25, cx + 18, cy + 25, cx, cy + 31, M_SHIRT_CYAN);
  mascotCanvas.drawLine(cx - 18, cy + 18, cx - 18, cy + 25, M_OUTLINE);
  mascotCanvas.drawLine(cx + 18, cy + 18, cx + 18, cy + 25, M_OUTLINE);
  mascotCanvas.drawLine(cx - 18, cy + 25, cx, cy + 31, M_OUTLINE);
  mascotCanvas.drawLine(cx + 18, cy + 25, cx, cy + 31, M_OUTLINE);

  // Spiky Charcoal Head
  mascotCanvas.fillRoundRect(cx - 20, cy - 16, 40, 24, 6, M_HEAD_FILL);
  drawOutlinedSpike(cx - 22, cy - 26, cx - 22, cy - 10, cx - 8, cy - 16);
  drawOutlinedSpike(cx, cy - 31, cx - 9, cy - 15, cx + 9, cy - 15);
  drawOutlinedSpike(cx + 22, cy - 26, cx + 8, cy - 16, cx + 22, cy - 10);
  drawOutlinedSpike(cx - 33, cy - 4, cx - 20, cy - 14, cx - 18, cy + 4);
  drawOutlinedSpike(cx + 33, cy - 4, cx + 20, cy - 14, cx + 18, cy + 4);
  mascotCanvas.drawFastHLine(cx - 22, cy + 8, 44, M_OUTLINE);

  // Big White Vertical Oval Eyes
  if (blinking) {
    mascotCanvas.fillRoundRect(cx - 14, cy - 5, 10, 3, 1, 0xFFFF);
    mascotCanvas.fillRoundRect(cx + 4,  cy - 5, 10, 3, 1, 0xFFFF);
  } else {
    mascotCanvas.fillRoundRect(cx - 14, cy - 13, 10, 16, 5, 0xFFFF);
    mascotCanvas.drawRoundRect(cx - 14, cy - 13, 10, 16, 5, M_OUTLINE);
    mascotCanvas.fillRoundRect(cx + 4,  cy - 13, 10, 16, 5, 0xFFFF);
    mascotCanvas.drawRoundRect(cx + 4,  cy - 13, 10, 16, 5, M_OUTLINE);
  }

  tft.drawRGBBitmap(CANV_X, CANV_Y, mascotCanvas.getBuffer(), 130, 130);
}

void enterCharMode() {
  waveUntil = 0;
  updateRoomTheme();
  renderRoomSlice(tft, 0, 0);
  renderMascotOnCanvas(false, 0.0f, false);
}

void animCharMode() {
  if (ts.touched()) waveUntil = millis() + 2600;
  if (getTimePeriod(hours) != lastThemePeriod) {
    updateRoomTheme();
    renderRoomSlice(tft, 0, 0);
  }

  unsigned long t = millis();
  bool isWaving = (t < waveUntil);
  bool blinking = ((t % 3200) < 160);
  float waveAngle = isWaving ? sin(t / 150.0f) : 0.0f;

  if (isWaving || blinking != prevBlinking) {
    prevBlinking = blinking;
    renderMascotOnCanvas(blinking, waveAngle, isWaving);
  }
}
