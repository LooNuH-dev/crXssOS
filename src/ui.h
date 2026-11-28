#pragma once
#include <Adafruit_SSD1306.h>

constexpr uint8_t OLED_ADDRESS = 0x3C;
constexpr int BOTTOM_BAR_Y = 52;  // pages draw above this row

extern Adafruit_SSD1306 display;

// Starts the I2C bus and the display. False only if the display driver cannot
// start (no memory); a missing OLED still returns true.
bool uiBegin();
// One line of console font, centred across the screen, its top at y.
void printCentred(const char* text, int y, int size);
// page is 0-based.
void drawBottomBar(const char* title, int page, int count);
