#include "pages.h"
#include "sound.h"
#include "ui.h"

namespace {
const char* const NAMES[] = {"OFF", "LOW", "MEDIUM", "LOUD"};  // by Volume

void draw() {
    // A 7 px label, a 7 px gap and a 21 px value, centred above the bottom bar.
    constexpr int TOP = (BOTTOM_BAR_Y - 35) / 2;
    display.setTextColor(SSD1306_WHITE);
    printCentred("VOLUME", TOP, 1);
    printCentred(NAMES[static_cast<int>(soundVolume())], TOP + 14, 3);
}
}  // namespace

const Page PAGE_SETTINGS = {"SETTINGS", draw, soundNextVolume};
