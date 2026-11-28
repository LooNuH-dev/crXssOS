#include "logo.h"
#include "pages.h"
#include "ui.h"

namespace {
void draw() {
    drawLogo((display.width() - LOGO_WIDTH) / 2, 8);
    printCentred("v0.1", 32, 1);
    printCentred("by LooNuH", 42, 1);
}
}  // namespace

const Page PAGE_ABOUT = {"ABOUT", draw, nullptr};
