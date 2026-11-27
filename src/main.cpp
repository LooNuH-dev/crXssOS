#include <Arduino.h>

#include "splash.h"
#include "ui.h"

void setup() {
    if (uiBegin()) showSplash([] {});
}

void loop() {}
