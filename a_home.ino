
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
