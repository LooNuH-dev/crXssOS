#include <cassert>
#include <cstdio>

#include "melody.h"

static const Note BEEP[] = {{880, 40}};
static const Note DOUBLE[] = {{330, 70}, {0, 60}, {330, 70}};

static void idle_is_silent() {
    Melody m;
    assert(m.update(0) == 0 && !m.playing());
    assert(m.update(123456) == 0 && !m.playing());
}

static void beep_stops_on_time() {
    Melody m;
    m.play(BEEP, 1000);
    assert(m.playing());
    assert(m.update(1000) == 880);
    assert(m.update(1039) == 880);
    assert(m.update(1040) == 0 && !m.playing());
    assert(m.update(5000) == 0);
}

static void notes_follow_in_order() {
    Melody m;
    m.play(DOUBLE, 0);
    for (uint32_t t = 0; t < 250; ++t) {
        const uint16_t hz = m.update(t);
        const bool beeping = t < 70 || (t >= 130 && t < 200);
        assert(hz == (beeping ? 330 : 0));
        assert(m.playing() == (t < 200));
    }
}

// A stalled loop delays the melody; it never skips the gap or the second beep.
static void late_update_skips_nothing() {
    Melody m;
    m.play(DOUBLE, 0);
    assert(m.update(500) == 0 && m.playing());  // the gap
    assert(m.update(559) == 0);
    assert(m.update(560) == 330);
    assert(m.update(630) == 0 && !m.playing());
}

static void new_melody_cuts_the_old_one() {
    Melody m;
    m.play(DOUBLE, 0);
    m.update(100);
    m.play(BEEP, 101);
    assert(m.update(101) == 880);
    assert(m.update(141) == 0 && !m.playing());
}

static void millis_wrap() {
    Melody m;
    const uint32_t start = 0xFFFFFFF0u;
    m.play(BEEP, start);
    for (uint32_t i = 0; i < 40; ++i) assert(m.update(start + i) == 880);
    assert(m.update(start + 40) == 0);
}

int main() {
    void (*tests[])() = {idle_is_silent,
                         beep_stops_on_time,
                         notes_follow_in_order,
                         late_update_skips_nothing,
                         new_melody_cuts_the_old_one,
                         millis_wrap};
    int n = 0;
    for (auto t : tests) {
        t();
        ++n;
    }
    std::printf("test_melody: %d tests passed\n", n);
}
