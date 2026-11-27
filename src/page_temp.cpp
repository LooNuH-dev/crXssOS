#include <stdio.h>

#include "logic.h"
#include "pages.h"
#include "sensor.h"
#include "ui.h"

namespace {
bool fahrenheit = false;

void drawThermometer() {
    display.drawRoundRect(3, 3, 7, 22, 3, SSD1306_WHITE);
    display.fillCircle(6, 25, 5, SSD1306_WHITE);
    display.fillRect(5, 12, 3, 12, SSD1306_WHITE);  // mercury
}

void draw() {
    constexpr int BAR_Y = 33;
    constexpr int BAR_H = 7;
    constexpr int LABEL_Y = 43;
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
    snprintf(value, sizeof value, "%.1f", fahrenheit ? toFahrenheit(c) : c);
    display.setTextSize(3);  // widest values, -40.0 and 185.0, take 90 px
    display.setCursor(18, 6);
    display.print(value);

    display.setTextSize(1);
    display.cp437(true);
    display.print(DEGREE);
    display.print(fahrenheit ? 'F' : 'C');

    display.drawRect(0, BAR_Y, display.width(), BAR_H, SSD1306_WHITE);
    display.fillRect(2, BAR_Y + 2, barFill(c, display.width() - 4), BAR_H - 4,
                     SSD1306_WHITE);
    display.setCursor(0, LABEL_Y);
    display.print(fahrenheit ? "32" : "0");
    const char* top = fahrenheit ? "104" : "40";
    display.setCursor(display.width() - (fahrenheit ? 18 : 12), LABEL_Y);
    display.print(top);
}

void toggleUnit() { fahrenheit = !fahrenheit; }
}  // namespace

const Page PAGE_TEMP = {"TEMP", draw, toggleUnit};
