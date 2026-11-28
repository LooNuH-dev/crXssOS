#include <stdio.h>

#include "logic.h"
#include "pages.h"
#include "sensor.h"
#include "ui.h"

namespace {
void drawThermometer() {
    display.drawRoundRect(3, 3, 7, 22, 3, SSD1306_WHITE);
    display.fillCircle(6, 25, 5, SSD1306_WHITE);
    display.fillRect(5, 12, 3, 12, SSD1306_WHITE);  // mercury
}

void draw() {
    constexpr char DEGREE = static_cast<char>(248);  // in code page 437

    const float c = sensorReadC();
    display.setTextColor(SSD1306_WHITE);

    if (!validTemp(c)) {
        display.setTextSize(2);
        display.setCursor(10, 18);  // "NO SENSOR" is 108 px wide
        display.print("NO SENSOR");
        return;
    }

    drawThermometer();

    char value[12];
    snprintf(value, sizeof value, "%.1f", c);
    display.setTextSize(3);  // the widest value, -40.0, takes 90 px
    display.setCursor(18, 6);
    display.print(value);

    display.setTextSize(1);
    display.cp437(true);
    display.print(DEGREE);
    display.print('C');
}

void none() {}
}  // namespace

const Page PAGE_TEMP = {"TEMP", draw, none};
