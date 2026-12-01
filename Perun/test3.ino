#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <RTClib.h>

RTC_DS3231 rtc;

const int SD_CS = 4;

const int TOTAL_READINGS = 10;
const char FILE_NAME[] = "RTC_TEST.CSV";

void setup() {
  Serial.begin(115200);
  Wire.begin();

  delay(1000);

  Serial.println();
  Serial.println("==============================");
  Serial.println("   Nimbus - TEST 3 LOGGER");
  Serial.println("==============================");

  // DS3231 RTC
  Serial.println("[1] Checking DS3231 RTC...");

  if (!rtc.begin()) {
    Serial.println("ERROR: DS3231 RTC NOT DETECTED!");
    while (1) {
      delay(1000);
    }
  }

  // If RTC lost power, set from compile time
  if (rtc.lostPower()) {
    Serial.println("RTC lost power, setting default time from compile...");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  Serial.println("DS3231 RTC: READY");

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
  Serial.println("[3] Opening RTC_TEST.CSV...");

  bool newFile = !SD.exists(FILE_NAME);

  File logFile = SD.open(FILE_NAME, FILE_WRITE);

  if (!logFile) {
    Serial.println("ERROR: COULD NOT OPEN CSV FILE!");
    while (1) {
      delay(1000);
    }
  }

  if (newFile) {
    logFile.println("Reading,Date,Time,Unix_Timestamp");
    logFile.flush();
  }

  Serial.println("CSV FILE: READY");
  Serial.println("------------------------------");

  // Data collection
  for (int i = 1; i <= TOTAL_READINGS; i++) {

    DateTime now = rtc.now();

    // Save data
    logFile.print(i);
    logFile.print(",");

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
    logFile.print(",");

    logFile.println(now.unixtime());

    logFile.flush();

    // Serial output
    Serial.print("Reading ");
    Serial.print(i);
    Serial.print("/10 | ");

    Serial.print("Date: ");
    Serial.print(now.year());
    Serial.print("/");
    Serial.print(now.month(), DEC);
    Serial.print("/");
    Serial.print(now.day(), DEC);
    Serial.print(" ");

    Serial.print("Time: ");
    Serial.print(now.hour(), DEC);
    Serial.print(":");
    Serial.print(now.minute(), DEC);
    Serial.print(":");
    Serial.print(now.second(), DEC);
    Serial.print(" | Unix: ");
    Serial.println(now.unixtime());

    if (i < TOTAL_READINGS) {
      delay(2000);
    }
  }

  logFile.close();

  Serial.println("------------------------------");
  Serial.println("TEST 3 COMPLETE!");
  Serial.println("FILE: RTC_TEST.CSV");
  Serial.println("10 READINGS RECORDED");
  Serial.println("SD CARD FILE CLOSED SAFELY");
}

void loop() {
  // Runs once per reset.
}
