


void drawMissChat() {
  canvas.fillScreen(TVA_DARK);
  for (int x = 8; x < 316; x += 12) canvas.drawFastVLine(x, 8, 224, TVA_BROWN);
  for (int y = 8; y < 236; y += 12) canvas.drawFastHLine(8, y, 304, TVA_BROWN);
  canvas.drawRect(4, 4, 312, 232, TVA_ORANGE);

  canvas.setFont(&fonts::Font2);
  canvas.setCursor(16, 12);
  canvas.setTextColor(TVA_ORANGE);
  canvas.print("MISS MINUTES");

  canvas.setSwapBytes(true);
  canvas.pushImage(16, 52, 72, 52, missMinutes, 0x6118);
  canvas.setSwapBytes(false);


  canvas.fillRoundRect(100, 44, 204, 72, 8, TVA_CREAM);
  canvas.fillTriangle(100, 66, 88, 76, 100, 86, TVA_CREAM);

  canvas.setTextColor(TVA_DARK);
  canvas.setCursor(112, 54);
  canvas.print("Hey Boss,");
  canvas.setCursor(112, 72);
  canvas.print("What are you ");
  canvas.setCursor(112, 90);
  canvas.print("wondering about?");

  canvas.drawRoundRect(16, 196, 288, 28, 6, TVA_ORANGE);
  canvas.setTextColor(TVA_CREAM);
  canvas.setCursor(26, 204);
  canvas.print("> ");
  canvas.print(typedMsg);
  canvas.print("_");
  canvas.setFont(&fonts::Font0);

  canvas.pushSprite(0, 0);
}

void drawMissChat2() {

  canvas.fillScreen(TVA_DARK);
  for (int x = 8; x < 316; x += 12) canvas.drawFastVLine(x, 8, 224, TVA_BROWN);
  for (int y = 8; y < 236; y += 12) canvas.drawFastHLine(8, y, 304, TVA_BROWN);
  canvas.drawRect(4, 4, 312, 232, TVA_ORANGE);

  canvas.setFont(&fonts::Font2);
  canvas.setCursor(16, 12);
  canvas.setTextColor(TVA_ORANGE);
  canvas.print("MISS MINUTES");

  canvas.setSwapBytes(true);
  canvas.pushImage(16, 52, 72, 52, missMinutes, 0x6118);
  canvas.setSwapBytes(false);


  canvas.fillRoundRect(100, 44, 204, 72, 8, TVA_CREAM);
  canvas.fillTriangle(100, 66, 88, 76, 100, 86, TVA_CREAM);

  canvas.setTextColor(TVA_DARK);
  canvas.fillRoundRect(100, 44, 204, 72, 8, TVA_CREAM);
  canvas.setCursor(112, 72);
  canvas.print("I'll look into that!");

  canvas.drawRoundRect(16, 196, 288, 28, 6, TVA_ORANGE);
  canvas.setTextColor(TVA_CREAM);
  canvas.setCursor(26, 204);
  canvas.print("> ");
  canvas.print(typedMsg);
  canvas.print("_");
  canvas.setFont(&fonts::Font0);

  canvas.pushSprite(0, 0);
}