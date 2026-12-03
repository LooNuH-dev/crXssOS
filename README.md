# crXssOS

Firmware for the ESP32-WROOM-32, written from scratch with no code carried over from other projects.

## Hardware

- ESP32-WROOM-32 dev board
- GME12864-11 OLED, SSD1306, 128x64, I²C
- BMP280 barometer, I²C
- RGB LED, common cathode (not driven yet)
- 3 tactile buttons
- Piezo buzzer

## Pins

With the component side up and USB-C at the bottom, GPIO12 (action button) and GPIO33 (buzzer) are on the left side of the board; all other signals are on the right.

| Signal | GPIO | Wiring |
|---|---|---|
| Buzzer | 33 | to GND |
| I²C SCL (OLED, BMP280) | 23 | shared bus |
| I²C SDA (OLED, BMP280) | 22 | shared bus |
| Button 1 | 19 | to GND, `INPUT_PULLUP` |
| Button 2 | 18 | to GND, `INPUT_PULLUP` |
| Action button | 12 | to GND, `INPUT_PULLUP` |
| LED blue | 17 | through 220–330 Ω |
| LED red | 16 | through 220–330 Ω |
| LED green | 4 | through 220–330 Ω |

OLED and BMP280 are powered from 3V3.

**GPIO12 is a boot strapping pin:** wire the action button to GND only and never pull the pin up to 3V3, or the board may fail to boot.

## Build and flash

Needs [PlatformIO](https://platformio.org/).

```sh
pio run -e esp32              # build
pio run -e esp32 -t upload    # flash over USB
pio device monitor            # serial log, 115200 baud
sh test/host/run.sh           # host tests, needs only a C++17 compiler
```

## Pages

- **TEMP**: room temperature in °C.
- **SETTINGS**: buzzer volume. Each press of the action button steps OFF, LOW, MEDIUM, LOUD and back to OFF; the beep that confirms it plays at the new level. The level is kept across power cycles. The default is LOUD, and the boot melody follows the setting.
- **ABOUT**: logo, version and author.

## Controls

Button 1 goes back, button 2 goes forward, and the action button runs the page's action; on a page without one it gives a low double beep. A button acts when released.
