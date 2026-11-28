#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft;
TFT_eSprite sprite = TFT_eSprite(&tft);

static const uint16_t BG = 0x18E3;
static const uint16_t CREAM = 0xFFDF;
static const uint16_t BROWN = 0x8A43;
static const uint16_t DARK = 0x3106;
static const uint16_t PINK = 0xF2B5;
static const uint16_t GREEN = 0x5E8C;
static const uint16_t YELLOW = 0xFEE0;

int hunger = 72, happy = 80, energy = 65;
uint32_t lastTick = 0;
bool blink = false;
uint32_t lastBlink = 0;
uint16_t touchCal[5] = { 300, 3600, 300, 3600, 7 };

void bar(int x, int y, const char* label, int value, uint16_t color) {
  tft.setTextColor(CREAM, BG);
  tft.drawString(label, x, y, 2);
  tft.drawRoundRect(x + 54, y + 1, 76, 11, 3, CREAM);
  tft.fillRoundRect(x + 56, y + 3, (value * 72) / 100, 7, 2, color);
}
void pixel(int x, int y, int w, int h, uint16_t c) { tft.fillRect(x, y, w, h, c); }

void drawPossum(int ox, int oy) {
  // Tail and feet
  tft.drawLine(ox + 108, oy + 78, ox + 132, oy + 88, CREAM);
  tft.drawLine(ox + 132, oy + 88, ox + 145, oy + 82, CREAM);
  pixel(ox + 42, oy + 95, 24, 8, DARK);
  pixel(ox + 94, oy + 95, 24, 8, DARK);
  // ears
  pixel(ox + 24, oy + 17, 24, 25, PINK);
  pixel(ox + 96, oy + 17, 24, 25, PINK);
  pixel(ox + 30, oy + 23, 12, 13, DARK);
  pixel(ox + 102, oy + 23, 12, 13, DARK);
  // body/head silhouette
  pixel(ox + 25, oy + 35, 96, 58, DARK);
  pixel(ox + 34, oy + 29, 78, 62, CREAM);
  pixel(ox + 43, oy + 38, 60, 48, 0xD6B5);
  // white face stripe and muzzle
  pixel(ox + 61, oy + 35, 20, 39, CREAM);
  pixel(ox + 51, oy + 67, 42, 20, CREAM);
  pixel(ox + 56, oy + 76, 32, 12, PINK);
  // eyes
  if (!blink) { pixel(ox + 49, oy + 56, 7, 7, DARK); pixel(ox + 88, oy + 56, 7, 7, DARK); }
  pixel(ox + 68, oy + 70, 7, 5, DARK);
  // cheek pixels
  pixel(ox + 38, oy + 70, 7, 5, PINK);
  pixel(ox + 99, oy + 70, 7, 5, PINK);
}

void button(int x, const char* label, uint16_t color) {
  tft.fillRoundRect(x, 190, 88, 34, 7, color);
  tft.drawRoundRect(x, 190, 88, 34, 7, CREAM);
  tft.setTextColor(DARK, color);
  tft.drawCentreString(label, x + 44, 200, 2);
}
void render() {
  tft.fillScreen(BG);
  tft.setTextColor(YELLOW, BG);
  tft.drawString("DIGI POSSUM", 10, 8, 4);
  tft.setTextColor(CREAM, BG);
  tft.drawRightString("your tiny trash friend", 310, 13, 1);
  tft.drawFastHLine(10, 34, 300, 0x6B4D);
  drawPossum(91, 39);
  tft.setTextColor(CREAM, BG);
  tft.drawCentreString("Hi! I'm Pickles.", 160, 146, 2);
  bar(10, 164, "HUNGER", hunger, YELLOW);
  bar(165, 164, "MOOD", happy, GREEN);
  button(10, "SNACK", YELLOW);
  button(116, "PET", PINK);
  button(222, "NAP", GREEN);
}
void handleTouch() {
  uint16_t x, y;
  if (!tft.getTouch(&x, &y)) return;
  // TFT_eSPI applies the rotation-aware touch mapping after setTouch().
  if (y >= 180 && y <= 235) {
    if (x < 105) { hunger = min(100, hunger + 22); happy = min(100, happy + 4); }
    else if (x < 215) { happy = min(100, happy + 18); energy = max(0, energy - 3); }
    else { energy = min(100, energy + 25); hunger = max(0, hunger - 5); }
    render();
    delay(220);
  }
}
void setup() {
  Serial.begin(115200);
  tft.init();
  // Explicit landscape orientation fixes the upside-down/portrait presentation
  // seen in the previous DigiCat setup. Touch calibration still needs checking
  // against the exact CYD panel revision.
  tft.setRotation(1);
  tft.setTouch(touchCal);
  render();
}
void loop() {
  handleTouch();
  if (millis() - lastTick > 30000) {
    lastTick = millis();
    hunger = max(0, hunger - 1);
    energy = max(0, energy - 1);
    render();
  }
  if (millis() - lastBlink > 2800) {
    lastBlink = millis(); blink = true; render();
    delay(100); blink = false; render();
  }
}
