
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_FT6206.h>
#include <Adafruit_ILI9341.h>
#include <math.h>

#define TFT_CS   10
#define TFT_DC   9
#define TFT_RST  8

Adafruit_ILI9341 tft = Adafruit_ILI9341(
  TFT_CS, TFT_DC,
  PIN_SPI_MOSI, PIN_SPI_SCK,
  TFT_RST, PIN_SPI_MISO
);

Adafruit_FT6206 ts = Adafruit_FT6206();

// BLUE SCRAPBOOK PALETTE
uint16_t paper, lightBlue, blue, darkBlue;
uint16_t navy, white, pale, shadow;

float pulse = 0;
int starBrightness = 0;
unsigned long previousFrame = 0;

// HEART
void drawHeart(int x, int y, int s, uint16_t c) {
  tft.fillCircle(x - s/2, y, s/2, c);
  tft.fillCircle(x + s/2, y, s/2, c);

  tft.fillTriangle(
    x - s, y,
    x + s, y,
    x, y + s,
    c
  );
}

// STAR
void drawStar(int x, int y, int r, uint16_t c) {
  tft.drawLine(x-r, y, x+r, y, c);
  tft.drawLine(x, y-r, x, y+r, c);
  tft.drawLine(x-r/2, y-r/2, x+r/2, y+r/2, c);
  tft.drawLine(x-r/2, y+r/2, x+r/2, y-r/2, c);
}

// SMALL FLOWER
void drawFlower(int x, int y, int r) {
  tft.fillCircle(x, y-r, r/2, lightBlue);
  tft.fillCircle(x+r, y, r/2, blue);
  tft.fillCircle(x, y+r, r/2, lightBlue);
  tft.fillCircle(x-r, y, r/2, blue);
  tft.fillCircle(x, y, r/2, navy);
}

// GINGHAM FABRIC
void drawGingham() {
  int x0 = 0;
  int y0 = 175;
  int cell = 10;

  for (int x = 0; x < 90; x += cell) {
    for (int y = 0; y < 65; y += cell) {
      if (((x/cell) + (y/cell)) % 2 == 0) {
        tft.fillRect(x0+x, y0+y, cell, cell,
                     tft.color565(125, 180, 220));
      } else {
        tft.fillRect(x0+x, y0+y, cell, cell,
                     tft.color565(210, 232, 248));
      }
    }
  }

  tft.drawLine(0, 175, 90, 175, white);
  tft.drawLine(90, 175, 90, 240, white);
}

// BUTTERFLY
void drawButterfly(int x, int y) {
  tft.fillCircle(x-7, y-5, 7, lightBlue);
  tft.fillCircle(x+7, y-5, 7, blue);
  tft.fillCircle(x-7, y+5, 5, blue);
  tft.fillCircle(x+7, y+5, 5, lightBlue);

  tft.drawLine(x, y-8, x, y+9, navy);
  tft.drawLine(x, y-7, x-4, y-12, navy);
  tft.drawLine(x, y-7, x+4, y-12, navy);
}

// BACKGROUND
void drawBackground() {
  tft.fillScreen(paper);

  // Paper texture and folds
  for (int i = 0; i < 240; i += 30) {
    tft.drawLine(0, i, 320, i+2,
                 tft.color565(220, 237, 248));
  }

  tft.drawLine(155, 0, 158, 240,
               tft.color565(210, 230, 245));

  tft.drawLine(0, 150, 320, 148,
               tft.color565(225, 239, 248));

  // Little postage stamp
  tft.fillRoundRect(8, 8, 65, 35, 3, white);
  tft.drawRect(8, 8, 65, 35, blue);
  tft.setTextSize(1);
  tft.setTextColor(navy);
  tft.setCursor(14, 14);
  tft.print("FROM ANZI");
  tft.setCursor(14, 26);
  tft.print("FOR YOU");

  drawHeart(61, 34, 5, blue);

  // Butterfly
  drawButterfly(285, 38);

  // Gingham decoration
  drawGingham();

  // Ribbon bow
  tft.fillTriangle(22, 183, 43, 193, 22, 204, blue);
  tft.fillTriangle(43, 193, 64, 183, 64, 204, lightBlue);
  tft.fillCircle(43, 193, 4, navy);

  // Bouquet stems
  tft.drawLine(245, 225, 270, 177, darkBlue);
  tft.drawLine(260, 229, 280, 181, blue);
  tft.drawLine(275, 229, 286, 185, navy);

  // Bouquet flowers
  drawFlower(270, 177, 7);
  drawFlower(286, 185, 6);
  drawFlower(250, 187, 6);

  // Bouquet wrapping
  tft.drawLine(238, 202, 255, 238, white);
  tft.drawLine(300, 200, 275, 238, white);
  tft.drawLine(238, 202, 300, 200, lightBlue);
  tft.drawLine(255, 238, 275, 238, blue);

  // Tiny stars
  drawStar(100, 55, 4, blue);
  drawStar(225, 48, 5, lightBlue);
  drawStar(35, 125, 4, blue);
  drawStar(210, 190, 4, lightBlue);
  drawStar(180, 65, 3, blue);

  // Main message
  tft.setTextSize(2);
  tft.setTextColor(lightBlue);
  tft.setCursor(116, 86);
  tft.print("HEY");

  tft.setTextSize(3);
  tft.setTextColor(shadow);
  tft.setCursor(76, 117);
  tft.print("Paathu..");

  tft.setTextColor(navy);
  tft.setCursor(73, 114);
  tft.print("Paathu..");

  tft.setTextSize(1);
  tft.setTextColor(darkBlue);
  tft.setCursor(112, 151);
  tft.print("I LOVE YOU <3....");

  // Little decorative dots
  tft.fillCircle(103, 145, 2, blue);
  tft.fillCircle(214, 145, 2, blue);
}

// ANIMATION
void setup() {
  tft.begin();
  tft.setRotation(1);

  ts.begin(40);

  paper     = tft.color565(225, 241, 251);
  lightBlue = tft.color565(130, 190, 235);
  blue      = tft.color565(65, 145, 210);
  darkBlue  = tft.color565(35, 100, 165);
  navy      = tft.color565(20, 55, 100);
  white     = ILI9341_WHITE;
  pale      = tft.color565(240, 248, 255);
  shadow    = tft.color565(175, 210, 235);

  drawBackground();
}

void loop() {
  if (millis() - previousFrame < 100) return;
  previousFrame = millis();

  pulse += 0.18;
  starBrightness++;

  // Clear only heart area
  tft.fillRect(245, 105, 55, 55, paper);

  // Pulsing blue heart
  int size = 10 + (int)(3 * sin(pulse));

  drawHeart(272, 126, size + 5,
            tft.color565(185, 220, 245));

  drawHeart(272, 126, size,
            blue);

  // Twinkling stars
  uint16_t sparkle = (starBrightness % 2 == 0)
                     ? white : lightBlue;

  drawStar(95, 72, 4, sparkle);
  drawStar(230, 90, 4, sparkle);
  drawStar(190, 165, 3, sparkle);
  drawStar(45, 150, 3, sparkle);
}
