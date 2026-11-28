#include <stdio.h>
#include <string.h>

#include "logic.h"
#include "pages.h"
#include "sensor.h"
#include "ui.h"

namespace {
// THERMOMETER_WIDTH x height pixels from (x, y).
void drawThermometer(int x, int y, int height) {
    const int centre = x + THERMOMETER_WIDTH / 2;
    const int bulbY = y + height - 5;
    display.drawRoundRect(centre - 2, y, 5, height - 6, 2, SSD1306_WHITE);
    display.fillCircle(centre, bulbY, 4, SSD1306_WHITE);
    display.drawFastVLine(centre, y + height / 3, bulbY - y - height / 3,
                          SSD1306_WHITE);  // mercury
}

void draw() {
    constexpr char DEGREE = static_cast<char>(248);  // in code page 437

    const float c = sensorReadC();
    display.setTextColor(SSD1306_WHITE);

    if (!validTemp(c)) {
        constexpr char TEXT[] = "NO SENSOR";
        display.setTextSize(2);
        display.setCursor((display.width() - textWidth(sizeof TEXT - 1, 2)) / 2,
                          (BOTTOM_BAR_Y - 7 * 2) / 2);
        display.print(TEXT);
        return;
    }

    char value[12];
    snprintf(value, sizeof value, "%.1f", c);
    const TempLayout l =
        tempLayout(strlen(value), display.width(), BOTTOM_BAR_Y);

    drawThermometer(l.iconX, l.iconY, l.iconHeight);
    display.setTextSize(l.size);
    display.setCursor(l.valueX, l.valueY);
    display.print(value);

    display.setTextSize(TEMP_UNIT_SIZE);
    display.setCursor(l.unitX, l.valueY);
    display.cp437(true);
    display.print(DEGREE);
    display.print('C');
}

void none() {}
}  // namespace

const Page PAGE_TEMP = {"TEMP", draw, none};
