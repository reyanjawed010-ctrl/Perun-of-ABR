# Bill of Materials (BOM)

| Component | Quantity | Price |
|---|---:|---:|
| DS3231 RTC Module | 1 | ₹219 |
| MicroSD Card Reader Module | 1 | ₹39 |
| CJMCU TEMT6000 Ambient Light Sensor | 1 | ₹89 |
| AHT20 + BMP280 Temperature, Humidity & Pressure Module | 1 | ₹149 |
| 0.96 inch SSD1306 OLED Display (128×64, I²C) | 1 | ₹129 |
| SmartElex Bi-Directional Logic Level Converter | 1 | ₹45 |
| **Total** | | **₹670** |

**Status: Acquired.** All of the components have been purchased for the final station. Individual and integrated bench tests have been conducted:

- **Test 1:** MicroSD card reader, AHT20+BMP280, and CJMCU TEMT6000 — all modules tested and working together. Temperature, humidity, and light data were logged as CSV to the microSD card.
- **Test 2:** MicroSD card reader, CJMCU TEMT6000, and AHT20 — tested and working.
- **Test 3:** DS3231 RTC module — tested individually and working.
- **Test 4:** 0.96 inch OLED display — tested individually and working.
- **Test 5:** Light, humidity, and temperature readings — all three displaying correctly on the OLED.
- **Test 5.5:** Experimental rain indicator using temperature trend and humidity — tested and working.
- **Test 6:** Full integration — MicroSD card reader, AHT20, CJMCU TEMT6000, DS3231 RTC, and 0.96 inch OLED display working together with CSV logging (`WEATHER6.CSV`) and OLED readout. (BMP280 pressure excluded — its hardware is not working.)

**Notes:**
- Prices may vary by region, supplier, and over time.
- Clone and third-party module variants can differ significantly. Always verify the specific board received.
- Do not substitute components without checking compatibility and updating the documentation.
- 0.96 inch OLED modules commonly use I2C address 0x3C (some variants use 0x3D) — confirm the address of the specific module before wiring.
- The current BMP280 unit on the AHT20+BMP280 module is not working and is excluded from integrated testing (Test 6).

**Verification before purchase:**
- [ ] Check local availability of each component.
- [ ] Check the current price.
- [ ] Check the datasheet and confirm the logic level of each module.
- [ ] Check the module variant and pinout.
- [ ] Confirm compatibility with the Arduino Uno R3's 5v architecture.
- [ ] Check power requirements and confirm the power supply can meet them.
- [ ] Determine whether level shifters or external regulators are needed.
- [ ] Record the exact module ordered once purchased.
- [ ] Update this file with verified information after purchase.
