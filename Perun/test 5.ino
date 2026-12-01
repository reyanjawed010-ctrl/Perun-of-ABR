#include <Wire.h>
#include <U8g2lib.h>
#include <Adafruit_AHTX0.h>

U8G2_SSD1306_128X64_NONAME_1_HW_I2C
display(U8G2_R0, U8X8_PIN_NONE);

Adafruit_AHTX0 aht;

const int LIGHT_PIN = A0;

float temperature = 0;
float humidity = 0;
int lightLevel = 0;

bool ahtFound = false;

unsigned long lastUpdate = 0;

void setup() {
  Wire.begin();

  display.begin();
  display.setContrast(255);

  ahtFound = aht.begin();
}

void loop() {

  if (millis() - lastUpdate >= 1000) {
    lastUpdate = millis();

    if (ahtFound) {
      sensors_event_t humidityEvent, tempEvent;

      aht.getEvent(&humidityEvent, &tempEvent);

      temperature = tempEvent.temperature;
      humidity = humidityEvent.relative_humidity;
    }

    lightLevel = analogRead(LIGHT_PIN);

    display.firstPage();

    do {

      display.setFont(u8g2_font_6x10_tf);
      display.drawStr(0, 10, "Nimbus | LIVE DATA");
      display.drawHLine(0, 14, 128);

      display.setFont(u8g2_font_fub20_tf);

      if (ahtFound) {
        display.setCursor(0, 43);
        display.print(temperature, 1);
        display.print(" C");
      }
      else {
        display.setFont(u8g2_font_6x10_tf);
        display.drawStr(0, 35, "AHT20 NOT FOUND");
      }

      display.setFont(u8g2_font_6x10_tf);

      display.setCursor(0, 61);
      display.print("LIGHT: ");
      display.print(lightLevel);
      display.print("/1023");

    } while (display.nextPage());
  }
}
