# ABR Documentation

ABR (ابر) is the weather station hardware project within Perun. It is intended to be an affordable, modular and reproducible station for monitoring local environmental conditions.

## Current status

**Phase 0 & 1: In development** — Repository foundations and planning documentation are drafted.
**Phase 2+: Planned** — Firmware, integration, prototype and release are planned; blocked until the full physical station is built.

The physical station has not been built or deployed. Bench tests have been conducted on individual modules:

- **Test 1:** MicroSD card reader, AHT20+BMP280, and CJMCU TEMT6000 — all modules tested and working together. Temperature, humidity, and light data logged as CSV to the microSD card. **BMP280 pressure excluded — sensor unreliable on this unit.**
- **Test 2:** MicroSD card reader, CJMCU TEMT6000, and AHT20 — tested and working.
- **Test 3:** DS3231 RTC module — tested individually and working.

Integration work (Phase 3) is in progress: sensor readings have been written to CSV on the microSD card during bench testing.

All hardware remains proposed and unverified for the final build.

## Documents

| Document | Status | Description |
|----------|--------|-------------|
| [Hardware overview](hardware-overview.md) | In development | Architecture, components, power/logic levels, open questions |
| [Wiring](wiring.md) | In development | Bus overview, connection notes, pre-wiring checklist |
| [Pin map](../hardware/pinmap.md) | In development | Proposed Arduino pin assignments, I²C addresses, voltage compatibility |
| [Bill of materials](../hardware/BOM.md) | In development | 6 confirmed components, ₹830 total, verification checklist |
| [Roadmap](roadmap.md) | In development | 6-phase development plan with status labels |

## Quick links

- [Main README](../../README.md)
- [Contributing guidelines](../../CONTRIBUTING.md)
- [Licence](../../LICENSE)

## Current limitations

- No physical hardware is available yet.
- No firmware has been implemented.
- No measurements or test results exist.
- Component variants, logic levels and compatibility are unverified.
- Pin assignments are proposals and must be verified against datasheets before wiring.
