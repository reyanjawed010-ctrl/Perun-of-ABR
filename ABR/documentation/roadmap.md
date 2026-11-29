# Roadmap

Status labels: **Planned**, **In development**, **Implemented**, **Tested**. Only mark work as Implemented when it exists, and as Tested when it has been verified on the physical hardware.

## Phase 0 — Repository foundations

**Status: In development**

- Add contribution guidance and ignore rules.
- Keep the README and project status accurate.
- Choose a licence (MIT — done).

## Phase 1 — Planning documentation

**Status: In development**

- Document the proposed hardware architecture.
- Document proposed pin assignments and wiring considerations.
- Record the proposed bill of materials.
- Identify open questions and verification tasks.

## Phase 2 — Firmware skeleton

**Status: Planned**

- Add configuration for pins and measurement intervals.
- Implement a non-blocking main loop.
- Add one sensor module at a time.
- Bench-test each sensor when the hardware is available.

## Phase 3 — Integration

**Status: Planned**

- Add real-time clock timestamps.
- Add CSV logging to the microSD card.
- Add local display output.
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

- No physical hardware has been acquired for the final station.
- Exact module variants and logic levels are unverified for the final build.
- No firmware has been written.
- No measurements or test results exist for the deployed station.

Bench tests completed on individual modules:

- **Test 1:** MicroSD card reader, AHT20+BMP280, and CJMCU TEMT6000 — all modules tested and working together. Temperature, humidity, and light data logged as CSV to the microSD card. **BMP280 pressure excluded — sensor unreliable on this unit.**
- **Test 2:** MicroSD card reader, CJMCU TEMT6000, and AHT20 — tested and working.
- **Test 3:** DS3231 RTC module — tested individually and working.
