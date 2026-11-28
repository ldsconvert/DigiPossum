
#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

// CYD hardware
#define BACKLIGHT_PIN 21

// Screen colors
#define BG       0x1082
#define CREAM    0xFFDF
#define BROWN    0x8A43
#define DARK     0x3106
#define PINK     0xF2B5
#define GREEN    0x5E8C
#define YELLOW   0xFEE0
#define WHITE    0xFFFF

uint16_t rawX = 0;
uint16_t rawY = 0;
uint16_t rawZ = 0;

uint32_t lastRead = 0;
uint32_t lastUpdate = 0;

bool touchDetected = false;

void pixel(int x, int y, int w, int h, uint16_t color) {
  tft.fillRect(x, y, w, h, color);
}

// Larger pixel-art Pickles
void drawPossum() {
  int x = 105;
  int y = 39;

  // Tail
  tft.drawLine(x + 112, y + 87, x + 139, y + 100, CREAM);
  tft.drawLine(x + 139, y + 100, x + 155, y + 91, CREAM);
  tft.drawLine(x + 155, y + 91, x + 164, y + 97, CREAM);

  // Feet
  pixel(x + 28, y + 111, 32, 9, DARK);
  pixel(x + 98, y + 111, 32, 9, DARK);

  // Ears
  pixel(x + 15, y + 8, 34, 34, PINK);
  pixel(x + 111, y + 8, 34, 34, PINK);
  pixel(x + 22, y + 15, 20, 21, DARK);
  pixel(x + 118, y + 15, 20, 21, DARK);

  // Head outline
  pixel(x + 17, y + 29, 126, 88, DARK);

  // Face
  pixel(x + 26, y + 23, 108, 90, CREAM);
  pixel(x + 35, y + 32, 90, 72, 0xD6B5);

  // White forehead
  pixel(x + 59, y + 28, 42, 55, CREAM);

  // Snout
  pixel(x + 43, y + 77, 76, 29, CREAM);
  pixel(x + 53, y + 91, 56, 16, PINK);

  // Eyes
  pixel(x + 43, y + 57, 10, 10, DARK);
  pixel(x + 101, y + 57, 10, 10, DARK);

  // Nose
  pixel(x + 76, y + 86, 12, 8, DARK);

  // Cheeks
  pixel(x + 31, y + 79, 11, 9, PINK);
  pixel(x + 118, y + 79, 11, 9, PINK);
}

void drawButton(int x, const char* label, uint16_t color) {
  tft.fillRoundRect(x, 197, 94, 35, 7, color);
  tft.drawRoundRect(x, 197, 94, 35, 7, CREAM);
  tft.setTextColor(DARK, color);
  tft.drawCentreString(label, x + 47, 207, 2);
}

void drawScreen() {
  tft.fillScreen(BG);

  // Header
  tft.setTextColor(YELLOW, BG);
  tft.drawCentreString("DIGI POSSUM", 160, 5, 4);

  tft.setTextColor(CREAM, BG);
  tft.drawCentreString("Meet Pickles!", 160, 31, 2);

  // Possum
  drawPossum();

  // Touch diagnostic area
  tft.drawFastHLine(8, 166, 304, 0x6B4D);

  tft.setTextColor(CREAM, BG);
  tft.drawString("TOUCH TEST", 10, 171, 2);

  tft.setTextColor(YELLOW, BG);
  tft.drawString("X: ---   Y: ---   Z: ---", 125, 172, 2);

  // Buttons
  drawButton(10, "SNACK", YELLOW);
  drawButton(113, "PET", PINK);
  drawButton(216, "NAP", GREEN);
}

void updateTouchDisplay() {
  char line[50];

  // Display raw touch readings
  snprintf(line, sizeof(line),
           "X:%u Y:%u Z:%u",
           rawX, rawY, rawZ);

  tft.fillRect(120, 168, 195, 23, BG);
  tft.setTextColor(WHITE, BG);
  tft.drawString(line, 120, 171, 2);

  // Show whether pressure is detected
  tft.fillRect(10, 188, 300, 7, BG);

  if (touchDetected) {
    tft.setTextColor(GREEN, BG);
    tft.drawCentreString("TOUCH DETECTED!", 160, 184, 2);
  } else {
    tft.setTextColor(CREAM, BG);
    tft.drawCentreString("Touch anywhere on screen", 160, 184, 2);
  }
}

void setup() {
  Serial.begin(115200);

  // Turn on CYD backlight
  pinMode(BACKLIGHT_PIN, OUTPUT);
  digitalWrite(BACKLIGHT_PIN, HIGH);

  delay(300);

  // Initialize display
  tft.init();

  // Landscape, USB connector at top
  tft.setRotation(1);

  drawScreen();

  Serial.println();
  Serial.println("DigiPossum touchscreen diagnostic started.");
  Serial.println("Touch the screen and watch X, Y and Z.");
}

void loop() {
  if (millis() - lastRead >= 150) {
    lastRead = millis();

    // Read uncalibrated touchscreen values
    tft.getTouchRaw(&rawX, &rawY);
    rawZ = tft.getTouchRawZ();

    // Pressure indicator, not final calibration
    touchDetected = (rawZ > 200);

    updateTouchDisplay();
  }

  if (millis() - lastUpdate >= 1000) {
    lastUpdate = millis();

    Serial.print("Raw X: ");
    Serial.print(rawX);
    Serial.print("  Raw Y: ");
    Serial.print(rawY);
    Serial.print("  Pressure Z: ");
    Serial.println(rawZ);
  }
}
