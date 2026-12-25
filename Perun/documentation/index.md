# Perun Documentation

Perun (ابر) is the weather station hardware project within Nimbus. It is intended to be an affordable, modular and reproducible station for monitoring local environmental conditions.

## Current status

**Phase 0: Done** — Repository foundations are in place.
**Phase 1: In development** — Planning documentation is drafted and being refined.
**Phase 2: Done (skeleton)** — `Perun/firmware/perun_firmware.ino` and `config.h` are implemented as stubs.
**Phase 3: In progress** — Bench integration (Test 6) is working; porting tested drivers into the main firmware is pending.

The final physical station has not yet been assembled or deployed. Bench tests have been conducted on individual modules and integrated setups:

- **Test 1:** MicroSD card reader, AHT20+BMP280, and CJMCU TEMT6000 — all modules tested and working together. Temperature, humidity, and light data were logged as CSV to the microSD card.
- **Test 2:** MicroSD card reader, CJMCU TEMT6000, and AHT20 — tested and working.
- **Test 3:** DS3231 RTC module — tested individually and working.
- **Test 4:** 0.96 inch OLED display — tested individually and working.
- **Test 5:** Light, humidity, and temperature readings — all three displaying correctly on the OLED.
- **Test 5.5:** Experimental rain indicator using temperature trend and humidity — tested and working.
- **Test 6:** Full integration — MicroSD card reader, AHT20, CJMCU TEMT6000, DS3231 RTC, and 0.96 inch OLED display working together with CSV logging (`WEATHER6.CSV`) and OLED readout. (BMP280 pressure excluded — its hardware is not working.)

All hardware documentation remains unverified for the final deployed build.

## Documents

| Document | Status | Description |
|----------|--------|-------------|
| [Hardware overview](hardware-overview.md) | In development | Architecture, components, power/logic levels, open questions |
| [Wiring](wiring.md) | In development | Bus overview, connection notes, pre-wiring checklist |
| [Pin map](../hardware/pinmap.md) | In development | Proposed Arduino pin assignments, I²C addresses, voltage compatibility |
| [Bill of materials](../hardware/BOM.md) | In development | 6 confirmed components, ₹670 total, verification checklist |
| [Roadmap](roadmap.md) | In development | 6-phase development plan with status labels |
| [Update tracker](update-tracker.md) | In development | Detailed phase, bench-test, and firmware milestone tracker |

## Quick links

- [Main README](../../README.md)
- [Contributing guidelines](../../CONTRIBUTING.md)
- [Licence](../../LICENSE)

## Current limitations

- The final weather station enclosure and permanent build have not yet been assembled or deployed.
- Firmware modules in `Perun/firmware/` are still stubs; working code currently lives in the bench-test sketches (`Perun/test*.ino`).
- The BMP280 pressure sensor hardware on the current module is not working and is excluded from Test 6.
- Component variants, logic levels and compatibility are not yet formally recorded for the final build.
- Pin assignments should be verified against datasheets before permanent wiring.

## Prototype photos (proof of concept)

- [Live OLED readout (Test 5.5)](images/oled-live-readout.jpg) — 0.96 inch I²C OLED showing temperature, humidity, light, and experimental rain indicator readings.
- [Prototype internals](images/prototype-internals.jpg) — Inside the cardboard prototype enclosure showing the Arduino Uno R3, breadboard, 9 V battery supply, and wiring.
- [Enclosure front view](images/prototype-enclosure.jpg) — Front view of the cardboard prototype enclosure with the OLED mounted in a cutout.
