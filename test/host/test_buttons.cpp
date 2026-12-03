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
    void run(bool back, bool fwd, bool action, uint32_t ms) {
        for (uint32_t i = 0; i < ms; ++i, ++now) {
            Event e = buttons.update(back, fwd, action, now);
            if (e != Event::None) {
                events.push_back(e);
                times.push_back(now);
            }
        }
    }
    void idle() { run(false, false, false, 200); }
};

static void single_press() {
    const Event expected[] = {Event::Back, Event::Forward, Event::Action};
    for (int b = 0; b < 3; ++b) {
        Sim s;
        s.run(b == 0, b == 1, b == 2, 100);
        assert(s.events.empty());  // nothing before release
        s.idle();
        assert(s.events == Events{expected[b]});
    }
}

static void long_hold() {
    Sim s;
    s.run(false, false, true, 3000);
    assert(s.events.empty());
    s.idle();
    assert(s.events == Events{Event::Action});
}

static void bounce() {
    Sim s;
    for (int i = 0; i < 5; ++i) s.run(i % 2 == 0, false, false, 3);
    s.run(true, false, false, 100);
    for (int i = 0; i < 5; ++i) s.run(i % 2 != 0, false, false, 3);
    s.idle();
    assert(s.events == Events{Event::Back});
}

static void glitch() {
    Sim s;
    s.run(false, false, true, 10);  // shorter than the debounce time
    s.idle();
    assert(s.events.empty());
}

static void sequence() {
    Sim s;
    s.run(true, false, false, 100);
    s.idle();
    s.run(false, false, true, 100);
    s.idle();
    s.run(false, true, false, 100);
    s.idle();
    assert((s.events == Events{Event::Back, Event::Action, Event::Forward}));
}

static void overlapping() {
    Sim s;
    s.run(true, false, false, 100);
    s.run(true, true, false, 1000);
    s.run(false, true, false, 100);
    assert(s.events == Events{Event::Back});
    s.idle();
    assert((s.events == Events{Event::Back, Event::Forward}));
}

static void simultaneous_release() {
    Sim s;
    s.run(true, true, true, 100);
    s.idle();
    assert((s.events == Events{Event::Back, Event::Forward, Event::Action}));
    assert(s.times[2] - s.times[0] == 2);  // one per call, none lost
}

static void wrap() {
    Sim s;
    s.now = 0xFFFFFFF0u;
    s.run(false, false, true, 100);
    const uint32_t released = s.now;
    s.idle();
    assert(s.events == Events{Event::Action});
    const uint32_t delay = s.times[0] - released;
    assert(delay >= 25 && delay <= 30);

    Sim t;  // the release itself straddles the wrap
    t.now = 0xFFFFFF90u;
    t.run(true, false, false, 100);
    t.idle();
    assert(t.events == Events{Event::Back});
}

int main() {
    void (*tests[])() = {single_press, long_hold, bounce, glitch, sequence,
                         overlapping, simultaneous_release, wrap};
    int n = 0;
    for (auto t : tests) {
        t();
        ++n;
    }
    std::printf("test_buttons: %d tests passed\n", n);
}
