#include "buttons.h"

namespace {
constexpr uint32_t DEBOUNCE_MS = 25;
}  // namespace

// Times are compared by unsigned subtraction, so a millis() wrap is harmless.
void Buttons::Debounced::update(bool level, uint32_t nowMs) {
    if (level != raw) {
        raw = level;
        rawSince = nowMs;
    } else if (nowMs - rawSince >= DEBOUNCE_MS) {
        if (down && !raw) released = true;
        down = raw;
    }
}

Event Buttons::update(bool back, bool fwd, bool action, uint32_t nowMs) {
    const bool levels[] = {back, fwd, action};
    for (int i = 0; i < 3; ++i) buttons_[i].update(levels[i], nowMs);

    constexpr Event EVENTS[] = {Event::Back, Event::Forward, Event::Action};
    for (int i = 0; i < 3; ++i) {
        if (buttons_[i].released) {
            buttons_[i].released = false;
            return EVENTS[i];
        }
    }
    return Event::None;
}
