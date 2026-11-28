#include "logic.h"

// Comparisons with NaN are false, so NaN is rejected.
bool validTemp(float c) { return c >= -40.0f && c <= 85.0f; }

int textWidth(int chars, int size) { return (6 * chars - 1) * size; }

TempLayout tempLayout(int chars, int width, int height) {
    constexpr int GAP = 2;
    constexpr int FIXED = THERMOMETER_WIDTH + 2 * GAP;
    const int unit = textWidth(2, TEMP_UNIT_SIZE);
    TempLayout l{};
    l.size = FIXED + textWidth(chars, 4) + unit <= width ? 4 : 3;
    const int value = textWidth(chars, l.size);
    l.iconX = (width - FIXED - value - unit) / 2;
    l.valueX = l.iconX + THERMOMETER_WIDTH + GAP;
    l.unitX = l.valueX + value + GAP;
    l.iconHeight = 8 * l.size;
    l.iconY = (height - l.iconHeight) / 2;
    l.valueY = (height - 7 * l.size) / 2;  // glyphs are 7 rows tall
    return l;
}

Volume nextVolume(Volume v) {
    return static_cast<Volume>((static_cast<int>(v) + 1) % 4);
}

Volume volumeFromStored(int stored) {
    if (stored < 0 || stored > static_cast<int>(Volume::Loud)) {
        return Volume::Loud;
    }
    return static_cast<Volume>(stored);
}

int stepPage(int page, int delta, int count) {
    return (page + delta + count) % count;
}
