#pragma once
#include <Adafruit_GFX.h>

extern int hours;

struct RoomTheme {
  uint16_t leftWall, backWall, trim;
  uint16_t floorLight, floorDark;
  uint16_t sky;
  bool lampOn, isNight;
};

RoomTheme theme;
int lastThemePeriod = -1;

int getTimePeriod(int h) {
  if (h >= 6 && h < 12) return 0;   // Morning
  if (h >= 12 && h < 18) return 1;  // Afternoon
  if (h >= 18 && h < 20) return 2;  // Sunset
  return 3;                         // Night
}

void updateRoomTheme() {
  lastThemePeriod = getTimePeriod(hours);
  if (lastThemePeriod == 0) {
    theme = { 0xCE59, 0xDF1B, 0x9CD3, 0xB46A, 0x9387, 0x667F, false, false };
  } else if (lastThemePeriod == 1) {
    theme = { 0xB596, 0xD6BA, 0x8C51, 0xA3E9, 0x8306, 0x4D9F, false, false };
  } else if (lastThemePeriod == 2) {
    theme = { 0x7A8F, 0x9373, 0x5189, 0x7286, 0x51C4, 0xFA68, true, false };
  } else {
    theme = { 0x18E6, 0x2148, 0x1084, 0x51A3, 0x38E2, 0x0843, true, true };
  }
}

template <typename GFX>
void fillQuad(GFX& g, int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3, uint16_t col) {
  g.fillTriangle(x0, y0, x1, y1, x2, y2, col);
  g.fillTriangle(x0, y0, x2, y2, x3, y3, col);
}

template <typename GFX>
void renderRoomSlice(GFX& g, int ox, int oy) {
  // 1. 3D Corner Walls & Perspective Wood Floor
  g.fillRect(56 - ox, 0 - oy, 264, 168, theme.backWall);
  fillQuad(g, 0 - ox, 0 - oy, 56 - ox, 0 - oy, 56 - ox, 168 - oy, 0 - ox, 198 - oy, theme.leftWall);
  g.drawLine(56 - ox, 0 - oy, 56 - ox, 168 - oy, theme.trim);

  g.fillRect(56 - ox, 162 - oy, 264, 6, theme.trim);
  fillQuad(g, 0 - ox, 192 - oy, 56 - ox, 162 - oy, 56 - ox, 168 - oy, 0 - ox, 198 - oy, theme.trim);

  g.fillRect(0 - ox, 168 - oy, 320, 72, theme.floorLight);
  fillQuad(g, 0 - ox, 0 - oy, 56 - ox, 0 - oy, 56 - ox, 168 - oy, 0 - ox, 198 - oy, theme.leftWall);
  fillQuad(g, 0 - ox, 192 - oy, 56 - ox, 162 - oy, 56 - ox, 168 - oy, 0 - ox, 198 - oy, theme.trim);

  for (int y = 178; y < 240; y += 14) {
    g.drawFastHLine(56 - ox, y - oy, 264, theme.floorDark);
    g.drawLine(0 - ox, y + 30 - oy, 56 - ox, y - oy, theme.floorDark);
  }
  g.drawLine(120 - ox, 168 - oy, 95 - ox, 240 - oy, theme.floorDark);
  g.drawLine(210 - ox, 168 - oy, 225 - ox, 240 - oy, theme.floorDark);

  // 2. 3D Angled Window on Left Wall
  fillQuad(g, 8 - ox, 24 - oy, 46 - ox, 12 - oy, 46 - ox, 86 - oy, 8 - ox, 104 - oy, 0xFFFF);
  fillQuad(g, 12 - ox, 28 - oy, 42 - ox, 18 - oy, 42 - ox, 80 - oy, 12 - ox, 96 - oy, theme.sky);
  g.drawLine(27 - ox, 23 - oy, 27 - ox, 88 - oy, 0xFFFF);
  g.drawLine(12 - ox, 62 - oy, 42 - ox, 49 - oy, 0xFFFF);
  if (theme.isNight) g.fillCircle(20 - ox, 40 - oy, 3, 0xFFE0);
  else g.fillCircle(34 - ox, 32 - oy, 4, 0xFFE0);

  // 3. 3D Standing Bookshelf (Back-Left Corner)
  fillQuad(g, 60 - ox, 34 - oy, 92 - ox, 34 - oy, 100 - ox, 39 - oy, 68 - ox, 39 - oy, 0xB46A);
  g.fillRect(60 - ox, 34 - oy, 32, 134, 0x8263);
  fillQuad(g, 92 - ox, 34 - oy, 100 - ox, 39 - oy, 100 - ox, 172 - oy, 92 - ox, 168 - oy, 0x51A2);
  g.drawRect(60 - ox, 34 - oy, 32, 134, 0x30C0);

  int shelfY[4] = { 42, 72, 102, 132 };
  for (int s = 0; s < 4; s++) {
    g.fillRect(63 - ox, shelfY[s] - oy, 26, 25, 0x4101);
    g.fillRect(63 - ox, shelfY[s] + 22 - oy, 26, 3, 0x9304);
  }
  g.fillRect(65 - ox, 48 - oy, 5, 16, 0xF8B2);
  g.fillRect(71 - ox, 50 - oy, 5, 14, 0x07FF);
  g.fillRect(77 - ox, 47 - oy, 6, 17, 0xFFE0);
  g.fillRect(65 - ox, 78 - oy, 6, 16, 0x3B7D);
  g.fillRect(72 - ox, 80 - oy, 5, 14, 0xF800);
  g.fillCircle(83 - ox, 88 - oy, 4, 0x07E0);
  g.fillRect(66 - ox, 108 - oy, 5, 16, 0x07FF);
  g.fillRect(72 - ox, 109 - oy, 5, 15, 0xF8B2);
  g.fillRect(78 - ox, 107 - oy, 6, 17, 0x07E0);

  // 4. 3D Study Table & Chair (Left-Center)
  fillQuad(g, 66 - ox, 118 - oy, 90 - ox, 118 - oy, 94 - ox, 122 - oy, 70 - ox, 122 - oy, 0x549F);
  g.fillRect(66 - ox, 118 - oy, 24, 22, 0x3B7D);
  g.drawRect(66 - ox, 118 - oy, 24, 22, 0x0000);
  g.fillRect(76 - ox, 140 - oy, 5, 38, 0x4208);
  g.fillRect(64 - ox, 178 - oy, 28, 4, 0x4208);

  // Study Lamp & Mini Monitor on Table
  g.fillRect(28 - ox, 130 - oy, 14, 3, 0x7BEF);
  g.drawLine(34 - ox, 130 - oy, 30 - ox, 112 - oy, 0x7BEF);
  g.drawLine(30 - ox, 112 - oy, 40 - ox, 104 - oy, 0x7BEF);
  g.fillTriangle(34 - ox, 108 - oy, 50 - ox, 108 - oy, 42 - ox, 98 - oy, theme.lampOn ? 0xFFE0 : 0xD69A);
  if (theme.lampOn) g.fillTriangle(34 - ox, 108 - oy, 50 - ox, 108 - oy, 58 - ox, 134 - oy, 0x5288);

  g.fillRect(62 - ox, 106 - oy, 28, 19, 0x2104);
  g.fillRect(64 - ox, 108 - oy, 24, 14, 0x05BF);
  g.fillRect(74 - ox, 125 - oy, 4, 5, 0x7BEF);
  g.fillRect(69 - ox, 130 - oy, 14, 2, 0x7BEF);
  g.fillRect(96 - ox, 126 - oy, 22, 5, 0xF8B2);
  g.fillRect(98 - ox, 121 - oy, 20, 5, 0xFFE0);

  // 3D Study Table Top, Apron, Right Side Edge & 4 Legs
  fillQuad(g, 24 - ox, 128 - oy, 126 - ox, 128 - oy, 114 - ox, 138 - oy, 12 - ox, 138 - oy, 0xC50B);
  g.fillRect(12 - ox, 138 - oy, 102, 11, 0x8263);
  fillQuad(g, 114 - ox, 138 - oy, 126 - ox, 128 - oy, 126 - ox, 139 - oy, 114 - ox, 149 - oy, 0x51A2);
  g.drawRect(12 - ox, 138 - oy, 102, 11, 0x30C0);
  g.fillRect(86 - ox, 142 - oy, 14, 3, 0xFFE0);
  g.fillRect(16 - ox, 149 - oy, 7, 58, 0x8263);
  g.fillRect(104 - ox, 149 - oy, 7, 58, 0x8263);
  g.fillRect(119 - ox, 139 - oy, 6, 56, 0x51A2);
  g.fillRect(28 - ox, 149 - oy, 5, 48, 0x51A2);

  // 5. 3D Kid's Bed (Right Side)
  g.fillRoundRect(154 - ox, 186 - oy, 156, 10, 4, theme.floorDark);
  fillQuad(g, 286 - ox, 90 - oy, 304 - ox, 94 - oy, 304 - ox, 192 - oy, 286 - ox, 192 - oy, 0x51A2);
  g.fillRoundRect(280 - ox, 92 - oy, 14, 100, 3, 0x9304);
  g.fillRoundRect(150 - ox, 142 - oy, 12, 50, 3, 0x9304);

  g.fillRoundRect(160 - ox, 146 - oy, 122, 24, 5, 0xEF7D);
  g.fillRoundRect(246 - ox, 128 - oy, 32, 20, 7, 0xCE79);
  g.fillRoundRect(244 - ox, 126 - oy, 32, 20, 7, 0xFFFF);

  g.fillRoundRect(158 - ox, 154 - oy, 98, 22, 5, 0x2A99);
  g.fillRect(158 - ox, 162 - oy, 98, 4, 0x07FF);
  g.fillRoundRect(244 - ox, 152 - oy, 12, 24, 4, 0x867F);

  g.fillRect(158 - ox, 174 - oy, 124, 12, 0x8263);
  g.drawRect(158 - ox, 174 - oy, 124, 12, 0x30C0);
}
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
