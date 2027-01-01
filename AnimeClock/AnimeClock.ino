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
  g.fillRect(52 - ox, 0 - oy, 268, 168, theme.backWall);
  fillQuad(g, 0 - ox, 0 - oy, 52 - ox, 0 - oy, 52 - ox, 168 - oy, 0 - ox, 198 - oy, theme.leftWall);
  g.drawLine(52 - ox, 0 - oy, 52 - ox, 168 - oy, theme.trim);

  g.fillRect(52 - ox, 162 - oy, 268, 6, theme.trim);
  fillQuad(g, 0 - ox, 192 - oy, 52 - ox, 162 - oy, 52 - ox, 168 - oy, 0 - ox, 198 - oy, theme.trim);

  g.fillRect(0 - ox, 168 - oy, 320, 72, theme.floorLight);
  fillQuad(g, 0 - ox, 0 - oy, 52 - ox, 0 - oy, 52 - ox, 168 - oy, 0 - ox, 198 - oy, theme.leftWall);
  fillQuad(g, 0 - ox, 192 - oy, 52 - ox, 162 - oy, 52 - ox, 168 - oy, 0 - ox, 198 - oy, theme.trim);

  for (int y = 178; y < 240; y += 14) {
    g.drawFastHLine(52 - ox, y - oy, 268, theme.floorDark);
    g.drawLine(0 - ox, y + 30 - oy, 52 - ox, y - oy, theme.floorDark);
  }
  g.drawLine(120 - ox, 168 - oy, 95 - ox, 240 - oy, theme.floorDark);
  g.drawLine(215 - ox, 168 - oy, 230 - ox, 240 - oy, theme.floorDark);

  // 2. 3D Angled Window on Left Wall
  fillQuad(g, 8 - ox, 22 - oy, 44 - ox, 10 - oy, 44 - ox, 84 - oy, 8 - ox, 102 - oy, 0xFFFF);
  fillQuad(g, 11 - ox, 26 - oy, 41 - ox, 16 - oy, 41 - ox, 78 - oy, 11 - ox, 94 - oy, theme.sky);
  g.drawLine(26 - ox, 21 - oy, 26 - ox, 86 - oy, 0xFFFF);
  g.drawLine(11 - ox, 60 - oy, 41 - ox, 47 - oy, 0xFFFF);
  if (theme.isNight) g.fillCircle(19 - ox, 38 - oy, 3, 0xFFE0);
  else g.fillCircle(33 - ox, 30 - oy, 4, 0xFFE0);

  // 3. BIGGER 3D STANDING BOOKSHELF (Back-Right Wall, x: 224..312, y: 18..168)
  fillQuad(g, 224 - ox, 18 - oy, 298 - ox, 18 - oy, 312 - ox, 25 - oy, 238 - ox, 25 - oy, 0xB46A); // 3D Top
  g.fillRect(224 - ox, 18 - oy, 74, 150, 0x8263); // Wide Front Face
  fillQuad(g, 298 - ox, 18 - oy, 312 - ox, 25 - oy, 312 - ox, 174 - oy, 298 - ox, 168 - oy, 0x51A2); // 3D Right Side
  g.drawRect(224 - ox, 18 - oy, 74, 150, 0x30C0);

  // 4 Wide Recessed Shelves
  int shelfY[4] = { 26, 61, 96, 131 };
  for (int s = 0; s < 4; s++) {
    g.fillRect(229 - ox, shelfY[s] - oy, 64, 29, 0x4101);
    g.fillRect(229 - ox, shelfY[s] + 26 - oy, 64, 3, 0x9304);
  }
  // Shelf 1: Colorful Books + Trophy
  g.fillRect(232 - ox, 33 - oy, 7, 19, 0xF8B2);
  g.fillRect(240 - ox, 35 - oy, 6, 17, 0x07FF);
  g.fillRect(247 - ox, 32 - oy, 7, 20, 0xFFE0);
  g.fillRect(255 - ox, 36 - oy, 6, 16, 0x3B7D);
  g.fillCircle(280 - ox, 43 - oy, 6, 0xFFE0); // Gold trophy/globe
  // Shelf 2: Encyclopedia Set + Retro Game Boxes
  g.fillRect(233 - ox, 68 - oy, 8, 19, 0x07E0);
  g.fillRect(242 - ox, 68 - oy, 8, 19, 0x07E0);
  g.fillRect(251 - ox, 68 - oy, 8, 19, 0x07E0);
  g.fillRect(268 - ox, 71 - oy, 10, 16, 0xF800);
  g.fillRect(279 - ox, 73 - oy, 10, 14, 0x07FF);
  // Shelf 3: Leaning Books & Toy Car
  g.fillRect(232 - ox, 103 - oy, 7, 19, 0xFA68);
  g.fillRect(240 - ox, 105 - oy, 7, 17, 0x867F);
  g.fillRoundRect(262 - ox, 112 - oy, 22, 9, 3, 0xF8B2);
  g.fillCircle(267 - ox, 121 - oy, 3, 0x0000);
  g.fillCircle(279 - ox, 121 - oy, 3, 0x0000);
  // Shelf 4: Storage Bins
  g.fillRoundRect(233 - ox, 138 - oy, 26, 18, 3, 0x3B7D);
  g.fillRoundRect(263 - ox, 138 - oy, 26, 18, 3, 0xF8B2);

  // 4. 3D STUDY TABLE (Left-Center, x: 18..164, y: 118..208)
  // Back Table Legs (Darker 3D depth)
  g.fillRect(36 - ox, 132 - oy, 6, 54, 0x51A2);
  g.fillRect(154 - ox, 132 - oy, 6, 54, 0x51A2);

  // 3D Desk Top Surface + Front Drawer Apron + Right 3D Edge
  fillQuad(g, 32 - ox, 124 - oy, 164 - ox, 124 - oy, 150 - ox, 138 - oy, 18 - ox, 138 - oy, 0xC50B); // 3D Top
  g.fillRect(18 - ox, 138 - oy, 132, 12, 0x8263); // Front apron
  fillQuad(g, 150 - ox, 138 - oy, 164 - ox, 124 - oy, 164 - ox, 136 - oy, 150 - ox, 150 - oy, 0x51A2); // Right side
  g.drawRect(18 - ox, 138 - oy, 132, 12, 0x30C0);
  g.drawLine(84 - ox, 138 - oy, 84 - ox, 150 - oy, 0x30C0);
  g.fillRect(46 - ox, 143 - oy, 12, 3, 0xFFE0);
  g.fillRect(112 - ox, 143 - oy, 12, 3, 0xFFE0);

  // Front 3D Table Legs
  g.fillRect(22 - ox, 150 - oy, 8, 60, 0x8263);
  g.fillRect(138 - ox, 150 - oy, 8, 60, 0x8263);

  // Desk Lamp (Left edge of table)
  g.fillRect(28 - ox, 131 - oy, 14, 3, 0x7BEF);
  g.drawLine(34 - ox, 131 - oy, 30 - ox, 111 - oy, 0x7BEF);
  g.drawLine(30 - ox, 111 - oy, 40 - ox, 102 - oy, 0x7BEF);
  g.fillTriangle(34 - ox, 106 - oy, 50 - ox, 106 - oy, 42 - ox, 96 - oy, theme.lampOn ? 0xFFE0 : 0xD69A);
  if (theme.lampOn) g.fillTriangle(34 - ox, 106 - oy, 50 - ox, 106 - oy, 58 - ox, 134 - oy, 0x5288);
}

