#include "splash.h"

#include <Arduino.h>

#include "sound.h"
#include "teto.h"
#include "ui.h"

namespace {
constexpr int NAME_X = 42;
constexpr int NAME_Y = 24;     // top of the size 2 letters, which are 14 px tall
constexpr int CHAR_WIDTH = 12;  // built-in font at size 2

constexpr int X_LEFT = NAME_X + 2 * CHAR_WIDTH;  // after "cr"
constexpr int X_TOP = 21;                        // centred on the other letters
constexpr int X_WIDTH = 15;
constexpr int X_HEIGHT = 21;
constexpr int X_STROKE = 3;

// "crXssOS" with a large X and a small O on top of it. The X is drawn here: the
// built-in font's X has short arms and reads as an H once an O covers it.
void drawName() {
    // The blank column after the last S crosses the edge; wrapping would move
    // the whole letter to the next line.
    display.setTextWrap(false);
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);  // one colour = transparent background
    display.setCursor(NAME_X, NAME_Y);
    display.print("cr");
    display.setCursor(X_LEFT + X_WIDTH + 1, NAME_Y);
    display.print("ssOS");  // ends at the right edge of the screen

    for (int i = 0; i < X_STROKE; ++i) {
        const int left = X_LEFT + i;
        const int right = X_LEFT + X_WIDTH - X_STROKE + i;
        display.drawLine(left, X_TOP, right, X_TOP + X_HEIGHT - 1, SSD1306_WHITE);
        display.drawLine(right, X_TOP, left, X_TOP + X_HEIGHT - 1, SSD1306_WHITE);
    }

    // The 5x7 O in the middle of the X, with a 1 px black outline around it.
    const int oX = X_LEFT + X_WIDTH / 2 - 2;
    const int oY = X_TOP + X_HEIGHT / 2 - 3;
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            display.drawChar(oX + dx, oY + dy, 'O', SSD1306_BLACK, SSD1306_BLACK, 1);
        }
    }
    display.drawChar(oX, oY, 'O', SSD1306_WHITE, SSD1306_WHITE, 1);
}
}  // namespace

void showSplash(void (*init)()) {
    constexpr uint32_t SPLASH_MS = 2000;

    display.clearDisplay();
    display.drawBitmap(0, (display.height() - TETO_HEIGHT) / 2, TETO_BITMAP,
                       TETO_WIDTH, TETO_HEIGHT, SSD1306_WHITE);
    drawName();
    display.display();

    const uint32_t shown = millis();
    init();
    soundGreeting();
    while (millis() - shown < SPLASH_MS) delay(1);
}
