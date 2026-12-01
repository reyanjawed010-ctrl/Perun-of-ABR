#include <Wire.h>
#include <U8g2lib.h>
#include <Adafruit_AHTX0.h>

U8G2_SSD1306_128X64_NONAME_1_HW_I2C
display(U8G2_R0, U8X8_PIN_NONE);

Adafruit_AHTX0 aht;

const int LIGHT_PIN = A0;

float temperature = 0;
float humidity = 0;

float previousTemperature = 0;
int lightLevel = 0;

unsigned long lastTrendCheck = 0;
unsigned long lastUpdate = 0;

bool ahtFound = false;
bool temperatureFalling = false;

void setup() {
  Wire.begin();

  display.begin();
  display.setContrast(255);

  ahtFound = aht.begin();
}

void loop() {

  if (millis() - lastUpdate >= 1000) {
    lastUpdate = millis();

    // Read AHT20
    if (ahtFound) {
      sensors_event_t humidityEvent, tempEvent;

      aht.getEvent(&humidityEvent, &tempEvent);

      temperature = tempEvent.temperature;
      humidity = humidityEvent.relative_humidity;
    }

    // Read TEMT6000
    lightLevel = analogRead(LIGHT_PIN);

    // Check temperature trend every 60 seconds
    if (millis() - lastTrendCheck >= 60000) {

      temperatureFalling =
        temperature < previousTemperature - 0.3;

      previousTemperature = temperature;
      lastTrendCheck = millis();
    }

    // Experimental rain indicator
    const char* rainStatus = "unknown";

    if (ahtFound) {

      if (humidity >= 85 && temperatureFalling) {
        rainStatus = "possible";
      }
      else if (humidity >= 75) {
        rainStatus = "moist";
      }
      else {
        rainStatus = "unlikely";
      }
    }

    // OLED display
    display.firstPage();

    do {

      // Measurement labels
      display.setFont(u8g2_font_6x10_tf);

      display.drawStr(0, 11, "TEMP");
      display.drawStr(0, 25, "HUMIDITY");
      display.drawStr(0, 39, "LIGHT");
      display.drawStr(0, 53, "RAIN");

      // Equal-sized measurement values
      display.setFont(u8g2_font_helvB12_tf);

      display.setCursor(62, 11);

      if (ahtFound) {
        display.print(temperature, 1);
        display.print(" C");
      }
      else {
        display.print("--");
      }

      display.setCursor(62, 25);

      if (ahtFound) {
        display.print(humidity, 1);
        display.print("%");
      }
      else {
        display.print("--");
      }

      display.setCursor(62, 39);
      display.print(lightLevel);

      // Smaller lowercase rain status
      display.setFont(u8g2_font_helvB10_tf);
      display.setCursor(62, 53);
      display.print(rainStatus);

    } while (display.nextPage());
  }
}
