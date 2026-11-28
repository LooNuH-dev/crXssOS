#include "logic.h"

// Comparisons with NaN are false, so NaN is rejected.
bool validTemp(float c) { return c >= -40.0f && c <= 85.0f; }

int stepPage(int page, int delta, int count) {
    return (page + delta + count) % count;
}
