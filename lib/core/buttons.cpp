#include "buttons.h"

namespace {
constexpr uint32_t DEBOUNCE_MS = 25;
constexpr uint32_t HOLD_MS = 600;
}  // namespace

// Times are compared by unsigned subtraction, so a millis() wrap is harmless.
void Buttons::Debounced::update(bool level, uint32_t nowMs) {
    if (level != raw) {
        raw = level;
        rawSince = nowMs;
    } else if (nowMs - rawSince >= DEBOUNCE_MS) {
        down = raw;
    }
}

Event Buttons::update(bool back, bool fwd, uint32_t nowMs) {
    back_.update(back, nowMs);
    fwd_.update(fwd, nowMs);

    if (!back_.down && !fwd_.down) {
        const Event released = chord_ ? Event::None : single_;
        single_ = Event::None;
        chord_ = bothHeld_ = fired_ = false;
        return released;
    }

    if (single_ == Event::None) {
        single_ = back_.down ? Event::Back : Event::Forward;
    }

    if (!(back_.down && fwd_.down)) {
        bothHeld_ = false;  // the hold timer restarts
        return Event::None;
    }
    chord_ = true;
    if (!bothHeld_) {
        bothHeld_ = true;
        bothSince_ = nowMs;
    }
    if (!fired_ && nowMs - bothSince_ >= HOLD_MS) {
        fired_ = true;
        return Event::Action;
    }
    return Event::None;
}
