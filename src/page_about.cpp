#include <string.h>

#include "logo.h"
#include "pages.h"
#include "ui.h"

namespace {
void printCentred(const char* text, int y) {
    // 6 px per character, and the last one has no trailing space.
    const int width = 6 * static_cast<int>(strlen(text)) - 1;
    display.setCursor((display.width() - width) / 2, y);
    display.print(text);
}

void draw() {
    drawLogo((display.width() - LOGO_WIDTH) / 2, LOGO_ABOVE);
    display.setTextSize(1);
    display.cp437(true);  // 250 is the middle dot in code page 437
    printCentred("v0.1 \xFA by LooNuH", 41);
}

void none() {}
}  // namespace

const Page PAGE_ABOUT = {"ABOUT", draw, none};
