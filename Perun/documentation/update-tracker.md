# Perun Update Tracker

**Purpose:** Track progress from planning to the final built-and-tested weather station.
**Status labels:** `☐` Planned | `◐` In progress | `☑` Done | `⛔` Blocked

---

## Project Phases

| Phase | Goal | Status |
|-------|------|--------|
| Phase 0 | Repository foundations (README, LICENSE, CONTRIBUTING, .gitignore) | ☑ Done |
| Phase 1 | Planning documentation (hardware overview, wiring, pinmap, BOM, roadmap) | ◐ In progress |
| Phase 2 | Firmware skeleton (config, non-blocking loop, sensor/display/SD/RTC stubs) | ☑ Done |
| Phase 3 | Integration (RTC timestamps, CSV logging to SD, OLED display output) | ◐ In progress |
| Phase 4 | Reliability (error handling, measurement intervals, calibration) | ☐ Planned |
| Phase 5 | Prototype (physical build, verified wiring diagram, test results, photos) | ☐ Planned |
| Phase 6 | Release (tagged version, setup/troubleshooting docs) | ☐ Planned |

---

## Bench Test Log

| Test | Modules | Result | Date |
|------|---------|--------|------|
| Test 1 | MicroSD card reader + AHT20+BMP280 + CJMCU TEMT6000 | All working together; temperature, humidity, and light data logged as CSV to microSD card | — |
| Test 2 | MicroSD card reader + CJMCU TEMT6000 + AHT20 | Tested and working | — |
| Test 3 | DS3231 RTC module | Tested individually, working | — |
| Test 4 | 0.96 inch SSD1306 OLED display | Tested individually, working (TFT could not be tested — breakout adapter unavailable) | — |
| Test 5 | AHT20 + CJMCU TEMT6000 + 0.96 inch OLED | Light, humidity, and temperature readings displaying correctly on the OLED | — |
| Test 5.5 | AHT20 + CJMCU TEMT6000 + 0.96 inch OLED | Experimental rain indicator using temperature trend and humidity — tested and working | — |
| Test 6 | MicroSD card reader + AHT20 + CJMCU TEMT6000 + DS3231 RTC + 0.96" OLED | All modules tested and working together; temperature, humidity and light data with RTC timestamps logged as CSV (`WEATHER6.CSV`) to microSD card and shown on OLED — successful with the microSD card and everything else. (BMP280 pressure excluded — its hardware is not working.) | — |

**Not working:** BMP280 pressure sensor on the current AHT20+BMP280 module. **Pending:** Permanent station build, enclosure, and porting bench-tested drivers into `Perun/firmware/`.

---

## Hardware Verification Checklist

- [ ] Confirm logic voltage of every module against its datasheet
- [ ] Confirm whether level shifting is required for each device (SmartElex converter)
- [ ] Confirm I²C addresses do not conflict (DS3231: 0x68, AHT20: 0x38, BMP280: 0x76/0x77, OLED: 0x3C)
- [ ] Confirm chip-select pins for SPI devices (SD: D4); the OLED uses I2C (no CS pin)
- [ ] Confirm total current consumption against Uno 3.3 V rail capacity (~150 mA)
- [ ] Record exact module variant used for each component
- [ ] Verify pin assignments against physical modules before wiring final build

---

## Firmware Milestones

### config.h
- [x] Pin assignments defined (SD CS D4; Light A0; I²C A4/A5 — OLED at 0x3C)
- [x] I²C addresses defined (DS3231 0x68, AHT20 0x38, BMP280 0x76)
- [x] Measurement intervals defined (RTC 1s, ENV 5s, Light 2s, Log 60s, Display 10s)
- [x] Compile-time pin conflict checks
- [x] Architecture guard (AVR only)
- [x] SPI settings (SD 4MHz MODE0)

### perun_firmware.ino (skeleton — stubs awaiting integration)
- [x] Non-blocking main loop with per-module scheduling
- [x] SPI transaction guards (spiBeginSD/EndSD); OLED uses I2C via Wire
- [x] AVR Watchdog Timer (8s timeout, `wdt_reset()` every 1s)
- [x] Error code enum + error tracking (`recordError`, `errorCounts`)
- [x] Packed data structs (`EnvReading`, `LightReading`, `DateTime`)
- [x] `logToSerial()` variadic logging with PROGMEM support
- [x] `freeRam()` diagnostic
- [◐] `setupSD()` — tested during bench testing (CSV logging to SD with sensor data); firmware driver pending
- [◐] `setupRTC()` — tested in Tests 3 & 6 (RTClib, set from `__DATE__` `__TIME__` on power loss); firmware driver pending
- [◐] `setupOLED()` — tested in Tests 4–6 (U8g2 over I²C; `perun_firmware.ino` currently comments `Adafruit_SSD1306`); firmware driver pending
- [◐] `setupSensors()` — AHT20 and TEMT6000 tested in Tests 1–6 (BMP280 not working); firmware driver pending
- [◐] `loopRTC()` — tested in Test 6; firmware driver pending
- [◐] `loopEnvironment()` — AHT20 tested in Tests 1–6 (BMP280 excluded); firmware driver pending
- [◐] `loopLight()` — tested in Tests 1–6; firmware driver pending
- [◐] `loopLog()` — tested during bench testing (CSV logging to SD with temperature, humidity, light, and RTC timestamps); firmware driver pending
- [◐] `loopOLED()` — tested in Tests 4–6 (U8g2 page buffer mode on Uno); firmware driver pending

### Planned module files (not yet created)
- [ ] `sensors.h` / `sensors.cpp`
- [ ] `storage.h` / `storage.cpp`
- [ ] `time.h` / `time.cpp`
- [ ] `display.h` / `display.cpp`
- [ ] `power.h` / `power.cpp`
- [ ] `utils.h` / `utils.cpp`
- [ ] `comm.h` / `comm.cpp`

---

## Next Immediate Steps

1. Decide whether to replace the non-working BMP280 module or drop pressure from the v1 spec
2. Align OLED library choice in `perun_firmware.ino` (U8g2 page-buffer used in Tests 4–6 vs `Adafruit_SSD1306` comment)
3. Port tested `setupSD()` and `loopLog()` logic from `test 6.ino` into `perun_firmware.ino` / `storage/`
4. Port tested `setupRTC()` and `loopRTC()` logic into `perun_firmware.ino` / `time/`
5. Port tested `setupSensors()`, `loopEnvironment()`, and `loopLight()` logic into `perun_firmware.ino` / `sensors/`
6. Port tested `setupOLED()` and `loopOLED()` logic into `perun_firmware.ino` / `display/`
7. Build the permanent physical prototype on breadboard/perfboard with verified level shifting
8. Document the verified wiring diagram and take photos
9. Tag a release version

---

## Notes

- The physical station has **not** been built yet. All pin assignments and voltage levels are proposals and must be verified against the specific modules you receive.
- Do not connect 5 V Uno logic directly to 3.3 V modules without confirming they are 5 V tolerant or using the SmartElex level converter.
- Update this tracker as each item is completed.
