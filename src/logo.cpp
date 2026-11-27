#include "logo.h"

#include "ui.h"

namespace {
// A 2 px ring, LOGO_HEIGHT across, around a centre that falls between pixels
// (cx2 and cy2 are twice its coordinates), which the circle calls of
// Adafruit_GFX cannot do. A pixel is lit when its distance from the centre is
// over 10.1 and at most 12.1 px; the limits below are those, doubled and squared.
void drawRing(int left, int top, int cx2, int cy2) {
    constexpr int INNER = 408;
    constexpr int OUTER = 585;
    for (int y = top; y < top + LOGO_HEIGHT; ++y) {
        for (int x = left; x < left + LOGO_HEIGHT; ++x) {
            const int dx = 2 * x - cx2;
            const int dy = 2 * y - cy2;
            const int d = dx * dx + dy * dy;
            if (d > INNER && d <= OUTER) display.drawPixel(x, y, SSD1306_WHITE);
        }
    }
}
}  // namespace

void drawLogo(int x, int y) {
    // Built-in font at size 2: 12 px per character, letters 10 x 14. The circle
    // is centred on the X and spans from the middle of "r" to the middle of the
    // first "s", two characters apart: 24 px.
    constexpr int CIRCLE_LEFT = 17;

    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);  // one colour = transparent background
    display.setCursor(x, y);
    display.print("crXssOS");

    drawRing(x + CIRCLE_LEFT, y - LOGO_ABOVE, 2 * x + 57, 2 * y + 13);
}
