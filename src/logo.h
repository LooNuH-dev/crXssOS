#pragma once

constexpr int LOGO_WIDTH = 86;
// The large X reaches this far above and below the top of the other letters.
constexpr int LOGO_ABOVE = 10;
constexpr int LOGO_HEIGHT = 35;

// "crXssOS" with a large X and an O on top of it. x is the left edge of the
// logo, y the top of the small letters; it covers LOGO_WIDTH x LOGO_HEIGHT
// pixels from (x, y - LOGO_ABOVE).
void drawLogo(int x, int y);
