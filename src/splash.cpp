#include "splash.h"

#include <Arduino.h>

#include "logo.h"
#include "sound.h"
#include "teto.h"
#include "ui.h"

void showSplash(void (*init)()) {
    constexpr uint32_t SPLASH_MS = 2000;

    display.clearDisplay();
    display.drawBitmap(0, (display.height() - TETO_HEIGHT) / 2, TETO_BITMAP,
                       TETO_WIDTH, TETO_HEIGHT, SSD1306_WHITE);
    drawLogo(display.width() - LOGO_WIDTH, 24);
    display.display();

    const uint32_t shown = millis();
    init();
    soundGreeting();
    while (millis() - shown < SPLASH_MS) delay(1);
}
