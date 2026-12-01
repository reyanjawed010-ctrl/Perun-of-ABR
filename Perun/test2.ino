#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_AHTX0.h>

Adafruit_AHTX0 aht;

const int SD_CS = 4;
const int LIGHT_PIN = A0;

const int TOTAL_READINGS = 10;
const char FILE_NAME[] = "TEST2.CSV";

void setup() {
  Serial.begin(115200);
  Wire.begin();

  delay(1000);

  Serial.println();
  Serial.println("==============================");
  Serial.println("   Nimbus - TEST 2 LOGGER");
  Serial.println("==============================");

  // AHT20
  Serial.println("[1] Checking AHT20...");

  if (!aht.begin()) {
    Serial.println("ERROR: AHT20 NOT DETECTED!");
    while (1) {
      delay(1000);
    }
  }

  Serial.println("AHT20: READY");

  // SD card
  Serial.println("[2] Checking SD card...");

  pinMode(10, OUTPUT);
  digitalWrite(10, HIGH);

  if (!SD.begin(SD_CS)) {
    Serial.println("ERROR: SD CARD INITIALISATION FAILED!");
    while (1) {
      delay(1000);
    }
  }

  Serial.println("SD CARD: READY");

  // Open CSV file
  Serial.println("[3] Opening TEST2.CSV...");

  bool newFile = !SD.exists(FILE_NAME);

  File logFile = SD.open(FILE_NAME, FILE_WRITE);

  if (!logFile) {
    Serial.println("ERROR: COULD NOT OPEN CSV FILE!");
    while (1) {
      delay(1000);
    }
  }

  if (newFile) {
    logFile.println(
      "Reading,Temperature_C,Humidity_Percent,Light_ADC"
    );
    logFile.flush();
  }

  Serial.println("CSV FILE: READY");
  Serial.println("------------------------------");

  // Data collection
  for (int i = 1; i <= TOTAL_READINGS; i++) {

    sensors_event_t humidity, temperature;
    aht.getEvent(&humidity, &temperature);

    int light = analogRead(LIGHT_PIN);

    // Save data
    logFile.print(i);
    logFile.print(",");

    logFile.print(temperature.temperature, 2);
    logFile.print(",");

    logFile.print(humidity.relative_humidity, 2);
    logFile.print(",");

    logFile.println(light);

    logFile.flush();

    // Serial output
    Serial.print("Reading ");
    Serial.print(i);
    Serial.print("/10 | ");

    Serial.print("Temperature: ");
    Serial.print(temperature.temperature, 2);
    Serial.print(" C | ");

    Serial.print("Humidity: ");
    Serial.print(humidity.relative_humidity, 2);
    Serial.print(" % | ");

    Serial.print("Light: ");
    Serial.println(light);

    if (i < TOTAL_READINGS) {
      delay(2000);
    }
  }

  logFile.close();

  Serial.println("------------------------------");
  Serial.println("TEST 2 COMPLETE!");
  Serial.println("FILE: TEST2.CSV");
  Serial.println("10 READINGS RECORDED");
  Serial.println("SD CARD FILE CLOSED SAFELY");
}

void loop() {
  // Runs once per reset.
}
