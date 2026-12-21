void drawFiles() {

  canvas.fillScreen(TVA_DARK);

  canvas.drawRect(4, 4, 312, 232, TVA_ORANGE);
  canvas.drawLine(4, 35, 315, 35, TVA_ORANGE);
  canvas.setCursor(100, 20);
  canvas.setTextSize(2);
  canvas.setTextColor(TVA_ORANGE);
  canvas.print("VARIANTS");
  canvas.setTextSize(1);

  if (selFile == 0) canvas.fillRect(22, 45, 130, 15, TVA_ORANGE);
  canvas.setTextColor(selFile == 0 ? TVA_DARK : TVA_ORANGE);
  canvas.setCursor(30, 50);
  canvas.println("Loki Laufeyson");

  if (selFile == 1) canvas.fillRect(22, 65, 130, 15, TVA_ORANGE);
  canvas.setTextColor(selFile == 1 ? TVA_DARK : TVA_ORANGE);
  canvas.setCursor(30, 70);
  canvas.println("Mobius M. Mobius");

  if (selFile == 2) canvas.fillRect(22, 85, 130, 15, TVA_ORANGE);
  canvas.setTextColor(selFile == 2 ? TVA_DARK : TVA_ORANGE);
  canvas.setCursor(30, 90);
  canvas.println("Ravonna L. Renslayer");

  if (selFile == 3) canvas.fillRect(22, 105, 130, 15, TVA_ORANGE);
  canvas.setTextColor(selFile == 3 ? TVA_DARK : TVA_ORANGE);
  canvas.setCursor(30, 110);
  canvas.println("Sylvie Laufeydottir");

  if (selFile == 4) canvas.fillRect(22, 125, 130, 15, TVA_ORANGE);
  canvas.setTextColor(selFile == 4 ? TVA_DARK : TVA_ORANGE);
  canvas.setCursor(30, 130);
  canvas.println("Ouroboros (O.B.)");


  canvas.pushSprite(0, 0);
}