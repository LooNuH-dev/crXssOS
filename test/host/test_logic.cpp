#include <cassert>
#include <cmath>
#include <cstdio>

#include "logic.h"

static void valid_temp() {
    assert(!validTemp(NAN));
    assert(!validTemp(-41));
    assert(!validTemp(86));
    assert(validTemp(23));
    assert(validTemp(-40) && validTemp(85));
}

static void step_page() {
    assert(stepPage(0, -1, 2) == 1);
    assert(stepPage(1, 1, 2) == 0);
}

int main() {
    void (*tests[])() = {valid_temp, step_page};
    int n = 0;
    for (auto t : tests) {
        t();
        ++n;
    }
    std::printf("test_logic: %d tests passed\n", n);
}
