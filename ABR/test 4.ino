#include <U8g2lib.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C
display(U8G2_R0, U8X8_PIN_NONE);

void setup() {
  display.begin();
}

void loop() {

  // Full white screen
  display.clearBuffer();
  display.setDrawColor(1);
  display.drawBox(0, 0, 128, 64);
  display.sendBuffer();
  delay(1500);

  // Full black screen
  display.clearBuffer();
  display.sendBuffer();
  delay(500);

  // Expanding circle
  for (int r = 1; r <= 32; r++) {
    display.clearBuffer();
    display.drawDisc(64, 32, r);
    display.sendBuffer();
    delay(35);
  }

  // Shrinking circle
  for (int r = 32; r >= 0; r--) {
    display.clearBuffer();
    display.drawDisc(64, 32, r);
    display.sendBuffer();
    delay(35);
  }

  display.clearBuffer();
  display.sendBuffer();
  delay(800);
}
