#pragma once
#include <stdint.h>

enum class Event { None, Back, Forward, Action };

// Turns two raw button levels into gestures. A gesture lasts until both buttons
// are released: a single press yields Back or Forward on release; once both were
// down it can only yield Action, so a two-button hold never turns a page.
class Buttons {
public:
    // true = pressed. Call about once per millisecond.
    Event update(bool back, bool fwd, uint32_t nowMs);

private:
    struct Debounced {
        bool raw = false;
        bool down = false;
        uint32_t rawSince = 0;
        void update(bool level, uint32_t nowMs);
    };

    Debounced back_, fwd_;
    Event single_ = Event::None;  // button that started the current gesture
    bool chord_ = false;          // both were down during this gesture
    bool bothHeld_ = false;       // both are down right now
    bool fired_ = false;          // Action already sent for this gesture
    uint32_t bothSince_ = 0;
};
