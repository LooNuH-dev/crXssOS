#include "ui.h"

#include <Wire.h>
#include <stdio.h>
#include <string.h>

#include "logic.h"
#include "pins.h"

Adafruit_SSD1306 display(128, 64, &Wire, -1);

bool uiBegin() {
    Wire.begin(PIN_SDA, PIN_SCL);
    // periphBegin=false: the bus is already started on our pins.
    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS, true, false)) {
        return false;
    }
    // A row may end flush with the screen edge; wrapping would move its last
    // character, whose blank column is off screen, to the next line.
    display.setTextWrap(false);
    return true;
}

void printCentred(const char* text, int y, int size) {
    display.setTextSize(size);
    display.setCursor((display.width() - textWidth(strlen(text), size)) / 2, y);
    display.print(text);
}

void drawBottomBar(const char* title, int page, int count) {
    constexpr int MARKER = 5;
    constexpr int MARKER_STEP = 8;

    display.drawFastHLine(0, BOTTOM_BAR_Y, display.width(), SSD1306_WHITE);
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, BOTTOM_BAR_Y + 3);
    display.print(title);

    int x = (display.width() - (count * MARKER_STEP - (MARKER_STEP - MARKER))) / 2;
    for (int i = 0; i < count; ++i, x += MARKER_STEP) {
        if (i == page) {
            display.fillRect(x, BOTTOM_BAR_Y + 4, MARKER, MARKER, SSD1306_WHITE);
        } else {
            display.drawRect(x, BOTTOM_BAR_Y + 4, MARKER, MARKER, SSD1306_WHITE);
        }
    }

    char number[12];
    snprintf(number, sizeof number, "%d/%d", page + 1, count);
    display.setCursor(display.width() - 6 * static_cast<int>(strlen(number)),
                      BOTTOM_BAR_Y + 3);
    display.print(number);
}
