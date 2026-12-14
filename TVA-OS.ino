#include <M5Cardputer.h>
#include <M5GFX.h>
#include "Panel_ILI9341.hpp"
#include "tva-logo-96x41.h"
#include "miss.h"
auto& d = M5Cardputer.Display;

class LGFX_Big : public lgfx::LGFX_Device {
  lgfx::Panel_ILI9341 _panel;
  lgfx::Bus_SPI _bus;
public:
  LGFX_Big() {
    {
      auto cfg = _bus.config();
      cfg.spi_host = SPI2_HOST;
      cfg.freq_write = 20000000;
      cfg.spi_3wire = true;
      cfg.use_lock = true;
      cfg.pin_sclk = 40;
      cfg.pin_mosi = 14;
      cfg.pin_miso = -1;
      cfg.pin_dc = 6;
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
      cfg.pin_cs = 5;
      cfg.pin_rst = 3;
      cfg.panel_width = 240;
      cfg.panel_height = 320;
      cfg.readable = false;
      cfg.invert = false;
      cfg.rgb_order = false;
      cfg.bus_shared = true;
      _panel.config(cfg);
    }
    setPanel(&_panel);
  }
};
LGFX_Big big;
M5Canvas canvas(&big);


int TVA_CREAM = 0xF759;
int TVA_ORANGE = 0xEB42;
int TVA_BROWN = 0x3902;
int TVA_DARK = 0x1861;
int TVA_AMBER = 0xFD80;

const char* items[] = { "TIMELINE", "CASE FILES", "MISS MINUTES", "VARIANTS", "SETTINGS" };
int sel = 0;

void drawMissMinutes(int cx, int cy, int r) {
  d.drawLine(cx - 7, cy + r - 2, cx - 7, cy + r + 16, TVA_BROWN);
  d.drawLine(cx + 7, cy + r - 2, cx + 7, cy + r + 16, TVA_BROWN);
  d.fillEllipse(cx - 8, cy + r + 19, 8, 4, TVA_ORANGE);
  d.fillEllipse(cx + 8, cy + r + 19, 8, 4, TVA_ORANGE);
  d.drawEllipse(cx - 8, cy + r + 19, 8, 4, TVA_BROWN);
  d.drawEllipse(cx + 8, cy + r + 19, 8, 4, TVA_BROWN);
  d.drawLine(cx - r + 3, cy + 4, cx - r - 12, cy - 14, TVA_BROWN);
  d.fillRect(cx - r - 16, cy - 18, 8, 6, TVA_ORANGE);
  d.fillCircle(cx - r - 12, cy - 24, 6, WHITE);
  d.fillRect(cx - r - 14, cy - 36, 4, 10, WHITE);
  d.drawCircle(cx - r - 12, cy - 24, 6, TVA_BROWN);
  d.drawLine(cx + r - 3, cy + 4, cx + r + 10, cy + 12, TVA_BROWN);
  d.drawLine(cx + r + 10, cy + 12, cx + r - 2, cy + 18, TVA_BROWN);
  d.fillCircle(cx + r - 4, cy + 19, 6, WHITE);
  d.drawCircle(cx + r - 4, cy + 19, 6, TVA_BROWN);
  d.fillCircle(cx, cy, r, 0xF4C4);
  d.fillCircle(cx, cy - 4, r - 10, 0xFD47);
  d.drawCircle(cx, cy, r, TVA_BROWN);
  d.drawCircle(cx, cy, r - 1, TVA_BROWN);
  for (int i = 0; i < 16; i++) {
    float a = i * 0.3927;
    int len = (i % 4 == 0) ? 7 : 4;
    int x1 = cx + cos(a) * (r - 3 - len);
    int y1 = cy + sin(a) * (r - 3 - len);
    int x2 = cx + cos(a) * (r - 3);
    int y2 = cy + sin(a) * (r - 3);
    d.drawLine(x1, y1, x2, y2, TVA_BROWN);
  }
  for (int s = -1; s <= 1; s += 2) {
    int ex = cx + s * 10;
    int ey = cy - 6;
    d.fillEllipse(ex, ey, 5, 9, WHITE);
    d.drawEllipse(ex, ey, 5, 9, TVA_BROWN);
    d.fillEllipse(ex, ey + 2, 3, 5, 0x18E8);
    d.fillCircle(ex + 1, ey - 1, 1, WHITE);
    for (int k = 0; k < 3; k++) {
      d.drawLine(ex - 3 + k * 3, ey - 9, ex - 4 + k * 3, ey - 13, TVA_BROWN);
    }
  }
  d.fillCircle(cx, cy + 4, 2, TVA_BROWN);
  d.fillEllipse(cx, cy + 13, 8, 4, WHITE);
  d.drawEllipse(cx, cy + 13, 8, 4, TVA_BROWN);
  d.fillRect(cx - 8, cy + 9, 16, 3, 0xFD47);
  d.drawLine(cx - 8, cy + 12, cx + 8, cy + 12, TVA_BROWN);
}

void drawMenu() {
  d.fillScreen(TVA_DARK);
  d.fillRect(0, 0, 240, 22, TVA_ORANGE);
  d.setTextSize(2);
  d.setTextColor(TVA_CREAM);
  d.setCursor(8, 4);
  d.print("TVA / Tempad");
  d.setTextSize(1);
  for (int i = 0; i < 5; i++) {
    int y = 32 + i * 20;
    if (i == sel) {
      d.fillRoundRect(8, y - 3, 150, 18, 6, TVA_ORANGE);
      d.setTextColor(TVA_DARK);
    } else {
      d.setTextColor(TVA_BROWN);
    }
    d.setCursor(16, y);
    d.print(items[i]);
  }
  drawMissMinutes(192, 68, 28);
}

int selApp = 0;
int screen = 0;
int selRow = -1;

const char* appNames[] = { "TIME DOOR", "MISS MINUTES", "SETTINGS", "DIRECTORY" };

const char* cube1[5][5] = {
  { "##.##" },
  { "###.#" },
  { "...#." },
  { "###.#" },
  { "##.##" }
};

const char* cube2[5][5] = {
  { "####." },
  { "#####" },
  { "#..##" },
  { "#..##" },
  { ".####" }
};

const char* cube3[5][5] = {
  { "####." },
  { "###.#" },
  { "##.##" },
  { "#.###" },
  { ".####" }
};

const char* cube4[5][5] = {
  { "##.##" },
  { "#####" },
  { ".#.#." },
  { "#####" },
  { "##.##" }
};

const char* cube5[5][5] = {
  { "#####" },
  { "#...." },
  { "#.###" },
  { "#.#.." },
  { "#.#.#" }
};
// small left side cubes
void drawCube(const char* cube[5][5], int x, int y) {
  for (int r = 0; r < 5; r++)
    for (int c = 0; c < 5; c++)
      if (cube[r][0][c] == '#') canvas.fillRect(x + c * 2, y + r * 2, 2, 2, TVA_ORANGE);
}

void drawBigHome() {

  canvas.fillScreen(TVA_DARK);
  // designer GRID
  for (int x = 8; x < 316; x += 12) canvas.drawFastVLine(x, 8, 224, TVA_BROWN);
  for (int y = 8; y < 236; y += 12) canvas.drawFastHLine(8, y, 304, TVA_BROWN);

  canvas.drawRect(4, 4, 312, 232, TVA_ORANGE);
  canvas.setSwapBytes(true);
  canvas.pushImage(216, 192, 96, 41, tvaLogo);
  canvas.setSwapBytes(false);
  //time door
  canvas.setTextColor(TVA_ORANGE);

  canvas.drawRect(40, 24, 34, 52, TVA_ORANGE);
  canvas.drawRect(46, 18, 34, 52, TVA_ORANGE);
  canvas.drawLine(73, 24, 79, 18, TVA_ORANGE);
  canvas.drawLine(40, 75, 46, 69, TVA_ORANGE);
  canvas.drawLine(73, 75, 79, 69, TVA_ORANGE);
  canvas.drawLine(40, 24, 46, 18, TVA_ORANGE);

  if (selApp == 0) {
    canvas.fillRect(31, 80, 52, 14, TVA_ORANGE);
  }
  canvas.setTextColor(selApp == 0 ? TVA_DARK : TVA_ORANGE);
  canvas.setCursor(34, 82);
  canvas.setTextSize(1);
  canvas.print("TIMEDOOR");
  //miss minutes
  canvas.setSwapBytes(true);
  canvas.pushImage(92, 24, 72, 52, missMinutes, 0x6118);
  canvas.setSwapBytes(false);

  canvas.setCursor(96, 82);

  if (selApp == 1) {
    canvas.fillRect(94, 80, 76, 14, TVA_ORANGE);
  }
  canvas.setTextColor(selApp == 1 ? TVA_DARK : TVA_ORANGE);
  canvas.setTextSize(1);
  canvas.print("MISS MINUTES");
  //            settings
  canvas.setTextColor(TVA_ORANGE);
  canvas.setTextSize(1);
  //hexagon
  canvas.drawLine(50, 130, 62, 130, TVA_ORANGE);
  canvas.drawLine(68, 140, 62, 150, TVA_ORANGE);
  canvas.drawLine(50, 150, 44, 140, TVA_ORANGE);
  canvas.drawLine(62, 130, 68, 140, TVA_ORANGE);
  canvas.drawLine(62, 150, 50, 150, TVA_ORANGE);
  canvas.drawLine(44, 140, 50, 130, TVA_ORANGE);
  // gear teeth
for (int a = 0; a < 360; a++) {
  float r = 22 + 3 * sin(a * 8 * PI / 180);
  int x = 56 + r * cos(a * PI / 180);
  int y = 140 + r * sin(a * PI / 180);
  canvas.drawPixel(x, y, TVA_ORANGE);
}
  canvas.setCursor(32, 170);
  if (selApp == 2) {
    canvas.fillRect(30, 168, 56, 14, TVA_ORANGE);
  }
  canvas.setTextColor(selApp == 2 ? TVA_DARK : TVA_ORANGE);
  canvas.setTextSize(1);
  canvas.print("SETTINGS");
  //directory
  canvas.drawLine(96, 132, 140, 132, TVA_ORANGE);
  canvas.drawLine(140, 132, 148, 160, TVA_ORANGE);
  canvas.drawLine(148, 160, 104, 160, TVA_ORANGE);
  canvas.drawLine(104, 160, 96, 132, TVA_ORANGE);
 canvas.drawLine(140, 124, 156, 124, TVA_ORANGE);
 canvas.drawLine(156, 124, 156, 160, TVA_ORANGE);
 canvas.drawLine(156, 160, 148, 160, TVA_ORANGE);
 canvas.drawLine(104, 124, 104, 132, TVA_ORANGE);
  canvas.drawEllipseArc(122, 124, 18, 18, 8, 8, 180, 360, TVA_ORANGE);

  canvas.setCursor(100, 166);
  if (selApp == 3) {
    canvas.fillRect(98, 164, 66, 14, TVA_ORANGE);
  }
  canvas.setTextColor(selApp == 3 ? TVA_DARK : TVA_ORANGE);
  canvas.setTextSize(1);
  canvas.print("DIRECTORY");

  //action list
  canvas.setTextColor(TVA_ORANGE);
  canvas.setFont(&fonts::Font2);
  canvas.setCursor(190, 20);
  canvas.println("ACTION LIST////");
  canvas.setCursor(191, 20);
  canvas.println("ACTION LIST////");
  canvas.setCursor(190, 45);
  canvas.println(appNames[selApp]);
  canvas.setCursor(191, 45);
  canvas.println(appNames[selApp]);

  if (selRow == 0) canvas.fillRect(188, 68, 124, 18, TVA_ORANGE);
  canvas.setTextColor(selRow == 0 ? TVA_DARK : TVA_ORANGE);
  canvas.setCursor(190, 70);
  canvas.println("1. OPTIONS");
  canvas.setCursor(191, 70);
  canvas.println("1. OPTIONS");

  if (selRow == 1) canvas.fillRect(188, 93, 124, 18, TVA_ORANGE);
  canvas.setTextColor(selRow == 1 ? TVA_DARK : TVA_ORANGE);
  canvas.setCursor(190, 95);
  canvas.println("2. RUN PROGRAM");
  canvas.setCursor(191, 95);
  canvas.println("2. RUN PROGRAM");

  if (selRow == 2) canvas.fillRect(188, 118, 124, 18, TVA_ORANGE);
  canvas.setTextColor(selRow == 2 ? TVA_DARK : TVA_ORANGE);
  canvas.setCursor(190, 120);
  canvas.println("3. CLEAR CACHE");
  canvas.setCursor(191, 120);
  canvas.println("3. CLEAR CACHE");
  canvas.setFont(&fonts::Font0);

  // Small numbers needed for juicy acuracy
  canvas.setTextSize(1);
  canvas.setCursor(11, 225);
  canvas.setFont(&fonts::TomThumb);
  canvas.print("04.12.1985    0732.467 // 9751202");
  canvas.setFont(&fonts::Font0);
  // side cubes
  drawCube(cube1, 9, 93);
  drawCube(cube2, 9, 117);
  drawCube(cube3, 9, 141);
  drawCube(cube4, 9, 165);
  drawCube(cube5, 9, 189);

  canvas.pushSprite(0, 0);
}

void  drawBuilding() {
  //IMPORTANT NON IMPORTANT THINGS...
  for (int x = 8; x < 316; x += 12) canvas.drawFastVLine(x, 8, 224, TVA_BROWN);
  for (int y = 8; y < 236; y += 12) canvas.drawFastHLine(8, y, 304, TVA_BROWN);
  canvas.drawRect(4, 4, 312, 232, TVA_ORANGE);
  canvas.setSwapBytes(true);
  canvas.pushImage(216, 192, 96, 41, tvaLogo);
  canvas.setSwapBytes(false);
  canvas.setTextSize(1);
  canvas.setCursor(11, 225);
  canvas.setFont(&fonts::TomThumb);
  canvas.print("04.12.1985    0732.467 // 9751202");
  canvas.setFont(&fonts::Font0);
  drawCube(cube1, 9, 93);
  drawCube(cube2, 9, 117);
  drawCube(cube3, 9, 141);
  drawCube(cube4, 9, 165);
  drawCube(cube5, 9, 189);
  //IMPORTANT IMPORTANT THINGS...
  for (int s = 0; s < 9; s++) {
    canvas.fillScreen(TVA_DARK);
    for (int x = 8; x < 316; x += 12) canvas.drawFastVLine(x, 8, 224, TVA_BROWN);
    for (int y = 8; y < 236; y += 12) canvas.drawFastHLine(8, y, 304, TVA_BROWN);
    canvas.drawRect(4, 4, 312, 232, TVA_ORANGE);
    canvas.setSwapBytes(true);
    canvas.pushImage(216, 192, 96, 41, tvaLogo);
    canvas.setSwapBytes(false);
    canvas.setTextSize(1);
    canvas.setCursor(11, 225);
    canvas.setFont(&fonts::TomThumb);
    canvas.print("04.12.1985    0732.467 // 9751202");
    canvas.setFont(&fonts::Font0);
    drawCube(cube1, 9, 93);
    drawCube(cube2, 9, 117);
    drawCube(cube3, 9, 141);
    drawCube(cube4, 9, 165);
    drawCube(cube5, 9, 189);

    int x = 40 - s, y = 24 + s * 2, w = 34 + s * 7, h = 52 + s * 12;
    canvas.drawRect(x, y, w, h, TVA_ORANGE);
    canvas.drawRect(x + 6, y - 6, w, h, TVA_ORANGE);
    canvas.drawLine(x, y, x + 6, y - 6, TVA_ORANGE);
    canvas.drawLine(x + w - 1, y, x + w + 5, y - 6, TVA_ORANGE);
    canvas.drawLine(x, y + h - 1, x + 6, y + h - 7, TVA_ORANGE);
    canvas.drawLine(x + w - 1, y + h - 1, x + w + 5, y + h - 7, TVA_ORANGE);

    canvas.fillRect(35 - s, y + h + 5, w + 18, 14 + s, TVA_ORANGE);
    canvas.setTextColor(TVA_DARK);

    if (s > 4) {
      canvas.setFont(&fonts::Font0);
      canvas.setTextSize(1);
    };
    if (s > 6) {
      canvas.setFont(&fonts::Font2);
      canvas.setTextSize(1);
    };

    canvas.setCursor(34 + s, y + h + 7);
    canvas.print("TIME DOOR");
    canvas.setTextSize(1);



    canvas.setFont(&fonts::Font2);
    canvas.setTextColor(TVA_ORANGE);
    // slashes go from /// to ////// and the rest of the  .. . . .. for the building and stuff...
    if (s >= 2) {
      canvas.setCursor(150, 85);
      canvas.print("///");
      canvas.setCursor(151, 85);
      canvas.print("///");
    }
    if (s >= 3) {
      canvas.setCursor(150, 85);
      canvas.print("//////");
      canvas.setCursor(151, 85);
      canvas.print("//////");
    }

    if (s == 4) {
      canvas.setCursor(150, 110);
      canvas.print("BUILDING ..");
      canvas.setCursor(151, 110);
      canvas.print("BUILDING ..");
    }
    if (s == 5) {
      canvas.setCursor(150, 110);
      canvas.print("BUILDING ..");
      canvas.setCursor(151, 110);
      canvas.print("BUILDING ..");
    }
    if (s == 6) {
      canvas.setCursor(150, 110);
      canvas.print("BUILDING. .");
      canvas.setCursor(151, 110);
      canvas.print("BUILDING. .");
    }
    if (s == 7) {
      canvas.setCursor(150, 110);
      canvas.print("BUILDING. .");
      canvas.setCursor(151, 110);
      canvas.print("BUILDING. .");
    }
    if (s == 8) {
      canvas.setCursor(150, 110);
      canvas.print("BUILDING..");
      canvas.setCursor(151, 110);
      canvas.print("BUILDING..");
    }
    if (s >= 6) {
      canvas.setCursor(150, 135);
      canvas.print("PLEASE WAIT.");
      canvas.setCursor(151, 135);
      canvas.print("PLEASE WAIT.");
    }
    canvas.setFont(&fonts::Font0);

    canvas.pushSprite(0, 0);
    delay(200);
  }
  while (M5Cardputer.Keyboard.isPressed()) M5Cardputer.update();
  while (!M5Cardputer.Keyboard.isPressed()) M5Cardputer.update();
}

void setup() {
  pinMode(5, OUTPUT);
  digitalWrite(5, HIGH);
  big.init();
  canvas.createSprite(320, 240);
  big.setRotation(1);
  auto cfg = M5.config();
  M5Cardputer.begin(cfg, true);
  d.setRotation(0);
  drawMenu();
  drawBigHome();
}

void loop() {
  M5Cardputer.update();
  if (M5Cardputer.Keyboard.isChange() && M5Cardputer.Keyboard.isPressed()) {
    auto keys = M5Cardputer.Keyboard.keysState();
    int old = selApp;
    for (char c : keys.word) {
      // arrows 4 home screen
      if (screen == 0 && c == '/') {
        selApp++;
        selRow = -1;
      }
      if (screen == 0 && c == ',') {
        selApp--;
        selRow = -1;
      }
      if (screen == 0 && c == '.') {
        selApp += 2;
        selRow = -1;
      }
      if (screen == 0 && c == ';') {
        selApp -= 2;
        selRow = -1;
      }
      //esc
      if (c == '`') screen = 0;
      //arrows 4 apps
      if (c == '1') selRow = 0;
      if (c == '2') {
        selRow = 1;
        if (selApp == 0) drawBuilding();
      }
      if (c == '3') selRow = 2;
    }
    if (selApp < 0 || selApp > 3)
      selApp = old;

    if (screen == 0) drawBigHome();
  }
}