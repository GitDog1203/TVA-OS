void drawTimeLine() {

  canvas.fillScreen(TVA_DARK);
  for (int x = 8; x < 316; x += 12) canvas.drawFastVLine(x, 8, 224, TVA_BROWN);
  for (int y = 8; y < 236; y += 12) canvas.drawFastHLine(8, y, 304, TVA_BROWN);
  canvas.drawRect(4, 4, 312, 232, TVA_ORANGE);


  canvas.setCursor(100, 20);
  canvas.print("TIMELINE 0014.295");
  canvas.drawLine(25, 60, 295, 60, TVA_ORANGE);

  canvas.setFont(&fonts::TomThumb);

  const char* lables[] = { "N-13", "N-10", "N-7", "N-4", "N-1", "N+2", "N+4", "N+6" };

  for (int s = 0; s < 8; s++) {
    int x = 25 + s * 36.5;

    canvas.setCursor(x, 52);
    canvas.print(lables[s]);
  }
  canvas.fillTriangle(195, 60, 190, 50, 200, 50, TVA_ORANGE);
  canvas.setCursor(191, 43);
  canvas.print("N+0");

  canvas.setTextColor(RED);
  canvas.setCursor(297, 165);
  canvas.print("WARN");

    canvas.setFont(&fonts::Font0);
  canvas.setTextColor(TVA_ORANGE);


  for (int z = 25; z < 295; z++) {
    int p = 120 + 20 * sin(z * 0.05);
    canvas.drawPixel(z, p, TVA_ORANGE);
    canvas.drawPixel(z, p + 1, TVA_ORANGE);
    canvas.drawPixel(z, p - 1, TVA_ORANGE);
  }

  canvas.drawRect(295, 160, 20, 15, RED);
canvas.drawRect(295, 65, 20, 20, RED);

  //range of lines
  canvas.drawLine(25, 80, 295, 80, RED);
  canvas.drawLine(25, 160, 295, 160, RED);
  canvas.drawLine(25, 180, 295, 180, TVA_ORANGE);

  canvas.pushSprite(0, 0);
}