#include "sound.h"

#include <Arduino.h>

#include "melody.h"
#include "pins.h"

namespace {
const Note GREETING[] = {{784, 110}, {988, 110}, {1175, 110}, {1568, 200}};
const Note BACK[] = {{880, 40}};
const Note FORWARD[] = {{1320, 40}};
const Note ACTION[] = {{1760, 120}};
const Note NO_ACTION[] = {{330, 70}, {0, 60}, {330, 70}};  // low double beep

Melody melody;
uint16_t sounding = 0;  // Hz on the pin now

template <size_t N>
void start(const Note (&notes)[N]) {
    melody.play(notes, millis());
    soundUpdate();
}
}  // namespace

void soundUpdate() {
    const uint16_t hz = melody.update(millis());
    if (hz == sounding) return;
    sounding = hz;
    if (hz) {
        tone(PIN_BUZZER, hz);
    } else {
        noTone(PIN_BUZZER);
    }
}

bool soundPlaying() { return melody.playing(); }

void soundGreeting() {
    start(GREETING);
    while (soundPlaying()) {
        delay(1);
        soundUpdate();
    }
}

void soundEvent(Event e) {
    switch (e) {
        case Event::Back:
            start(BACK);
            break;
        case Event::Forward:
            start(FORWARD);
            break;
        case Event::Action:
            start(ACTION);
            break;
        case Event::None:
            break;
    }
}

void soundNoAction() { start(NO_ACTION); }
