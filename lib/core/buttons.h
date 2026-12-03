#pragma once
#include <stdint.h>

enum class Event { None, Back, Forward, Action };

// Debounces three raw button levels. Each button yields its own event once, on
// release, whatever the others are doing.
class Buttons {
public:
    // true = pressed. Call about once per millisecond. Returns one event per
    // call; releases that coincide are delivered on the following calls.
    Event update(bool back, bool fwd, bool action, uint32_t nowMs);

private:
    struct Debounced {
        bool raw = false;
        bool down = false;
        bool released = false;  // not yet delivered
        uint32_t rawSince = 0;
        void update(bool level, uint32_t nowMs);
    };

    Debounced buttons_[3];  // back, forward, action: the order of Event
};
