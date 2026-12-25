# Roadmap

Status labels: **Planned**, **In development**, **Implemented**, **Tested**. Only mark work as Implemented when it exists, and as Tested when it has been verified on the physical hardware.

## Phase 0 — Repository foundations

**Status: Implemented**

- Add contribution guidance and ignore rules.
- Keep the README and project status accurate.
- Choose a licence (MIT — done).

## Phase 1 — Planning documentation

**Status: In development**

- Document the proposed hardware architecture.
- Document proposed pin assignments and wiring considerations.
- Record the bill of materials.
- Identify open questions and verification tasks.

## Phase 2 — Firmware skeleton

**Status: Implemented**

- Add configuration for pins and measurement intervals (`Perun/firmware/config.h`).
- Implement a non-blocking main loop skeleton (`Perun/firmware/perun_firmware.ino`).
- Add one sensor module at a time (module stubs pending integration).
- Bench-test each sensor (completed in `Perun/test*.ino`).

## Phase 3 — Integration

**Status: In development**

- Add real-time clock timestamps (bench-tested in Test 6; firmware integration pending).
- Add CSV logging to the microSD card (bench-tested in Tests 1, 2, and 6; firmware integration pending).
- Add local display output (bench-tested in Tests 4, 5, 5.5, and 6; firmware integration pending).
- Keep each module independent and replaceable.

## Phase 4 — Reliability

**Status: Planned**

- Handle missing or invalid readings gracefully.
- Enforce sensor measurement intervals.
- Record calibration notes and measurement limitations.

## Phase 5 — Prototype

**Status: Planned**

- Build the physical station.
- Record actual test results.
- Add photographs and a verified wiring diagram.
- Document known limitations.

## Phase 6 — Release

**Status: Planned**

- Tag a documented version.
- Publish setup and troubleshooting guidance.
- Review the documentation for reproducibility.

## Current blockers

- The BMP280 pressure sensor on the current AHT20+BMP280 module is not working (excluded from Test 6).
- Exact module variants and logic levels have not yet been formally documented for the final build.
- Working code is currently in standalone bench-test sketches (`Perun/test*.ino`); porting into `Perun/firmware/` modules is pending.
- The final weather station enclosure and permanent build have not yet been assembled or deployed.

Bench tests completed on individual modules and integrated setups:

- **Test 1:** MicroSD card reader, AHT20+BMP280, and CJMCU TEMT6000 — all modules tested and working together. Temperature, humidity, and light data were logged as CSV to the microSD card.
- **Test 2:** MicroSD card reader, CJMCU TEMT6000, and AHT20 — tested and working.
- **Test 3:** DS3231 RTC module — tested individually and working.
- **Test 4:** 0.96 inch OLED display — tested individually and working.
- **Test 5:** Light, humidity, and temperature readings — all three displaying correctly on the OLED.
- **Test 5.5:** Experimental rain indicator using temperature trend and humidity — tested and working.
- **Test 6:** Full integration — MicroSD card reader, AHT20, CJMCU TEMT6000, DS3231 RTC, and 0.96 inch OLED display working together with CSV logging (`WEATHER6.CSV`) and OLED readout. (BMP280 pressure excluded — its hardware is not working.)
