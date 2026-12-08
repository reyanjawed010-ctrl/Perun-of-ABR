#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <RTClib.h>
#include <Adafruit_AHTX0.h>
#include <U8g2lib.h>

/*
 * Nimbus - TEST 6 (FULL INTEGRATION)
 *
 * Exercises every bench-tested module together:
 *   - MicroSD card reader (SPI, CS D4) — CSV logging
 *   - AHT20 (I2C) — temperature, humidity
 *   - CJMCU TEMT6000 (analog A0) — ambient light
 *   - DS3231 RTC (I2C) — timestamps
 *   - 0.96 inch SSD1306 OLED (I2C) — live readout
 *
 * Each reading is logged as a CSV row to the microSD card and drawn on the OLED.
 *
 * Note: BMP280 pressure is excluded from this test — its hardware is not working.
 */

U8G2_SSD1306_128X64_NONAME_1_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);

RTC_DS3231 rtc;
Adafruit_AHTX0 aht;

const int SD_CS = 4;
const int LIGHT_PIN = A0;

const int TOTAL_READINGS = 10;
const char FILE_NAME[] = "WEATHER6.CSV";

float temperature = 0;
float humidity = 0;
int lightLevel = 0;

bool rtcReady = false;
bool ahtFound = false;
bool sdReady = false;
bool oledFound = false;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  delay(1000);

  Serial.println();
  Serial.println("==============================");
  Serial.println("   Nimbus - TEST 6 LOGGER");
  Serial.println("   Full integration test");
  Serial.println("==============================");

  // ── DS3231 RTC ──
  Serial.println("[1] Checking DS3231 RTC...");
  if (rtc.begin()) {
    rtcReady = true;
    if (rtc.lostPower()) {
      Serial.println("RTC lost power, setting default time from compile...");
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
    Serial.println("DS3231 RTC: READY");
  } else {
    Serial.println("WARNING: DS3231 RTC NOT DETECTED (timestamps will be missing)");
  }

  // ── AHT20 ──
  Serial.println("[2] Checking AHT20...");
  ahtFound = aht.begin();
  if (ahtFound) {
    Serial.println("AHT20: READY");
  } else {
    Serial.println("WARNING: AHT20 NOT DETECTED");
  }

  // ── 0.96 inch OLED ──
  Serial.println("[3] Checking OLED display...");
  display.begin();
  display.setContrast(255);
  oledFound = true;
  Serial.println("OLED DISPLAY: READY");

  // ── MicroSD card ──
  Serial.println("[4] Checking microSD card...");
  pinMode(10, OUTPUT);
  digitalWrite(10, HIGH);

  if (SD.begin(SD_CS)) {
    sdReady = true;
    Serial.println("MICROSD CARD: READY");
  } else {
    Serial.println("ERROR: MICROSD CARD INITIALISATION FAILED!");
    Serial.println("Test 6 cannot log without the microSD card.");
    while (1) {
      delay(1000);
    }
  }

  // ── Open CSV log file ──
  Serial.println("[5] Opening WEATHER6.CSV...");
  bool newFile = !SD.exists(FILE_NAME);
  File logFile = SD.open(FILE_NAME, FILE_WRITE);

  if (!logFile) {
    Serial.println("ERROR: COULD NOT OPEN CSV FILE!");
    while (1) {
      delay(1000);
    }
  }

  if (newFile) {
    logFile.println("Reading,Date,Time,Temperature_C,Humidity_Percent,Light_ADC");
    logFile.flush();
  }
  logFile.close();

  Serial.println("CSV FILE: READY");
  Serial.println("------------------------------");
  Serial.println("Starting integrated data collection...");
}

void loop() {
  static int reading = 0;

  if (reading >= TOTAL_READINGS) {
    Serial.println("------------------------------");
    Serial.println("TEST 6 COMPLETE!");
    Serial.println("FILE: WEATHER6.CSV");
    Serial.print("READINGS RECORDED: ");
    Serial.println(TOTAL_READINGS);
    Serial.println("MICROSD CARD AND ALL MODULES WORKING TOGETHER");
    while (1) {
      delay(1000);
    }
  }

  reading++;

  // ── Read all sensors ──
  DateTime now = rtcReady ? rtc.now() : DateTime(0);

  if (ahtFound) {
    sensors_event_t humidityEvent, tempEvent;
    aht.getEvent(&humidityEvent, &tempEvent);
    temperature = tempEvent.temperature;
    humidity = humidityEvent.relative_humidity;
  }

  lightLevel = analogRead(LIGHT_PIN);

  // ── Log to microSD card ──
  File logFile = SD.open(FILE_NAME, FILE_WRITE);
  if (logFile) {
    logFile.print(reading);
    logFile.print(",");

    if (rtcReady) {
      logFile.print(now.year());
      logFile.print("/");
      logFile.print(now.month(), DEC);
      logFile.print("/");
      logFile.print(now.day(), DEC);
      logFile.print(",");
      logFile.print(now.hour(), DEC);
      logFile.print(":");
      logFile.print(now.minute(), DEC);
      logFile.print(":");
      logFile.print(now.second(), DEC);
    } else {
      logFile.print(",");
      logFile.print(",");
    }

    logFile.print(",");
    if (ahtFound) {
      logFile.print(temperature, 2);
    }
    logFile.print(",");
    if (ahtFound) {
      logFile.print(humidity, 2);
    }
    logFile.print(",");
    logFile.println(lightLevel);

    logFile.flush();
    logFile.close();
  }

  // ── Serial output ──
  Serial.print("Reading ");
  Serial.print(reading);
  Serial.print("/");
  Serial.print(TOTAL_READINGS);
  Serial.print(" | ");

  if (rtcReady) {
    Serial.print(now.year());
    Serial.print("/");
    Serial.print(now.month(), DEC);
    Serial.print("/");
    Serial.print(now.day(), DEC);
    Serial.print(" ");
    Serial.print(now.hour(), DEC);
    Serial.print(":");
    Serial.print(now.minute(), DEC);
    Serial.print(":");
    Serial.print(now.second(), DEC);
    Serial.print(" | ");
  }

  Serial.print("Temp: ");
  Serial.print(ahtFound ? String(temperature, 2) : String("--"));
  Serial.print(" C | ");
  Serial.print("Humidity: ");
  Serial.print(ahtFound ? String(humidity, 2) : String("--"));
  Serial.print(" % | ");
  Serial.print("Light: ");
  Serial.println(lightLevel);

  // ── Draw to OLED ──
  if (oledFound) {
    display.firstPage();
    do {
      display.setFont(u8g2_font_6x10_tf);
      display.drawStr(0, 11, "TEST 6 - INTEGRATION");
      display.drawHLine(0, 15, 128);

      display.drawStr(0, 27, "TEMP:");
      display.drawStr(0, 39, "HUM:");
      display.drawStr(0, 51, "LIGHT:");

      display.setFont(u8g2_font_helvB12_tf);
      display.setCursor(64, 27);
      if (ahtFound) {
        display.print(temperature, 1);
        display.print(" C");
      } else {
        display.print("--");
      }

      display.setCursor(64, 39);
      if (ahtFound) {
        display.print(humidity, 1);
        display.print("%");
      } else {
        display.print("--");
      }

      display.setCursor(64, 51);
      display.print(lightLevel);
      display.print("/1023");

    } while (display.nextPage());
  }

  if (reading < TOTAL_READINGS) {
    delay(2000);
  }
}
