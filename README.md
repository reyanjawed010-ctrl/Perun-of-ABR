# Perun

PERUN is an open-source weather monitoring project focused on making environmental data accessible through affordable, modular and locally buildable technology.

# ABR — The Weather Station

ABR is the hardware component of PERUN: a modular weather station designed for both rural and urban environments.

## Measurements

1. Temperature and humidity (AHT20)
2. Light intensity (CJMCU TEMT6000)

## Our Principles

1. Open source — Designs and code should be freely available.
2. Modular — Components should be easy to replace, repair and upgrade.
3. Affordable — Keep costs accessible, including for resource-limited communities.
4. Reproducible — Make local construction and replication possible.
5. Community-driven — Encourage collaboration, contributions and improvement.

## Contributing

Suggestions, ideas and contributions are welcome.

PERUN is being developed by me alongside my friend and project partner, Susheel. A huge thanks to him for being part of this project.

## Current Status

ABR is in the planning and prototyping phase. Bench tests have been conducted on individual modules:

- **Test 1:** MicroSD card reader, AHT20+BMP280, and CJMCU TEMT6000 — bench tested; temperature, humidity, and light data logged as CSV to microSD card. **Note: BMP280 pressure readings are unreliable on this unit and will not be included in the final station.**
- **Test 2:** MicroSD card reader, CJMCU TEMT6000, and AHT20 — tested and working.
- **Test 3:** DS3231 RTC module — tested individually and working.

Integration work (Phase 3) is in progress: sensor readings have been written to CSV on the microSD card during bench testing.

The full weather station has not yet been physically built or deployed. Hardware files, firmware and documentation will be added as development progresses.

This section will be updated as the project moves towards its first prototype.

---

*Built with the assistance of [OpenCode](https://opencode.ai) and [NVIDIA Nemotron 3 Ultra](https://www.nvidia.com/en-us/ai/nemotron-3-ultra/) — the actual thinking of this project is human, not AI slop.*
