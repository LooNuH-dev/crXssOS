#include "splash.h"

#include <Arduino.h>

#include "sound.h"
#include "teto.h"
#include "ui.h"

void showSplash(void (*init)()) {
    constexpr uint32_t SPLASH_MS = 2000;
    constexpr int NAME_X = 42;
    constexpr int NAME_Y = 24;
    constexpr int CHAR_WIDTH = 12;  // built-in font at size 2

    display.clearDisplay();
    display.drawBitmap(0, (display.height() - TETO_HEIGHT) / 2, TETO_BITMAP,
                       TETO_WIDTH, TETO_HEIGHT, SSD1306_WHITE);
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);  // one colour = transparent background
    display.setCursor(NAME_X, NAME_Y);
    display.print("crXssOS");
    display.setCursor(NAME_X + 2 * CHAR_WIDTH, NAME_Y);  // over the X
    display.print('O');
    display.display();

    const uint32_t shown = millis();
    init();
    soundGreeting();
    while (millis() - shown < SPLASH_MS) delay(1);
}
