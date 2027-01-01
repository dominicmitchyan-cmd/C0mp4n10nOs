#pragma once
#include <math.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>
#include "Room3D.h"

extern Adafruit_ILI9341 tft;
extern XPT2046_Touchscreen ts;

GFXcanvas16 mascotCanvas(156, 136);
const int CANV_X = 52;
const int CANV_Y = 66;

unsigned long waveUntil = 0;
bool prevBlinking = false;
bool prevWaving = false;
int prevTypeFrame = -1;

#define M_HEAD_FILL   0x2965
#define M_OUTLINE     0x0000
#define M_SHIRT_CYAN  0x065F
#define M_PANTS_PINK  0xF8B2
#define M_SHOE_WHITE  0xFFFF
#define M_HAND_GREY   0x4208

#define CRT_BEIGE     0xDEDB
#define CRT_SHADE     0xAD55
#define CRT_SCREEN_BG 0x0184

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

void drawOldSchoolCRT(int typeFrame, bool isWaving) {
  int mx = 66 - CANV_X;
  int my = 94 - CANV_Y;

  mascotCanvas.fillRect(mx, my + 28, 38, 9, CRT_BEIGE);
  mascotCanvas.drawRect(mx, my + 28, 38, 9, M_OUTLINE);
  mascotCanvas.fillRect(mx + 20, my + 31, 12, 2, M_OUTLINE);
  mascotCanvas.drawPixel(mx + 5, my + 32, 0x07E0);

  fillQuad(mascotCanvas, mx - 4, my + 4, mx + 8, my, mx + 8, my + 28, mx - 4, my + 24, CRT_SHADE);
  mascotCanvas.fillRoundRect(mx + 6, my, 32, 28, 3, CRT_BEIGE);
  mascotCanvas.drawRoundRect(mx + 6, my, 32, 28, 3, M_OUTLINE);

  mascotCanvas.fillRect(mx + 12, my + 4, 22, 19, CRT_SCREEN_BG);
  mascotCanvas.drawRect(mx + 12, my + 4, 22, 19, M_OUTLINE);

  if (isWaving) {
    mascotCanvas.fillRect(mx + 16, my + 8, 14, 11, 0x07FF);
    mascotCanvas.drawFastHLine(mx + 19, my + 13, 8, M_OUTLINE);
  } else {
    int ballY = my + 10 + (typeFrame * 3);
    mascotCanvas.fillRect(mx + 15, my + 8, 2, 10, 0x07E0);
    mascotCanvas.fillRect(mx + 29, my + 11, 2, 8, 0xF8B2);
    mascotCanvas.fillRect(mx + 20 + (typeFrame * 2), ballY, 3, 3, 0xFFE0);
  }

  fillQuad(mascotCanvas, mx + 36, my + 32, mx + 52, my + 32, mx + 48, my + 37, mx + 32, my + 37, CRT_BEIGE);
  mascotCanvas.drawLine(mx + 32, my + 37, mx + 48, my + 37, M_OUTLINE);
  mascotCanvas.fillRoundRect(mx + 42, my + 27, 7, 4, 2, CRT_SHADE);
}

void renderMascotAtDesk(bool blinking, float waveAngle, bool isWaving, int typeFrame) {
  renderRoomSlice(mascotCanvas, CANV_X, CANV_Y);
  drawOldSchoolCRT(typeFrame, isWaving);

  int cx = 146 - CANV_X;
  int cy = 114 - CANV_Y;

  // Swivel Chair
  mascotCanvas.fillRoundRect(cx + 16, cy + 4, 9, 28, 3, 0x2A99);
  mascotCanvas.drawRoundRect(cx + 16, cy + 4, 9, 28, 3, M_OUTLINE);
  mascotCanvas.fillRoundRect(cx - 12, cy + 28, 34, 7, 3, 0x3B7D);
  mascotCanvas.drawRoundRect(cx - 12, cy + 28, 34, 7, 3, M_OUTLINE);
  mascotCanvas.fillRect(cx + 2, cy + 35, 5, 34, 0x3186);
  mascotCanvas.fillRect(cx - 12, cy + 68, 32, 4, 0x3186);
  mascotCanvas.fillCircle(cx - 10, cy + 73, 2, M_OUTLINE);
  mascotCanvas.fillCircle(cx + 18, cy + 73, 2, M_OUTLINE);

  // Hot-Pink Shorts
  mascotCanvas.fillRoundRect(cx - 14, cy + 22, 22, 10, 3, M_PANTS_PINK);
  mascotCanvas.drawRoundRect(cx - 14, cy + 22, 22, 10, 3, M_OUTLINE);

  // Legs & White Sneakers
  mascotCanvas.fillRect(cx - 12, cy + 32, 4, 16, M_OUTLINE);
  mascotCanvas.fillRect(cx - 5,  cy + 32, 4, 16, M_OUTLINE);

  mascotCanvas.fillRoundRect(cx - 21, cy + 46, 13, 10, 4, M_SHOE_WHITE);
  mascotCanvas.drawRoundRect(cx - 21, cy + 46, 13, 10, 4, M_OUTLINE);
  mascotCanvas.drawFastHLine(cx - 18, cy + 50, 5, M_OUTLINE);

  mascotCanvas.fillRoundRect(cx - 13, cy + 48, 13, 10, 4, M_SHOE_WHITE);
  mascotCanvas.drawRoundRect(cx - 13, cy + 48, 13, 10, 4, M_OUTLINE);
  mascotCanvas.drawFastHLine(cx - 10, cy + 52, 5, M_OUTLINE);

  // Left Arm (Reaching forward to keyboard/mouse)
  int typeBob = isWaving ? 0 : (typeFrame * 2);
  drawThickSeg(mascotCanvas, cx - 10, cy + 14, cx - 22, cy + 18, 2, M_OUTLINE);
  drawThickSeg(mascotCanvas, cx - 22, cy + 18, cx - 32, cy + 15 - typeBob, 2, M_OUTLINE);
  mascotCanvas.fillCircle(cx - 32, cy + 15 - typeBob, 4, M_HAND_GREY);
  mascotCanvas.drawCircle(cx - 32, cy + 15 - typeBob, 4, M_OUTLINE);

  // Cyan-Blue T-Shirt Torso
  mascotCanvas.fillRoundRect(cx - 12, cy + 6, 24, 18, 4, M_SHIRT_CYAN);
  mascotCanvas.drawRoundRect(cx - 12, cy + 6, 24, 18, 4, M_OUTLINE);

  // Right Arm (Clean arm with no triangle sleeve!)
  if (isWaving) {
    int rShX = cx + 8, rShY = cy + 13;
    int rElX = cx + 19, rElY = cy + 12;
    int rHdX = cx + 23 + (int)(waveAngle * 8.0f);
    int rHdY = cy - 1  + (int)(fabs(waveAngle) * 3.0f);
    drawThickSeg(mascotCanvas, rShX, rShY, rElX, rElY, 2, M_OUTLINE);
    drawThickSeg(mascotCanvas, rElX, rElY, rHdX, rHdY, 2, M_OUTLINE);
    mascotCanvas.fillCircle(rHdX, rHdY, 5, M_HAND_GREY);
    mascotCanvas.drawCircle(rHdX, rHdY, 5, M_OUTLINE);
  } else {
    int rTypeBob = (1 - typeFrame) * 2;
    drawThickSeg(mascotCanvas, cx + 2, cy + 14, cx - 14, cy + 20, 2, M_OUTLINE);
    drawThickSeg(mascotCanvas, cx - 14, cy + 20, cx - 26, cy + 16 - rTypeBob, 2, M_OUTLINE);
    mascotCanvas.fillCircle(cx - 26, cy + 16 - rTypeBob, 4, M_HAND_GREY);
    mascotCanvas.drawCircle(cx - 26, cy + 16 - rTypeBob, 4, M_OUTLINE);
  }

  // Spiky Charcoal Head (Clean bottom edge — zero stray pixels!)
  mascotCanvas.fillRoundRect(cx - 19, cy - 16, 38, 22, 6, M_HEAD_FILL);
  drawOutlinedSpike(cx - 20, cy - 25, cx - 19, cy - 10, cx - 7, cy - 15);
  drawOutlinedSpike(cx,      cy - 29, cx - 8,  cy - 14, cx + 8, cy - 14);
  drawOutlinedSpike(cx + 20, cy - 25, cx + 7,  cy - 15, cx + 19, cy - 10);
  drawOutlinedSpike(cx - 29, cy - 4,  cx - 18, cy - 13, cx - 17, cy + 2);
  drawOutlinedSpike(cx + 29, cy - 4,  cx + 18, cy - 13, cx + 17, cy + 2);
  mascotCanvas.drawRoundRect(cx - 19, cy - 16, 38, 22, 6, M_OUTLINE);
  // Re-fill inner head core slightly so inner spike seams stay smooth
  mascotCanvas.fillRoundRect(cx - 17, cy - 14, 34, 18, 5, M_HEAD_FILL);

  // Big White Oval Eyes
  int eyeShiftX = isWaving ? 0 : -5;
  if (blinking) {
    mascotCanvas.fillRoundRect(cx - 12 + eyeShiftX, cy - 5, 9, 3, 1, 0xFFFF);
    mascotCanvas.fillRoundRect(cx + 3  + eyeShiftX, cy - 5, 9, 3, 1, 0xFFFF);
  } else {
    mascotCanvas.fillRoundRect(cx - 12 + eyeShiftX, cy - 12, 9, 14, 4, 0xFFFF);
    mascotCanvas.drawRoundRect(cx - 12 + eyeShiftX, cy - 12, 9, 14, 4, M_OUTLINE);
    mascotCanvas.fillRoundRect(cx + 3  + eyeShiftX, cy - 12, 9, 14, 4, 0xFFFF);
    mascotCanvas.drawRoundRect(cx + 3  + eyeShiftX, cy - 12, 9, 14, 4, M_OUTLINE);
  }

  tft.drawRGBBitmap(CANV_X, CANV_Y, mascotCanvas.getBuffer(), 156, 136);
}

void enterCharMode() {
  waveUntil = 0;
  prevWaving = false;
  prevTypeFrame = -1;
  updateRoomTheme();
  renderRoomSlice(tft, 0, 0);
  renderMascotAtDesk(false, 0.0f, false, 0);
}

void animCharMode() {
  if (ts.touched()) {
    waveUntil = millis() + 2600;
  }

  if (getTimePeriod(hours) != lastThemePeriod) {
    updateRoomTheme();
    renderRoomSlice(tft, 0, 0);
  }

  unsigned long t = millis();
  bool isWaving = (t < waveUntil);
  bool blinking = ((t % 3200) < 150);
  int typeFrame = (t / 280) % 2;
  float waveAngle = isWaving ? sin(t / 150.0f) : 0.0f;

  if (isWaving || isWaving != prevWaving || blinking != prevBlinking || typeFrame != prevTypeFrame) {
    prevWaving = isWaving;
    prevBlinking = blinking;
    prevTypeFrame = typeFrame;
    renderMascotAtDesk(blinking, waveAngle, isWaving, typeFrame);
  }
}

