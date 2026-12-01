#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_AHTX0.h>
#include <BMP280.h>

Adafruit_AHTX0 aht;
BMP280 bmp280;

const int SD_CS = 4;
const int LIGHT_PIN = A0;

const int TOTAL_READINGS = 10;
const char FILE_NAME[] = "WEATHER.CSV";

void setup() {
  Serial.begin(115200);
  Wire.begin();
  delay(1000);

  Serial.println("==============================");
  Serial.println("   Nimbus - TEST 1 LOGGER");
  Serial.println("==============================");

  // AHT20
  Serial.println("Checking AHT20...");

  if (!aht.begin()) {
    Serial.println("ERROR: AHT20 FAILED!");
    while (1);
  }

  Serial.println("AHT20: READY");

  // BMP280
  Serial.println("Checking BMP280...");

  bmp280.begin();

  Serial.println("BMP280: INITIALISED");

  // SD card
  Serial.println("Checking SD card...");

  pinMode(10, OUTPUT);
  digitalWrite(10, HIGH);

  if (!SD.begin(SD_CS)) {
    Serial.println("ERROR: SD CARD FAILED!");
    while (1);
  }

  Serial.println("SD CARD: READY");

  // Open CSV file
  bool newFile = !SD.exists(FILE_NAME);

  File logFile = SD.open(FILE_NAME, FILE_WRITE);

  if (!logFile) {
    Serial.println("ERROR: FILE OPEN FAILED!");
    while (1);
  }

  if (newFile) {
    logFile.println(
      "Reading,Temperature_C,Humidity_Percent,Pressure_hPa,Light_ADC"
    );
  }

  logFile.flush();

  Serial.println("------------------------------");
  Serial.println("Starting data collection...");

  // Collect readings
  for (int i = 1; i <= TOTAL_READINGS; i++) {

    sensors_event_t humidity, temperature;
    aht.getEvent(&humidity, &temperature);

    uint32_t pressurePa = bmp280.getPressure();
    float pressureHpa = pressurePa / 100.0;

    int light = analogRead(LIGHT_PIN);

    // Write to SD
    logFile.print(i);
    logFile.print(",");

    logFile.print(temperature.temperature, 2);
    logFile.print(",");

    logFile.print(humidity.relative_humidity, 2);
    logFile.print(",");

    logFile.print(pressureHpa, 2);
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

    Serial.print("Pressure: ");
    Serial.print(pressureHpa, 2);
    Serial.print(" hPa | ");

    Serial.print("Light: ");
    Serial.println(light);

    if (i < TOTAL_READINGS) {
      delay(2000);
    }
  }

  logFile.close();

  Serial.println("------------------------------");
  Serial.println("TEST 1 COMPLETE!");
  Serial.println("FILE: WEATHER.CSV");
  Serial.println("10 READINGS RECORDED");
}

void loop() {
  // Runs once per reset.
}
