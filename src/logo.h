#pragma once

constexpr int LOGO_WIDTH = 82;
// The circle reaches this far above (and below) the letters.
constexpr int LOGO_ABOVE = 5;
constexpr int LOGO_HEIGHT = 24;

// "crXssOS" with a circle around the X. x is the left edge of the logo, y the
// top of the letters; it covers LOGO_WIDTH x LOGO_HEIGHT pixels from
// (x, y - LOGO_ABOVE).
void drawLogo(int x, int y);
