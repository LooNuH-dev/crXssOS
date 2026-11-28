#include "sound.h"

#include <Arduino.h>
#include <Preferences.h>

#include "melody.h"
#include "pins.h"

namespace {
constexpr uint8_t CHANNEL = 0;
// A piezo gets quieter as the PWM duty drops from 50 %. Out of 1023, indexed by
// Volume; tune by ear.
constexpr uint16_t DUTY[] = {0, 8, 40, 512};  // off, low, medium, loud
constexpr char NVS_NAMESPACE[] = "crxssos";
constexpr char NVS_VOLUME[] = "volume";

const Note GREETING[] = {{784, 110}, {988, 110}, {1175, 110}, {1568, 200}};
const Note BACK[] = {{880, 40}};
const Note FORWARD[] = {{1320, 40}};
const Note ACTION[] = {{1760, 120}};
const Note NO_ACTION[] = {{330, 70}, {0, 60}, {330, 70}};  // low double beep

Melody melody;
uint16_t sounding = 0;  // Hz on the pin now
Volume volume = Volume::Loud;
Preferences prefs;

void output(uint16_t hz) {
    sounding = hz;
    const uint16_t duty = DUTY[static_cast<int>(volume)];
    if (!hz || !duty) {
        ledcWrite(CHANNEL, 0);  // the pin stays low
        return;
    }
    ledcWriteTone(CHANNEL, hz);  // sets the frequency, at 50 % duty
    ledcWrite(CHANNEL, duty);
}

template <size_t N>
void start(const Note (&notes)[N]) {
    melody.play(notes, millis());
    output(melody.update(millis()));  // even at an unchanged pitch
}
}  // namespace

void soundBegin() {
    ledcSetup(CHANNEL, 1000, 10);  // 10-bit duty, as ledcWriteTone uses
    ledcWrite(CHANNEL, 0);
    ledcAttachPin(PIN_BUZZER, CHANNEL);

    // Stays open. A missing or mistyped value reads as 0xFF, which is out of range.
    if (!prefs.begin(NVS_NAMESPACE)) Serial.println("cannot open settings");
    volume = volumeFromStored(prefs.getUChar(NVS_VOLUME, 0xFF));
}

Volume soundVolume() { return volume; }

void soundNextVolume() {
    volume = nextVolume(volume);
    if (!prefs.putUChar(NVS_VOLUME, static_cast<uint8_t>(volume))) {
        Serial.println("cannot save the volume");
    }
}

void soundUpdate() {
    const uint16_t hz = melody.update(millis());
    if (hz != sounding) output(hz);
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
