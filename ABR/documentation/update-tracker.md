# ABR Update Tracker

**Purpose:** Track progress from planning to the final built-and-tested weather station.
**Status labels:** `☐` Planned | `◐` In progress | `☑` Done | `⛔` Blocked

---

## Project Phases

| Phase | Goal | Status |
|-------|------|--------|
| Phase 0 | Repository foundations (README, LICENSE, CONTRIBUTING, .gitignore) | ☑ Done |
| Phase 1 | Planning documentation (hardware overview, wiring, pinmap, BOM, roadmap) | ◐ In progress |
| Phase 2 | Firmware skeleton (config, non-blocking loop, sensor/display/SD/RTC stubs) | ☑ Done |
| Phase 3 | Integration (RTC timestamps, CSV logging to SD, TFT display output) | ◐ In progress |
| Phase 4 | Reliability (error handling, measurement intervals, calibration) | ☐ Planned |
| Phase 5 | Prototype (physical build, verified wiring diagram, test results, photos) | ☐ Planned |
| Phase 6 | Release (tagged version, setup/troubleshooting docs) | ☐ Planned |

---

## Bench Test Log

| Test | Modules | Result | Date |
|------|---------|--------|------|
| Test 1 | MicroSD card reader + AHT20+BMP280 + CJMCU TEMT6000 | All working together; temperature, humidity, and light data logged as CSV to microSD card. **BMP280 pressure excluded — sensor unreliable on this unit.** | — |
| Test 2 | MicroSD card reader + CJMCU TEMT6000 + AHT20 | Tested and working | — |
| Test 3 | DS3231 RTC module | Tested individually, working | — |

**Acquired, not tested:** ST7789 TFT display. **Not yet acquired/tested:** SmartElex level converter, full integrated station

---

## Hardware Verification Checklist

- [ ] Confirm logic voltage of every module against its datasheet
- [ ] Confirm whether level shifting is required for each device (SmartElex converter)
- [ ] Confirm I²C addresses do not conflict (DS3231: 0x68, AHT20: 0x38, BMP280: 0x76/0x77)
- [ ] Confirm SPI devices use separate chip-select pins (TFT: D10, SD: D4)
- [ ] Confirm total current consumption against Uno 3.3 V rail capacity (~150 mA)
- [ ] Record exact module variant used for each component
- [ ] Verify pin assignments against physical modules before wiring final build

---

## Firmware Milestones

### config.h
- [x] Pin assignments defined (TFT CS D10, DC D7, RST D8; SD CS D4; Light A0; I²C A4/A5)
- [x] I²C addresses defined (DS3231 0x68, AHT20 0x38, BMP280 0x76)
- [x] Measurement intervals defined (RTC 1s, ENV 5s, Light 2s, Log 60s, Display 10s)
- [x] Compile-time pin conflict checks
- [x] Architecture guard (AVR only)
- [x] SPI settings (TFT 8MHz MODE0, SD 4MHz MODE0)

### abr_firmware.ino (skeleton — stubs awaiting hardware)
- [x] Non-blocking main loop with per-module scheduling
- [x] SPI transaction guards (`spiBeginTFT/EndTFT`, `spiBeginSD/EndSD`)
- [x] AVR Watchdog Timer (8s timeout, `wdt_reset()` every 1s)
- [x] Error code enum + error tracking (`recordError`, `errorCounts`)
- [x] Packed data structs (`EnvReading`, `LightReading`, `DateTime`)
- [x] `logToSerial()` variadic logging with PROGMEM support
- [x] `freeRam()` diagnostic
- [◐] `setupSD()` — tested during bench testing (CSV logging to SD with sensor data); firmware driver pending
- [ ] `setupRTC()` — implement with RTClib, set from `__DATE__` `__TIME__` on first boot
- [ ] `setupTFT()` — implement with Adafruit_ST7789, splash screen
- [ ] `setupSensors()` — implement AHT20, BMP280, TEMT6000 initialization
- [ ] `loopRTC()` — read DS3231, populate `currentTime`
- [ ] `loopEnvironment()` — read AHT20 + BMP280, validate ranges
- [ ] `loopLight()` — read analog A0, convert to lux
- [◐] `loopLog()` — tested during bench testing (CSV logging to SD with temperature, humidity, light); firmware driver pending
- [ ] `loopDisplay()` — draw readings on TFT (streaming, no framebuffer)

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

1. Verify ST7789 TFT works with the Uno via the level converter (display acquired, not yet tested)
2. Acquire SmartElex level converter if not already on hand
3. Implement `setupSD()` and `loopLog()` for CSV logging
4. Implement `setupRTC()` and `loopRTC()` for timestamps
5. Implement `setupSensors()`, `loopEnvironment()`, `loopLight()`
6. Implement `setupTFT()` and `loopDisplay()` for local readout
7. Build physical prototype on breadboard/perfboard
8. Run full integrated test (all modules + logging + display)
9. Document verified wiring diagram and take photos
10. Tag a release version

---

## Notes

- The physical station has **not** been built yet. All pin assignments and voltage levels are proposals and must be verified against the specific modules you receive.
- Do not connect 5 V Uno logic directly to 3.3 V modules without confirming they are 5 V tolerant or using the SmartElex level converter.
- Update this tracker as each item is completed.
