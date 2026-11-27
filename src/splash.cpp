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
    // Centred in the space right of the bitmap, and vertically on the screen.
    drawLogo(TETO_WIDTH + (display.width() - TETO_WIDTH - LOGO_WIDTH) / 2,
             (display.height() - LOGO_HEIGHT) / 2 + LOGO_ABOVE);
    display.display();

    const uint32_t shown = millis();
    init();
    soundGreeting();
    while (millis() - shown < SPLASH_MS) delay(1);
}
