#include "pages.h"
#include "ui.h"

namespace {
void draw() {
    static const char* const LINES[] = {"crXssOS v0.1", "ESP32-WROOM-32",
                                        "by LooNuH", "github.com/",
                                        "LooNuH-dev/crXssOS"};
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    int y = 0;
    for (const char* line : LINES) {
        display.setCursor(0, y);
        display.print(line);
        y += 10;
    }
}

void none() {}
}  // namespace

const Page PAGE_ABOUT = {"ABOUT", draw, none};
