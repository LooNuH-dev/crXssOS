#include <cassert>
#include <cstdio>
#include <vector>

#include "buttons.h"

using Events = std::vector<Event>;

struct Sim {
    Buttons buttons;
    uint32_t now = 0;
    Events events;
    std::vector<uint32_t> times;

    // Holds the given raw levels for ms milliseconds, one update per ms.
    void run(bool back, bool fwd, uint32_t ms) {
        for (uint32_t i = 0; i < ms; ++i, ++now) {
            Event e = buttons.update(back, fwd, now);
            if (e != Event::None) {
                events.push_back(e);
                times.push_back(now);
            }
        }
    }
    void idle() { run(false, false, 200); }
};

static void single_press() {
    for (bool forward : {false, true}) {
        Sim s;
        s.run(!forward, forward, 100);
        assert(s.events.empty());
        s.idle();
        assert(s.events == Events{forward ? Event::Forward : Event::Back});
    }
}

static void chord_staggered() {
    Sim s;
    s.run(true, false, 40);
    s.run(true, true, 760);
    s.run(false, true, 60);
    s.idle();
    assert(s.events == Events{Event::Action});
}

static void chord_long() {
    Sim s;
    s.run(true, true, 3000);
    s.idle();
    assert(s.events == Events{Event::Action});
}

static void chord_too_short() {
    Sim s;
    s.run(true, true, 300);
    s.idle();
    assert(s.events.empty());
}

static void bounce() {
    Sim s;
    for (int i = 0; i < 5; ++i) s.run(i % 2 == 0, false, 3);
    s.run(true, false, 100);
    for (int i = 0; i < 5; ++i) s.run(i % 2 != 0, false, 3);
    s.idle();
    assert(s.events == Events{Event::Back});
}

static void chord_fires_while_held() {
    Sim s;
    s.run(true, true, 700);
    assert(s.events == Events{Event::Action});
    assert(s.times[0] >= 600 && s.times[0] <= 650);
}

static void chord_interrupted() {
    Sim s;
    s.run(true, true, 400);
    s.run(true, false, 100);
    s.run(true, true, 400);
    s.idle();
    assert(s.events.empty());
}

static void two_presses() {
    Sim s;
    s.run(true, false, 100);
    s.run(false, false, 100);
    s.run(false, true, 100);
    s.idle();
    assert((s.events == Events{Event::Back, Event::Forward}));
}

static void wrap() {
    Sim s;
    s.now = 0xFFFFFF00u;
    const uint32_t start = s.now;
    s.run(true, true, 800);
    s.idle();
    assert(s.events == Events{Event::Action});
    const uint32_t held = s.times[0] - start;
    assert(held >= 600 && held <= 650);
}

int main() {
    void (*tests[])() = {single_press, chord_staggered, chord_long,
                         chord_too_short, bounce, chord_fires_while_held,
                         chord_interrupted, two_presses, wrap};
    int n = 0;
    for (auto t : tests) {
        t();
        ++n;
    }
    std::printf("test_buttons: %d tests passed\n", n);
}
