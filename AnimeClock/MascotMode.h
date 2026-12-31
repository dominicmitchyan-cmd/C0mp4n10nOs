#pragma once
#include <math.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <XPT2046_Touchscreen.h>

extern Adafruit_ILI9341 tft;
extern XPT2046_Touchscreen ts;
extern int hours;

// Off-screen buffer (140x130) stops all arm phasing/flicker
GFXcanvas16 mascotCanvas(140, 130);
const int CANV_X = 115;
const int CANV_Y = 38;

unsigned long waveUntil = 0;
bool prevBlinking = false;
int lastThemePeriod = -1;

struct RoomTheme {
  uint16_t wallTop, wallBot, trim;
  uint16_t floorLight, floorDark;
  uint16_t sky, sunBeam;
  bool lampOn, isNight;
};

RoomTheme theme;

int getTimePeriod(int h) {
  if (h >= 6 && h < 12) return 0;   // Morning
  if (h >= 12 && h < 18) return 1;  // Afternoon
  if (h >= 18 && h < 20) return 2;  // Sunset
  return 3;                         // Night
}

void updateRoomTheme() {
  lastThemePeriod = getTimePeriod(hours);
  if (lastThemePeriod == 0) {
    theme = { 0xDF1B, 0xCE59, 0xAD55, 0xB46A, 0x9387, 0x667F, 0xF79B, false, false };
  } else if (lastThemePeriod == 1) {
    theme = { 0xD6BA, 0xC618, 0x9CD3, 0xA3E9, 0x8306, 0x4D9F, 0xEF38, false, false };
  } else if (lastThemePeriod == 2) {
    theme = { 0x9373, 0x7A8F, 0x59AA, 0x7286, 0x51C4, 0xFA68, 0x9B72, true, false };
  } else {
    theme = { 0x2148, 0x18E6, 0x1084, 0x51A3, 0x38E2, 0x0843, 0x298A, true, true };
  }
}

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

template <typename GFX>
void renderRoomSlice(GFX& g, int ox, int oy) {
  // 1. Two-tone shaded wall & perspective wood floor
  g.fillRect(0 - ox, 0 - oy, 320, 110, theme.wallTop);
  g.fillRect(0 - ox, 110 - oy, 320, 62, theme.wallBot);
  g.fillRect(0 - ox, 172 - oy, 320, 6, theme.trim);
  g.drawFastHLine(0 - ox, 172 - oy, 320, 0x0000);

  g.fillRect(0 - ox, 178 - oy, 320, 62, theme.floorLight);
  for (int y = 188; y < 240; y += 14) {
    g.drawFastHLine(0 - ox, y - oy, 320, theme.floorDark);
  }
  g.drawLine(70 - ox, 178 - oy, 40 - ox, 240 - oy, theme.floorDark);
  g.drawLine(160 - ox, 178 - oy, 160 - ox, 240 - oy, theme.floorDark);
  g.drawLine(250 - ox, 178 - oy, 280 - ox, 240 - oy, theme.floorDark);

  g.fillTriangle(24 - ox, 178 - oy, 96 - ox, 178 - oy, 128 - ox, 224 - oy, theme.sunBeam);
  g.fillTriangle(24 - ox, 178 - oy, 48 - ox, 224 - oy, 128 - ox, 224 - oy, theme.sunBeam);

  // 2. 3D-Recessed Kid's Window (Left)
  g.fillRoundRect(16 - ox, 16 - oy, 76, 68, 5, 0x8C51);
  g.fillRoundRect(18 - ox, 18 - oy, 72, 64, 4, 0xFFFF);
  g.fillRect(23 - ox, 23 - oy, 29, 25, theme.sky);
  g.fillRect(56 - ox, 23 - oy, 29, 25, theme.sky);
  g.fillRect(23 - ox, 52 - oy, 29, 25, theme.sky);
  g.fillRect(56 - ox, 52 - oy, 29, 25, theme.sky);
  if (theme.isNight) {
    g.fillCircle(36 - ox, 34 - oy, 5, 0xFFE0);
    g.fillCircle(39 - ox, 32 - oy, 4, theme.sky);
    g.fillPixel(68 - ox, 32 - oy, 0xFFFF);
    g.fillPixel(74 - ox, 62 - oy, 0xFFFF);
  } else {
    g.fillCircle(68 - ox, 34 - oy, 6, 0xFFE0);
    g.fillCircle(34 - ox, 38 - oy, 4, 0xFFFF);
    g.fillCircle(39 - ox, 38 - oy, 5, 0xFFFF);
  }
  g.fillRect(13 - ox, 82 - oy, 82, 5, 0xFFFF);
  g.fillRect(13 - ox, 87 - oy, 82, 3, 0x9CD3);

  // 3. Kid's Wall Shelf & Toys/Books
  g.fillRect(108 - ox, 56 - oy, 64, 5, 0x9304);
  g.fillRect(108 - ox, 61 - oy, 64, 3, 0x51A2);
  g.fillRect(114 - ox, 40 - oy, 6, 16, 0xF8B2);
  g.fillRect(121 - ox, 42 - oy, 6, 14, 0x07FF);
  g.fillRect(128 - ox, 39 - oy, 7, 17, 0xFFE0);
  g.fillCircle(154 - ox, 48 - oy, 7, 0x07E0);
  g.drawCircle(154 - ox, 48 - oy, 7, 0x0000);

  // 4. 3D Study Desk & Chair (Left Side)
  g.fillRoundRect(52 - ox, 114 - oy, 28, 22, 4, 0x3B7D);
  g.fillRoundRect(54 - ox, 116 - oy, 24, 18, 3, 0x549F);
  g.fillRect(63 - ox, 136 - oy, 6, 36, 0x4208);
  g.fillRect(50 - ox, 172 - oy, 32, 4, 0x4208);

  // Desk Lamp
  g.fillRect(22 - ox, 124 - oy, 14, 3, 0x7BEF);
  g.drawLine(28 - ox, 124 - oy, 24 - ox, 108 - oy, 0x7BEF);
  g.drawLine(24 - ox, 108 - oy, 34 - ox, 100 - oy, 0x7BEF);
  uint16_t shadeCol = theme.lampOn ? 0xFFE0 : 0xD69A;
  g.fillTriangle(28 - ox, 104 - oy, 44 - ox, 104 - oy, 36 - ox, 94 - oy, shadeCol);
  if (theme.lampOn) {
    g.fillTriangle(28 - ox, 104 - oy, 44 - ox, 104 - oy, 50 - ox, 127 - oy, 0x5288);
  }

  // Books & Pencil Cup on Desk
  g.fillRect(74 - ox, 121 - oy, 24, 6, 0x3B7D);
  g.fillRect(76 - ox, 115 - oy, 22, 6, 0xF8B2);
  g.fillRect(54 - ox, 116 - oy, 8, 11, 0x07FF);
  g.drawLine(56 - ox, 116 - oy, 54 - ox, 110 - oy, 0xFFE0);
  g.drawLine(60 - ox, 116 - oy, 62 - ox, 111 - oy, 0xF800);

  // 3D Desk Top, Drawer Apron & Legs
  g.fillTriangle(18 - ox, 124 - oy, 106 - ox, 124 - oy, 98 - ox, 131 - oy, 0xB46A);
  g.fillTriangle(18 - ox, 124 - oy, 98 - ox, 131 - oy, 10 - ox, 131 - oy, 0xB46A);
  g.fillRect(10 - ox, 131 - oy, 88, 10, 0x8263);
  g.drawRect(10 - ox, 131 - oy, 88, 10, 0x4101);
  g.fillRect(56 - ox, 135 - oy, 12, 2, 0xFFE0);
  g.fillRect(14 - ox, 141 - oy, 7, 52, 0x8263);
  g.fillRect(87 - ox, 141 - oy, 7, 52, 0x8263);
  g.fillRect(24 - ox, 141 - oy, 5, 44, 0x51A2);
  g.fillRect(96 - ox, 141 - oy, 5, 44, 0x51A2);

  // 5. 3D Kid's Bed (Right Side)
  g.fillRoundRect(126 - ox, 186 - oy, 176, 10, 4, theme.floorDark);
  g.fillRoundRect(278 - ox, 92 - oy, 18, 100, 4, 0x6182);
  g.fillRoundRect(274 - ox, 94 - oy, 16, 98, 4, 0x9304);
  g.fillRoundRect(122 - ox, 142 - oy, 14, 50, 4, 0x9304);

  g.fillRoundRect(132 - ox, 146 - oy, 144, 24, 6, 0xEF7D);
  g.fillRoundRect(236 - ox, 128 - oy, 36, 20, 8, 0xCE79);
  g.fillRoundRect(234 - ox, 126 - oy, 36, 20, 8, 0xFFFF);

  g.fillRoundRect(130 - ox, 154 - oy, 114, 22, 5, 0x2A99);
  g.fillRect(130 - ox, 162 - oy, 114, 4, 0x07FF);
  g.fillRoundRect(234 - ox, 152 - oy, 14, 24, 4, 0x867F);

  g.fillRect(130 - ox, 174 - oy, 146, 12, 0x8263);
  g.drawRect(130 - ox, 174 - oy, 146, 12, 0x4101);
}

void renderMascotOnCanvas(bool blinking, float waveAngle, bool isWaving) {
  renderRoomSlice(mascotCanvas, CANV_X, CANV_Y);

  int cx = 202 - CANV_X;
  int cy = 116 - CANV_Y;
  int r  = 29;

  // Bed shadow & dangling legs
  mascotCanvas.fillRoundRect(cx - 24, cy + r + 14, 48, 6, 3, 0x9CD3);
  drawThickSeg(mascotCanvas, cx - 10, cy + r - 3, cx - 14, cy + r + 16, 3, 0x0000);
  mascotCanvas.fillRoundRect(cx - 23, cy + r + 13, 13, 7, 3, 0x0000);
  mascotCanvas.drawFastHLine(cx - 21, cy + r + 14, 9, 0x528A);

  drawThickSeg(mascotCanvas, cx + 9, cy + r - 3, cx + 7, cy + r + 16, 3, 0x0000);
  mascotCanvas.fillRoundRect(cx - 2, cy + r + 13, 13, 7, 3, 0x0000);
  mascotCanvas.drawFastHLine(cx, cy + r + 14, 9, 0x528A);

  // Right resting arm
  drawThickSeg(mascotCanvas, cx + r - 3, cy + 4, cx + r + 13, cy + 17, 3, 0x0000);
  mascotCanvas.fillCircle(cx + r + 14, cy + 18, 5, 0x0000);

  // Left arm (rests calmly unless touched!)
  int shoulderX = cx - r + 3, shoulderY = cy + 2;
  if (isWaving) {
    int elbowX = shoulderX - 14, elbowY = shoulderY - 12;
    int handX  = elbowX - 4 + (int)(waveAngle * 13.0f);
    int handY  = elbowY - 18 + (int)(fabs(waveAngle) * 4.0f);
    drawThickSeg(mascotCanvas, shoulderX, shoulderY, elbowX, elbowY, 3, 0x0000);
    drawThickSeg(mascotCanvas, elbowX, elbowY, handX, handY, 3, 0x0000);
    mascotCanvas.fillCircle(handX, handY, 6, 0x0000);
    mascotCanvas.drawCircle(handX, handY, 6, 0x4208);
  } else {
    drawThickSeg(mascotCanvas, shoulderX, shoulderY, shoulderX - 13, shoulderY + 15, 3, 0x0000);
    mascotCanvas.fillCircle(shoulderX - 13, shoulderY + 15, 5, 0x0000);
  }

  // Spiky-surface pitch-black ball (28 short tight surface spikes)
  for (int i = 0; i < 28; i++) {
    float a = i * (3.14159f * 2.0f / 28);
    int spikeH = (i % 2 == 0) ? 6 : 4;
    int tipX = cx + (int)(cos(a) * (r + spikeH));
    int tipY = cy + (int)(sin(a) * (r + spikeH));
    int x1   = cx + (int)(cos(a - 0.14f) * (r - 2));
    int y1   = cy + (int)(sin(a - 0.14f) * (r - 2));
    int x2   = cx + (int)(cos(a + 0.14f) * (r - 2));
    int y2   = cy + (int)(sin(a + 0.14f) * (r - 2));
    mascotCanvas.fillTriangle(tipX, tipY, x1, y1, x2, y2, 0x0000);
    if (sin(a) < -0.2f) mascotCanvas.drawPixel(tipX, tipY, 0x528A);
  }

  mascotCanvas.fillCircle(cx, cy, r, 0x0000);
  mascotCanvas.drawCircle(cx, cy, r - 1, 0x2945);

  // Cartoon eyes & expression
  if (blinking) {
    mascotCanvas.fillRoundRect(cx - 17, cy - 5, 11, 3, 1, 0xFFFF);
    mascotCanvas.fillRoundRect(cx + 6,  cy - 5, 11, 3, 1, 0xFFFF);
  } else {
    mascotCanvas.fillCircle(cx - 11, cy - 5, 6, 0xFFFF);
    mascotCanvas.fillCircle(cx + 11, cy - 5, 6, 0xFFFF);
    mascotCanvas.fillCircle(cx - 12, cy - 5, 3, 0x0000);
    mascotCanvas.fillCircle(cx + 10, cy - 5, 3, 0x0000);
    mascotCanvas.fillCircle(cx - 13, cy - 7, 2, 0x07FF);
    mascotCanvas.fillCircle(cx + 9,  cy - 7, 2, 0x07FF);
  }

  if (isWaving) {
    mascotCanvas.fillCircle(cx, cy + 6, 5, 0xF8B2);
    mascotCanvas.fillRect(cx - 6, cy + 1, 12, 5, 0x0000);
  } else {
    mascotCanvas.drawFastHLine(cx - 5, cy + 6, 10, 0xFFFF);
    mascotCanvas.drawPixel(cx - 6, cy + 5, 0xFFFF);
    mascotCanvas.drawPixel(cx + 5, cy + 5, 0xFFFF);
  }

  tft.drawRGBBitmap(CANV_X, CANV_Y, mascotCanvas.getBuffer(), 140, 130);
}

void enterCharMode() {
  waveUntil = 0;
  updateRoomTheme();
  renderRoomSlice(tft, 0, 0);
  renderMascotOnCanvas(false, 0.0f, false);
}

void animCharMode() {
  // Trigger wave whenever you touch the screen!
  if (ts.touched()) {
    waveUntil = millis() + 2600;
  }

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
