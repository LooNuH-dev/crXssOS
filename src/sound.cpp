#include "sound.h"

#include <Arduino.h>

#include "pins.h"

void soundGreeting() {
    static const struct {
        unsigned int hz, ms;
    } notes[] = {{784, 110}, {988, 110}, {1175, 110}, {1568, 200}};
    for (const auto& note : notes) {
        tone(PIN_BUZZER, note.hz, note.ms);
        delay(note.ms);
    }
}

void soundEvent(Event e) {
    switch (e) {
        case Event::Back:
            tone(PIN_BUZZER, 880, 40);
            break;
        case Event::Forward:
            tone(PIN_BUZZER, 1320, 40);
            break;
        case Event::Action:
            tone(PIN_BUZZER, 1760, 120);
            break;
        case Event::None:
            break;
    }
}
