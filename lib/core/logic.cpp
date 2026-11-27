#include "logic.h"

namespace {
constexpr float SCALE_MAX_C = 40.0f;
}

float toFahrenheit(float c) { return c * 9.0f / 5.0f + 32.0f; }

// Comparisons with NaN are false, so NaN is rejected here and in barFill.
bool validTemp(float c) { return c >= -40.0f && c <= 85.0f; }

int barFill(float c, int width) {
    if (!(c > 0.0f)) return 0;
    if (c >= SCALE_MAX_C) return width;
    return static_cast<int>(c / SCALE_MAX_C * width + 0.5f);
}

int stepPage(int page, int delta, int count) {
    return (page + delta + count) % count;
}
