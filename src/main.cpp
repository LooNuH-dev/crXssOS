#include <Arduino.h>
#include <Wire.h>

#include "buttons.h"
#include "logic.h"
#include "pages.h"
#include "pins.h"
#include "sensor.h"
#include "sound.h"
#include "splash.h"
#include "ui.h"

namespace {
const Page* const PAGES[] = {&PAGE_TEMP, &PAGE_SETTINGS, &PAGE_ABOUT};
constexpr int PAGE_COUNT = sizeof PAGES / sizeof PAGES[0];
constexpr uint32_t REDRAW_MS = 1000;

Buttons buttons;
bool haveDisplay = false;
int page = 0;
uint32_t lastDrawMs = 0;

void redraw() {
    lastDrawMs = millis();
    if (!haveDisplay) return;
    display.clearDisplay();
    PAGES[page]->draw();
    drawBottomBar(PAGES[page]->title, page, PAGE_COUNT);
    display.display();
}
}  // namespace

void setup() {
    Serial.begin(115200);
    pinMode(PIN_BTN_BACK, INPUT_PULLUP);
    pinMode(PIN_BTN_FWD, INPUT_PULLUP);
    pinMode(PIN_BTN_ACTION, INPUT_PULLUP);
    soundBegin();  // before the greeting, which follows the saved volume

    haveDisplay = uiBegin();
    if (!haveDisplay) Serial.println("display driver failed to start");
    Wire.beginTransmission(OLED_ADDRESS);
    if (Wire.endTransmission() != 0) Serial.println("no OLED at 0x3C");

    if (haveDisplay) {
        showSplash(sensorBegin);
    } else {
        sensorBegin();
        soundGreeting();
    }
    redraw();
}

void loop() {
    const Event event = buttons.update(digitalRead(PIN_BTN_BACK) == LOW,
                                       digitalRead(PIN_BTN_FWD) == LOW,
                                       digitalRead(PIN_BTN_ACTION) == LOW, millis());
    if (event == Event::Action && !PAGES[page]->action) {
        soundNoAction();
    } else if (event != Event::None) {
        if (event == Event::Action) {
            PAGES[page]->action();
        } else {
            page = stepPage(page, event == Event::Back ? -1 : 1, PAGE_COUNT);
        }
        // The redraw stalls the loop for a while, so the beep starts after it.
        redraw();
        soundEvent(event);
    } else if (!soundPlaying() && millis() - lastDrawMs >= REDRAW_MS) {
        redraw();  // put off while sounding, so beeps stop on time
    }
    soundUpdate();
    delay(1);
}
