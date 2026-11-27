#include "logo.h"

#include "ui.h"

void drawLogo(int x, int y) {
    // Built-in font at size 2: 12 px per character, letters 10 x 14. The circle
    // is centred on the X and spans from the middle of "r" to the middle of the
    // first "s", two characters apart: 24 px.
    constexpr int CIRCLE_LEFT = 17;

    // The blank column after the last S may cross the screen edge; wrapping
    // would move the whole letter to the next line.
    display.setTextWrap(false);
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);  // one colour = transparent background
    display.setCursor(x, y);
    display.print("crXssOS");

    // The centre of the X falls between pixels, so drawCircle() cannot be
    // centred on it; a square with fully rounded corners and an even side can.
    display.drawRoundRect(x + CIRCLE_LEFT, y - LOGO_ABOVE, LOGO_HEIGHT,
                          LOGO_HEIGHT, LOGO_HEIGHT / 2, SSD1306_WHITE);
}
