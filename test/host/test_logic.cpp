#include <cassert>
#include <cmath>
#include <cstdio>

#include "logic.h"

static void fahrenheit() {
    assert(toFahrenheit(0) == 32);
    assert(toFahrenheit(100) == 212);
}

static void valid_temp() {
    assert(!validTemp(NAN));
    assert(!validTemp(-41));
    assert(!validTemp(86));
    assert(validTemp(23));
    assert(validTemp(-40) && validTemp(85));
}

static void bar_fill() {
    assert(barFill(-5, 100) == 0);
    assert(barFill(20, 100) == 50);
    assert(barFill(55, 100) == 100);
    assert(barFill(NAN, 100) == 0);
}

static void step_page() {
    assert(stepPage(0, -1, 2) == 1);
    assert(stepPage(1, 1, 2) == 0);
}

int main() {
    void (*tests[])() = {fahrenheit, valid_temp, bar_fill, step_page};
    int n = 0;
    for (auto t : tests) {
        t();
        ++n;
    }
    std::printf("test_logic: %d tests passed\n", n);
}
