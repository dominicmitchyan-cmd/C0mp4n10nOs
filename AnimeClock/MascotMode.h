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

