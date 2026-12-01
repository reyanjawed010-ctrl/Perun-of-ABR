# Display Module

## Purpose
Drives the 0.96 inch SSD1306 OLED display (128×64, I²C) for local readout of sensor data and station status.

## Hardware
- **Module:** 0.96 inch SSD1306 OLED (128×64)
- **Interface:** I²C (shared bus with DS3231 RTC and AHT20+BMP280)
- **Pins (from config.h, verified against pinmap.md):**
  - SDA: A4 (shared I²C bus)
  - SCL: A5 (shared I²C bus)
  - Address: 0x3C typical (some variants use 0x3D — verify)
- **Power:** 3.3 V — verify the specific module variant; some modules include a regulator and accept 5 V VCC
- **Rotation:** handled by the SSD1306 driver via setRotation

## Planned Responsibilities
- **Initialisation** — Driver init via I²C, address check, rotation, splash screen
- **Data screens** — Cycle through: current readings, min/max, status, settings
- **Status indicators** — SD card, RTC, sensor health, battery (if added)
- **Sleep/wake** — Display power management for energy saving

## Current Status
**STUBBED** — Functions exist in `abr_firmware.ino` but return false / do nothing:

## Implementation Status
| Function | Status | Description |
|----------|--------|-------------|
| `setupOLED()` | STUBBED | Returns `false`; records `ERR_OLED_INIT` |
| `loopOLED()` | STUBBED | Empty body; called every `INTERVAL_DISPLAY` (10 s) |
| `ADDR_OLED` | IMPLEMENTED | I²C address 0x3C defined in `config.h` |
| `OLED_WIDTH` / `OLED_HEIGHT` | IMPLEMENTED | 128×64 defined in `config.h` |

## Integration Points
- Reads `currentEnv`, `currentLight`, `currentTime` from main firmware
- Requires `sdCardReady`, `rtcReady`, `sensorsReady` flags for status display
- Shares the I²C bus with the `time` module (DS3231) and `sensors` module (AHT20+BMP280) — each device has its own address, so they coexist on the same two wires

## Files (Planned)
- `display.h` / `display.cpp` — Public API: `display_init()`, `display_update()`, `display_sleep()`, `display_wake()`
- Font definitions, screen layout helpers

## Dependencies
- `Wire.h` (I²C)
- `Adafruit_SSD1306` + `Adafruit_GFX` (or lightweight alternative)

## Notes
- Verify the OLED module variant before wiring: logic voltage (3.3 V vs 5 V) and I²C address (0x3C vs 0x3D) differ between suppliers.
- Since the OLED is on the shared I²C bus, confirm no address conflict with the DS3231 (0x68) and AHT20 (0x38).
- No SPI chip-select or DC/RST pins are needed for the OLED.
- **Voltage warning:** if the OLED module is not 5 V tolerant, use the SmartElex level converter or confirm the module includes level shifting.
