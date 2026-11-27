# crXssOS

Firmware for the ESP32-WROOM-32, written from scratch with no code carried over from other projects.

## Hardware

- ESP32-WROOM-32 dev board
- GME12864-11 OLED, SSD1306, 128x64, I²C
- BMP280 barometer, I²C
- RGB LED
- 2 tactile buttons
- Piezo buzzer

## Pins

With the component side up and USB-C at the bottom, the buzzer is on the left side of the board; all other signals are on the right.

| Signal | GPIO | Wiring |
|---|---|---|
| Buzzer | 14 | to GND |
| I²C SCL (OLED, BMP280) | 23 | shared bus |
| I²C SDA (OLED, BMP280) | 22 | shared bus |
| Button 1 | 19 | to GND, `INPUT_PULLUP` |
| Button 2 | 18 | to GND, `INPUT_PULLUP` |
| LED blue | 17 | through 220–330 Ω |
| LED red | 16 | through 220–330 Ω |
| LED green | 4 | through 220–330 Ω |

OLED and BMP280 are powered from 3V3.
