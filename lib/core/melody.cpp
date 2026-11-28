#include "melody.h"

// One note per call, timed from when it actually started: a late call never
// skips a note. Unsigned subtraction makes a millis() wrap harmless.
uint16_t Melody::update(uint32_t nowMs) {
    if (playing() && nowMs - since_ >= next_->ms) {
        ++next_;
        since_ = nowMs;
    }
    return playing() ? next_->hz : 0;
}
