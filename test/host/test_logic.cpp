#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <initializer_list>

#include "logic.h"

static void valid_temp() {
    assert(!validTemp(NAN));
    assert(!validTemp(-41));
    assert(!validTemp(86));
    assert(validTemp(23));
    assert(validTemp(-40) && validTemp(85));
}

// Every value the page can show, in 0.1 °C steps, plus "-0.0".
static void temp_layout_fits_and_centres() {
    for (int tenths = -401; tenths <= 850; ++tenths) {
        char value[12];
        std::snprintf(value, sizeof value, "%.1f",
                      tenths == -401 ? -0.04 : tenths / 10.0);
        const int chars = static_cast<int>(std::strlen(value));
        const TempLayout l = tempLayout(chars, 128, 52);
        assert(l.size == (chars <= 4 ? 4 : 3));
        // icon, value and unit follow each other without overlapping
        assert(l.iconX >= 0);
        assert(l.valueX >= l.iconX + THERMOMETER_WIDTH + 1);
        assert(l.unitX >= l.valueX + textWidth(chars, l.size) + 1);
        const int right = l.unitX + textWidth(2, TEMP_UNIT_SIZE);
        assert(right <= 128);
        const int margins = l.iconX - (128 - right);
        assert(margins >= -1 && margins <= 1);
        const int below = 52 - (l.valueY + 7 * l.size);
        assert(below - l.valueY >= 0 && below - l.valueY <= 1);
        const int iconBelow = 52 - (l.iconY + l.iconHeight);
        assert(l.iconY >= 0);
        assert(iconBelow - l.iconY >= 0 && iconBelow - l.iconY <= 1);
    }
}

static void text_width() {
    assert(textWidth(1, 1) == 5);
    assert(textWidth(9, 2) == 106);
}

static void volume_cycles() {
    assert(nextVolume(Volume::Off) == Volume::Low);
    assert(nextVolume(Volume::Low) == Volume::Medium);
    assert(nextVolume(Volume::Medium) == Volume::Loud);
    assert(nextVolume(Volume::Loud) == Volume::Off);
}

static void stored_volume() {
    assert(volumeFromStored(0) == Volume::Off);
    assert(volumeFromStored(1) == Volume::Low);
    assert(volumeFromStored(2) == Volume::Medium);
    assert(volumeFromStored(3) == Volume::Loud);
    // nothing stored, or garbage
    for (int bad : {-1, 4, 255, 1000}) {
        assert(volumeFromStored(bad) == Volume::Loud);
    }
}

static void step_page() {
    assert(stepPage(0, -1, 2) == 1);
    assert(stepPage(1, 1, 2) == 0);
}

int main() {
    void (*tests[])() = {valid_temp, text_width,
                         temp_layout_fits_and_centres, volume_cycles,
                         stored_volume, step_page};
    int n = 0;
    for (auto t : tests) {
        t();
        ++n;
    }
    std::printf("test_logic: %d tests passed\n", n);
}
