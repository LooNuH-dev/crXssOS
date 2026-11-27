#pragma once
#include <stdint.h>

// Wiring: see README.md. The LED pins are deliberately not defined, so the
// RGB LED is never configured and stays off.
constexpr uint8_t PIN_BUZZER = 14;
constexpr uint8_t PIN_SCL = 23;
constexpr uint8_t PIN_SDA = 22;
constexpr uint8_t PIN_BTN_BACK = 19;
constexpr uint8_t PIN_BTN_FWD = 18;
