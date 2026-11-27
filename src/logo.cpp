#include "logo.h"

#include "ui.h"

// The X and the O are drawn here: the built-in font's X has short arms and reads
// as an H under an O, and its small O looks like a zero. The X is narrow at
// mid-height, so it can be much taller than the letters beside it.
void drawLogo(int x, int y) {
    constexpr int CHAR_WIDTH = 12;  // built-in font at size 2, letters 14 px tall
    constexpr int X_WIDTH = 25;
    constexpr int X_STROKE = 4;
    constexpr int O_RADIUS = 5;
    constexpr int O_STROKE = 2;

    const int centreX = x + 31;  // between "cr" and "ssOS"
    const int centreY = y + 7;   // middle of the small letters

    // The blank column after the last S may cross the screen edge; wrapping
    // would move the whole letter to the next line.
    display.setTextWrap(false);
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);  // one colour = transparent background
    display.setCursor(x, y);
    display.print("cr");
    display.setCursor(x + 2 * CHAR_WIDTH + 16, y);
    display.print("ssOS");

    const int left = centreX - X_WIDTH / 2;
    const int top = y - LOGO_ABOVE;
    const int bottom = top + LOGO_HEIGHT - 1;
    for (int i = 0; i < X_STROKE; ++i) {
        const int a = left + i;
        const int b = left + X_WIDTH - X_STROKE + i;
        display.drawLine(a, top, b, bottom, SSD1306_WHITE);
        display.drawLine(b, top, a, bottom, SSD1306_WHITE);
    }

    // A round ring with a 1 px black outline that separates it from the X.
    display.fillCircle(centreX, centreY, O_RADIUS + 1, SSD1306_BLACK);
    display.fillCircle(centreX, centreY, O_RADIUS, SSD1306_WHITE);
    display.fillCircle(centreX, centreY, O_RADIUS - O_STROKE, SSD1306_BLACK);
}
