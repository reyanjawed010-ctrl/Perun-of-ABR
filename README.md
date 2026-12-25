# Nimbus

Nimbus is an open-source weather monitoring project focused on making environmental data accessible through affordable, modular and locally buildable technology.

# Perun — The Weather Station

Perun is the hardware component of Nimbus: a modular weather station designed for both rural and urban environments.

## Key Measurements

1. Temperature and humidity
2. Light intensity

## Our Principles

1. Open source — Designs and code should be freely available.
2. Modular — Components should be easy to replace, repair and upgrade.
3. Affordable — Keep costs accessible, including for resource-limited communities.
4. Reproducible — Make local construction and replication possible.
5. Community-driven — Encourage collaboration, contributions and improvement.

## Contributing

Suggestions, ideas and contributions are welcome.

Nimbus is being developed by me alongside my friends and project partners, Susheel, Yashasvi and Virat. A huge thanks to him for being part of this project.

## Current Status

Perun is in the planning and prototyping phase. Bench tests have been conducted on individual modules:

- **Test 1:** MicroSD card reader, AHT20+BMP280, and CJMCU TEMT6000 — all modules tested and working together. Temperature, humidity, and light data were logged as CSV to the microSD card.
- **Test 2:** MicroSD card reader, CJMCU TEMT6000, and AHT20 — tested and working.
- **Test 3:** DS3231 RTC module — tested individually and working.
- **Test 4:** 0.96" OLED display — tested individually and working. The TFT display could not be tested because its breakout adapter is not available.
- **Test 5:** Light, humidity and temperature readings — all three displaying correctly on the OLED.
- **Test 5.5:** Rain prediction using temperature and humidity — tested and working.
- **Test 6:** Full integration — MicroSD card reader, AHT20, CJMCU TEMT6000 and 0.96" OLED display — all modules tested and working together. Temperature, humidity and light data with RTC timestamps were logged as CSV to the microSD card and shown on the OLED. (BMP280 pressure excluded — its hardware is not working.) **Successful with the microSD card and everything else.**

Integration work (Phase 3) is in progress: sensor readings have been written to CSV on the microSD card during bench testing.

The full weather station has not yet been physically built or deployed. Hardware files, firmware and documentation will be added as development progresses.

This section will be updated as the project moves towards its first prototype.

## Prototype Photos (Proof of Concept)

| Live OLED readout (Test 5.5) | Prototype internals | Enclosure front view |
| :---: | :---: | :---: |
| ![0.96 inch OLED showing temperature, humidity, light, and rain indicator readings](Perun/documentation/images/oled-live-readout.jpg) | ![Top-down view inside the cardboard prototype enclosure with Arduino Uno R3, breadboard, 9 V battery, and wiring](Perun/documentation/images/prototype-internals.jpg) | ![Front view of the cardboard prototype enclosure with the OLED mounted in a cutout](Perun/documentation/images/prototype-enclosure.jpg) |

---

*Built with the assistance of [OpenCode](https://opencode.ai) and [NVIDIA Nemotron 3 Ultra](https://www.nvidia.com/en-us/ai/nemotron-3-ultra/) — the actual thinking of this project is human, not AI slop.*
