# crXssOS firmware v1: design

Hardware and pins: see `README.md`. Written from scratch; no MPU6500.

## Goal
First usable firmware: boot splash, paged menu, room thermometer, About page.

## Non-goals
RGB LED behaviour (the LED stays off), Wi-Fi.

## Approaches
- **Chosen: Arduino framework + PlatformIO, small modules** (display, buttons, sound, one file per page). Adding a page barely touches the rest.
- Single sketch: faster at first, hard to follow as menus grow.
- ESP-IDF: more control, much more code for this scope.

Libraries for the OLED and BMP280 are off the shelf. I2C needs `Wire.begin(22, 23)` (SDA, SCL).

## Behaviour
- **Boot:** splash for about 2 s with a greeting melody; the sensor is initialised meanwhile. Left: Teto. Right: the `crXssOS` logo: ordinary console-font text, all letters the same size, with a 2 px circle centred on the `X` that spans from the middle of `r` to the middle of the first `s`. The circle passes behind those two letters: each has a 1 px dark outline.
- **Layout:** top area for the page; bottom bar with the page name (left), one marker per page with the current one highlighted, and `n/total`.
- **Buttons:** 1 = back, 2 = forward, wrapping around; a third is the action button. Each acts on release, independently of the others.
- **Action:** press the action button.
- **Sound:** distinct short beeps for back, forward and action, and a low double beep for the action button on a page without an action. Beeps do not block button polling.
- **Temperature page:** only a thermometer icon and the value in °C, as large as fits, centred above the bottom bar. Shows `NO SENSOR` if the BMP280 does not respond.
- **Page order:** temperature, settings, about.
- **Settings page:** buzzer volume, shown large. Action steps OFF, LOW, MEDIUM, LOUD, OFF; the confirmation beep plays at the new level. Volume is the PWM duty (LEDC), one table in `src/sound.cpp`. Saved in NVS and loaded before the splash, so the greeting follows it; a missing or out-of-range value means LOUD. OFF is fully silent, with the buzzer pin low.
- **About page:** a designed, centred screen: the same `crXssOS` logo as on the splash, the version and `by LooNuH`; nothing else. No action.

## Constraints
- The BMP280 can read high from self-heating and nearby parts: keep a calibration offset to trim against a reference thermometer.
- The Teto picture on the splash is a 1-bit, hand-cleaned conversion of an existing picture; it is in a separate file so it is easy to replace.
- The RGB LED is common cathode; v1 does not use it, so the LED pins are left unconfigured.
