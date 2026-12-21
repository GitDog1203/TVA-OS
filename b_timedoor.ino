// time door page things

// Run Program v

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
