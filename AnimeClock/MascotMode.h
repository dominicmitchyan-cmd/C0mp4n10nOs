#pragma once
#include <math.h>
#include <Adafruit_ILI9341.h>

extern Adafruit_ILI9341 tft;

// Cozy Cartoon Room Palette (RGB565)
#define WALL_COLOR     0x2148  // Deep Warm Indigo Wall
#define WALL_TRIM      0x31AA  // Baseboard / Molding
#define FLOOR_WOOD     0x61C3  // Warm Brown Wood Floor
#define FLOOR_LINE     0x4101  // Plank Lines
#define WINDOW_SKY     0x0843  // Night Sky
#define WINDOW_FRAME   0xD5B1  // Cream Window Frame
#define BED_WOOD       0x8263  // Wooden Headboard & Frame
#define BED_MATTRESS   0xEF7D  // Soft White Mattress
#define BED_BLANKET    0x3B7D  // Cozy Blue Blanket
#define BED_PILLOW     0xFFFF  // Fluffy White Pillow
#define TABLE_WOOD     0x9304  // Warm Side Table
#define LAMP_GLOW      0xFFE0  // Warm Yellow Lamp Shade
#define OUTLINE_DARK   0x0000  // Bold Cartoon Outline

// Pitch-Black Spiky Ball Mascot Palette
#define MASCOT_BLACK   0x0000  // Pure Pitch Black Body
#define MASCOT_RIM     0x3186  // Subtle Charcoal Rim Highlight
#define MASCOT_EYE     0xFFFF  // Big Cartoon White Eyes
#define MASCOT_PUPIL   0x0000  // Black Pupils
#define MASCOT_GLINT   0x07FF  // Cyan Cartoon Eye Sparkle
#define MASCOT_LIMB    0x0000  // Black Cartoon Arms & Legs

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

void drawRoomBackground() {
  // 1. Wall & Wood Floor
  tft.fillRect(0, 0, 320, 178, WALL_COLOR);
  tft.fillRect(0, 174, 320, 6, WALL_TRIM);
  tft.fillRect(0, 180, 320, 60, FLOOR_WOOD);
  tft.drawFastHLine(0, 180, 320, OUTLINE_DARK);
  tft.drawFastHLine(0, 200, 320, FLOOR_LINE);
  tft.drawFastHLine(0, 222, 320, FLOOR_LINE);

  // 2. Cartoon Window (Top-Left)
  tft.fillRoundRect(22, 20, 74, 68, 6, WINDOW_FRAME);
  tft.drawRoundRect(22, 20, 74, 68, 6, OUTLINE_DARK);
  tft.fillRect(28, 26, 29, 26, WINDOW_SKY);
  tft.fillRect(61, 26, 29, 26, WINDOW_SKY);
  tft.fillRect(28, 56, 29, 26, WINDOW_SKY);
  tft.fillRect(61, 56, 29, 26, WINDOW_SKY);
  // Crescent Moon & Stars
  tft.fillCircle(42, 38, 6, LAMP_GLOW);
  tft.fillCircle(45, 36, 5, WINDOW_SKY);
  tft.fillCircle(74, 36, 1, 0xFFFF);
  tft.fillCircle(78, 66, 1, 0xFFFF);

  // 3. Side Table + Desk Lamp + Mug (Left Side)
  // Lamp
  tft.fillRect(46, 128, 16, 4, 0xBDF7);
  tft.fillRect(52, 110, 4, 18, 0xBDF7);
  tft.fillTriangle(38, 110, 70, 110, 62, 92, LAMP_GLOW);
  tft.fillTriangle(38, 110, 46, 92, 62, 92, LAMP_GLOW);
  tft.drawTriangle(38, 110, 70, 110, 62, 92, OUTLINE_DARK);
  // Mug
  tft.fillRoundRect(74, 120, 12, 12, 2, 0xF8B2);
  tft.drawRoundRect(74, 120, 12, 12, 2, OUTLINE_DARK);
  // Table Top & Legs
  tft.fillRoundRect(24, 132, 72, 10, 3, TABLE_WOOD);
  tft.drawRoundRect(24, 132, 72, 10, 3, OUTLINE_DARK);
  tft.fillRect(32, 142, 8, 48, TABLE_WOOD);
  tft.drawRect(32, 142, 8, 48, OUTLINE_DARK);
  tft.fillRect(80, 142, 8, 48, TABLE_WOOD);
  tft.drawRect(80, 142, 8, 48, OUTLINE_DARK);

  // 4. Cozy Bed (Right Side where Mascot sits)
  // Wooden Headboard & Footboard
  tft.fillRoundRect(268, 96, 16, 106, 4, BED_WOOD);
  tft.drawRoundRect(268, 96, 16, 106, 4, OUTLINE_DARK);
  tft.fillRoundRect(116, 146, 14, 56, 4, BED_WOOD);
  tft.drawRoundRect(116, 146, 14, 56, 4, OUTLINE_DARK);

  // Soft White Mattress
  tft.fillRoundRect(126, 152, 146, 26, 6, BED_MATTRESS);
  tft.drawRoundRect(126, 152, 146, 26, 6, OUTLINE_DARK);

  // Fluffy Pillow against Headboard
  tft.fillRoundRect(232, 132, 36, 22, 8, BED_PILLOW);
  tft.drawRoundRect(232, 132, 36, 22, 8, OUTLINE_DARK);

  // Cozy Blue Blanket & Wooden Bed Base
  tft.fillRoundRect(126, 162, 116, 18, 5, BED_BLANKET);
  tft.drawRoundRect(126, 162, 116, 18, 5, OUTLINE_DARK);
  tft.fillRect(126, 176, 146, 14, BED_WOOD);
  tft.drawRect(126, 176, 146, 14, OUTLINE_DARK);
}

void drawSpikyBlackBody(int cx, int cy, int r) {
  // 12 Sharp Cartoon Spikes around the ball
  for (int i = 0; i < 12; i++) {
    float angle = i * (3.14159f * 2.0f / 12.0f);
    float aLeft  = angle - 0.24f;
    float aRight = angle + 0.24f;

    int tipX = cx + (int)(cos(angle) * (r + 12));
    int tipY = cy + (int)(sin(angle) * (r + 12));
    int x1   = cx + (int)(cos(aLeft) * (r - 3));
    int y1   = cy + (int)(sin(aLeft) * (r - 3));
    int x2   = cx + (int)(cos(aRight) * (r - 3));
    int y2   = cy + (int)(sin(aRight) * (r - 3));

    tft.fillTriangle(tipX, tipY, x1, y1, x2, y2, MASCOT_BLACK);
    // Subtle rim highlight on upper spikes so silhouette pops against wall
    if (sin(angle) < 0.2f) {
      tft.drawLine(tipX, tipY, x1, y1, MASCOT_RIM);
    }
  }

  // Main Pitch-Black Ball Core
  tft.fillCircle(cx, cy, r, MASCOT_BLACK);
  tft.drawCircle(cx, cy, r, MASCOT_RIM);
}

void drawSpikyFace(int cx, int cy, bool blinking) {
  // Clear eye area inside black body
  tft.fillRect(cx - 22, cy - 14, 44, 18, MASCOT_BLACK);

  if (blinking) {
    // Happy curved cartoon blink (^ ^)
    tft.fillRoundRect(cx - 18, cy - 5, 12, 3, 1, MASCOT_EYE);
    tft.fillRoundRect(cx + 6,  cy - 5, 12, 3, 1, MASCOT_EYE);
  } else {
    // Big Expressive Cartoon White Eyes + Pupils + Cyan Glint
    tft.fillCircle(cx - 11, cy - 5, 7, MASCOT_EYE);
    tft.fillCircle(cx + 11, cy - 5, 7, MASCOT_EYE);
    tft.fillCircle(cx - 12, cy - 5, 3, MASCOT_PUPIL);
    tft.fillCircle(cx + 10, cy - 5, 3, MASCOT_PUPIL);
    tft.fillCircle(cx - 14, cy - 7, 2, MASCOT_GLINT);
    tft.fillCircle(cx + 8,  cy - 7, 2, MASCOT_GLINT);
  }

  // Cute Little White Cartoon Grin
  tft.drawFastHLine(cx - 5, cy + 7, 10, MASCOT_EYE);
  tft.drawPixel(cx - 6, cy + 6, MASCOT_EYE);
  tft.drawPixel(cx + 5, cy + 6, MASCOT_EYE);
}

void enterCharMode() {
  prevHandX = -1;
  prevBlinking = false;

  // Draw the cozy cartoon bedroom first
  drawRoomBackground();

  // Mascot sits right on top of the bed mattress (cx = 198, cy = 122)
  int cx = 198, cy = 122, r = 30;

  // Little Black Cartoon Legs dangling off the front edge of the bed
  drawThickLine(cx - 12, cy + r - 4, cx - 16, cy + r + 18, 3, MASCOT_LIMB);
  tft.fillRoundRect(cx - 25, cy + r + 15, 13, 7, 3, MASCOT_LIMB);
  tft.drawRoundRect(cx - 25, cy + r + 15, 13, 7, 3, MASCOT_RIM);

  drawThickLine(cx + 8, cy + r - 4, cx + 6, cy + r + 18, 3, MASCOT_LIMB);
  tft.fillRoundRect(cx - 3, cy + r + 15, 13, 7, 3, MASCOT_LIMB);
  tft.drawRoundRect(cx - 3, cy + r + 15, 13, 7, 3, MASCOT_RIM);

  // Right Resting Arm sitting on the bed
  drawThickLine(cx + r - 2, cy + 4, cx + r + 14, cy + 18, 3, MASCOT_LIMB);
  tft.fillCircle(cx + r + 15, cy + 19, 5, MASCOT_LIMB);

  // Draw Pitch-Black Spiky Body & Cartoon Face
  drawSpikyBlackBody(cx, cy, r);
  drawSpikyFace(cx, cy, false);
}

void animCharMode() {
  int cx = 198, cy = 122, r = 30;
  unsigned long t = millis();

  // Blink every ~3 seconds
  bool blinking = ((t % 3000) < 160);
  if (blinking != prevBlinking) {
    prevBlinking = blinking;
    drawSpikyFace(cx, cy, blinking);
  }

  // Waving Left Arm (waving out toward the room/viewer!)
  int shoulderX = cx - r + 2;
  int shoulderY = cy - 2;
  float wave = sin(t / 170.0f);

  int elbowX = shoulderX - 15;
  int elbowY = shoulderY - 12;
  int handX  = elbowX - 6 + (int)(wave * 14.0f);
  int handY  = elbowY - 20 + (int)(fabs(wave) * 4.0f);

  if (handX != prevHandX || handY != prevHandY) {
    if (prevHandX != -1) {
      // Restore the wall pixels behind the old waving arm position
      drawThickLine(shoulderX, shoulderY, prevElbowX, prevElbowY, 4, WALL_COLOR);
      drawThickLine(prevElbowX, prevElbowY, prevHandX, prevHandY, 4, WALL_COLOR);
      tft.fillCircle(prevHandX, prevHandY, 7, WALL_COLOR);

      // Redraw body spikes & face cleanly
      drawSpikyBlackBody(cx, cy, r);
      drawSpikyFace(cx, cy, blinking);
    }

    // Draw new waving black arm & round cartoon hand
    drawThickLine(shoulderX, shoulderY, elbowX, elbowY, 3, MASCOT_LIMB);
    drawThickLine(elbowX, elbowY, handX, handY, 3, MASCOT_LIMB);
    tft.fillCircle(handX, handY, 6, MASCOT_LIMB);
    tft.drawCircle(handX, handY, 6, MASCOT_RIM);

    prevElbowX = elbowX; prevElbowY = elbowY;
    prevHandX  = handX;  prevHandY  = handY;
  }
}
