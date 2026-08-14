# OpenRadio32 — Hardware Pinout

## ESP32-S3 GPIO assignment

The following signal assignments are confirmed by the current OpenRadio32 firmware.

| GPIO | Function | Peripheral |
|---:|---|---|
| GPIO 4 | LED Bar DATA | WS2812 LED bar, 8 LEDs |
| GPIO 5 | I2S BCLK | PCM5102A |
| GPIO 6 | I2S L/R Clock | PCM5102A |
| GPIO 7 | I2S DATA | PCM5102A |
| GPIO 8 | I2C SDA | SSD1306 OLED |
| GPIO 9 | I2C SCL | SSD1306 OLED |
| GPIO 10 | Encoder A | EC11 |
| GPIO 11 | Encoder B | EC11 |
| GPIO 12 | Encoder SW | EC11 push button |
| GPIO 48 | RGB LED DATA | On-board RGB LED |

## Connection overview

### OLED SSD1306

- SDA → GPIO 8
- SCL → GPIO 9

### Rotary Encoder EC11

- A → GPIO 10
- B → GPIO 11
- SW → GPIO 12
- GND → common ground

### PCM5102A I2S DAC

- BCLK → GPIO 5
- L/R Clock → GPIO 6
- DATA → GPIO 7

### RGB LED

- DATA → GPIO 48

### WS2812 LED Bar

- DATA → GPIO 4
- Quantity → 8 LEDs

## Important

This document intentionally records only assignments that have been confirmed for the current firmware.

Power connections, regulator details, exact physical module variants and any board-specific wiring should be verified against the assembled hardware before this document is used as a construction guide.
