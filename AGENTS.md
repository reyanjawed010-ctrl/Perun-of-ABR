# AGENTS.md — PI Coding Agent Instructions for Perun (Nimbus Project)

## Project Identity

- **Project**: Nimbus (broader software + open-source hardware ecosystem)
- **Hardware**: Perun (ابر) — low-cost, modular weather monitoring station
- **Primary platform**: Arduino Uno R3
- **Development approach**: Open-source, modular, community-driven
- **License**: MIT
- **Repository**: `praveenshabnam010-ctrl/Nimbus-of-Perun` (public, `main` branch)
- **Clone path**: `/home/samimj/Projects/Nimbus-of-Perun`

## Project Status

The physical weather station has **not yet been built**. No components have been purchased for the final station. Bench tests have been conducted on individual modules:

- **Test 1:** MicroSD card reader, AHT20+BMP280, and CJMCU TEMT6000 — all modules tested and working together. Temperature, humidity, and light data were logged as CSV to the microSD card.
- **Test 2:** MicroSD card reader, CJMCU TEMT6000, and AHT20 — tested and working.
- **Test 3:** DS3231 RTC module — tested individually and working.

All hardware documentation remains **proposed / unverified** for the final build. No firmware drivers have been implemented yet, but integration (CSV logging to SD with sensor data) was tested during bench testing.

Current status: **Planning and documentation phase**. Roadmap Phase 0 and Phase 1 are in development; Phase 2 (firmware skeleton) is planned; Phase 3 (integration) is in progress.

---

## Core Objectives (from Perun guide)

All development decisions must follow these principles:

1. **Affordability** — Keep cost low. Prefer commonly available components.
2. **Modularity** — Independent, replaceable modules.
3. **Open source** — Code, docs, and design files publicly accessible.
4. **Reproducibility** — Anyone can replicate using docs and common parts.
5. **Reliability** — Dependable measurements over unnecessary features.
6. **Simplicity** — Avoid overengineering.

## Confirmed Hardware Components (BOM — ₹670 total)

| Component | Qty | Price | Interface | Notes |
|-----------|-----|-------|-----------|-------|
| DS3231 RTC Module | 1 | ₹219 | I²C | Real-time clock |
| MicroSD Card Reader Module | 1 | ₹39 | SPI | Local data storage |
| CJMCU TEMT6000 Ambient Light Sensor | 1 | ₹89 | Analog (A0) | Light intensity |
| AHT20 + BMP280 Module | 1 | ₹149 | I²C | Temp, humidity, pressure |
| 0.96 inch SSD1306 OLED | 1 | ₹129 | I2C | Local display |
| SmartElex Bi-Directional Logic Level Converter | 1 | ₹45 | — | 5 V ↔ 3.3 V |
| **Total** | | **₹670** | | |

**Not included:** Rain gauge (removed by user decision).

**Already available:** Arduino Uno R3, microSD card, breadboard, jumper wires.

**Prices from:** Robu.in (12 November 2026) — may vary by region/supplier.

## Pin Map (Arduino Uno R3 — PROPOSED, NOT VERIFIED)

| Bus | Signal | Pin | Device | Notes |
|-----|--------|-----|--------|-------|
| I²C | SDA | A4 | DS3231, AHT20+BMP280 | Shared bus |
| I²C | SCL | A5 | DS3231, AHT20+BMP280 | Shared bus |
| SPI | MOSI | D11 | MicroSD | Shared bus |
| SPI | MISO | D12 | MicroSD | Shared bus |
| SPI | SCK | D13 | MicroSD | Shared bus |
| I2C | SDA | A4 | 0.96 inch OLED | Shared bus, address typically 0x3C — verify |
| SPI | CS | D4 | MicroSD | Active low |
| I2C | SCL | A5 | 0.96 inch OLED | Shared bus |

| Analog | OUT | A0 | CJMCU TEMT6000 | Light sensor |
| Power | 5 V | — | DS3231 | Uno regulated output |
| Power | 3.3 V | — | AHT20+BMP280, MicroSD, OLED (verify variant) | Limited current capacity |

**Critical:** Arduino Uno R3 is 5 V logic. Many modules are 3.3 V. Use the SmartElex level converter where required. Verify every pin assignment against datasheets before wiring. No hardware testing done yet.

## Repository Structure (current)

```
Nimbus-of-Perun/
├── README.md
├── LICENSE (MIT)
├── CONTRIBUTING.md
├── .gitignore
└── Perun/
    ├── documentation/
    │   ├── index.md
    │   ├── hardware-overview.md
    │   ├── wiring.md
    │   └── roadmap.md
    └── hardware/
        ├── BOM.md
        └── pinmap.md
```

**No `Perun/firmware/` directory exists yet.** Firmware development (Phase 2) is blocked until physical hardware is available for testing.

---

## Rules for Working on This Project (from Perun guide)

### Things you MUST NOT do
- Do not invent hardware specifications.
- Do not pretend the physical station has already been built.
- Do not fabricate testing results, measurements, or accuracy claims.
- Do not add expensive components without justification.
- Do not introduce unnecessary IoT infrastructure or cloud dependencies.
- Do not overcomplicate the software architecture.
- Do not create large amounts of placeholder content.
- Do not add dependencies without explaining their purpose.
- Do not make unrelated changes to the repository.
- Do not commit API keys, credentials, or other secrets.

### Documentation standards
- Use **British English**.
- Prefer clear, straightforward language.
- Explain technical terms when appropriate.
- Use status labels: **Planned** / **In development** / **Implemented** / **Tested**.
- Do not document proposed features as implemented.
- Never invent test results or specifications.

### Coding standards (Arduino C/C++)
- Write readable, maintainable code.
- Use meaningful variable and function names.
- Keep modules responsible for specific tasks.
- Avoid unnecessary libraries; prefer lightweight dependencies.
- Comment important or non-obvious logic.
- Handle sensor errors and missing readings gracefully.
- Avoid blocking operations that interfere with measurement scheduling.
- Respect sensor measurement intervals.
- Keep units consistent.

### Hardware rules
- Prefer standard protocols (I²C, SPI).
- Document all pin assignments.
- Verify compatibility against datasheets before recommending components.
- Consider price, availability, reliability, and power consumption.

---

## Development Workflow

1. Inspect the existing repository before making changes.
2. Read existing documentation and source code.
3. Understand the intended functionality.
4. Identify missing information.
5. Propose an implementation before making major architectural changes.
6. Implement changes in manageable steps.
7. Check code for errors and compatibility.
8. Update relevant documentation.
9. Summarise the changes made.

Do not overwrite user-created work without permission. If a technical decision affects cost, hardware compatibility, or architecture, explain trade-offs first.

---

## What Has Been Done (by the coding agent)

- Cloned `praveenshabnam010-ctrl/Nimbus-of-Perun` to `/home/samimj/Projects/Nimbus-of-Perun`
- Added `.gitignore` (Arduino build artefacts, IDE files, secrets)
- Added `CONTRIBUTING.md` with contribution guidelines, coding standards, AI assistance note
- Switched `LICENSE` from GPL-3.0 to MIT
- Updated `README.md` footer attribution (OpenCode + NVIDIA Nemotron 3 Ultra)
- Created `Perun/documentation/index.md`
- Created `Perun/documentation/hardware-overview.md` (updated for confirmed components)
- Created `Perun/documentation/wiring.md` (updated for confirmed components)
- Created `Perun/documentation/roadmap.md`
- Created `Perun/hardware/BOM.md` (₹830 total, confirmed components)
- Created `Perun/hardware/pinmap.md` (proposed pin assignments for confirmed components)
- Bench-tested individual modules: MicroSD card reader, AHT20+BMP280, CJMCU TEMT6000 (Test 1 — all working together; temperature, humidity, and light data logged as CSV to microSD card); MicroSD card reader, CJMCU TEMT6000, AHT20 (Test 2 — working); DS3231 RTC module (Test 3 — working individually)

## What Remains

- **Phase 2: Firmware skeleton** — `abr_firmware.ino`, `config.h` implemented as stubs. Sensor module drivers pending hardware.
- **Phase 3: Integration** — RTC timestamps, CSV logging, OLED display output. **In progress** — CSV logging to microSD card with temperature, humidity, and light data tested during bench testing.
- **Phase 4: Reliability** — Error handling, measurement intervals, calibration.
- **Phase 5: Prototype** — Physical build, test results, photos, verified wiring diagram.
- **Phase 6: Release** — Tagged version, setup/troubleshooting docs.

## AI Assistance Note

This project uses AI tools (OpenCode, NVIDIA Nemotron 3 Ultra) for coding assistance. All design decisions, review, and responsibility remain with the human maintainers. AI-generated content must be verified before committing. AI is a tool, not the main character.

---

## Key Files Reference

| File | Purpose |
|------|---------|
| `README.md` | Project overview, status, principles |
| `CONTRIBUTING.md` | Contribution guidelines, coding standards |
| `Perun/documentation/hardware-overview.md` | Architecture, components, power/logic levels |
| `Perun/documentation/wiring.md` | Bus overview, connection notes, pre-wiring checklist |
| `Perun/hardware/pinmap.md` | Proposed Arduino pin assignments |
| `Perun/hardware/BOM.md` | Component list with prices |
| `Perun/documentation/roadmap.md` | Development phases and status |
| `Perun/documentation/index.md` | Documentation index |
