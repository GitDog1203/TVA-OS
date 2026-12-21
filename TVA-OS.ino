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

String typedMsg = "";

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
int selFile = -1;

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
      // files page
      if (screen == 4 && c == ';') {
        selFile--;
      }

      if (screen == 4 && c == '.') {
        selFile++;
      }


      //esc
      if (c == '`') screen = 0;
      if (screen == 2 && c != '`' && typedMsg.length() < 20) {
        typedMsg += c;
      }



      //arrows 4 apps
      if (c == '1') selRow = 0;

      if (c == '2') {
        selRow = 1;
        if (selApp == 0) drawBuilding();
        if (selApp == 1) {
          screen = 2;
          drawMissChat();
        }
        if (selApp == 2) {
          screen = 3;
        }
        if (selApp == 3) {
          screen = 4;
        }
      }
      if (c == '3') selRow = 2;
    }
    if (selApp < 0 || selApp > 3)
      selApp = old;

    if (screen == 0) drawBigHome();

    else if (screen == 2) drawMissChat();

    else if (screen == 3) drawTimeLine();

    else if (screen == 4) drawFiles();

    if (screen == 2 && keys.del == true && !typedMsg.isEmpty()) {
      typedMsg.remove(typedMsg.length() - 1);
    }
    if (screen == 2 && keys.enter == true && !typedMsg.isEmpty()) {
      drawMissChat2();
    }
  }
}