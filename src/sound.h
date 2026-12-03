#pragma once
#include "buttons.h"
#include "logic.h"

// Sets up the buzzer and loads the saved volume. Call before any other sound.
void soundBegin();
Volume soundVolume();
void soundNextVolume();  // steps to the next volume and saves it

void soundGreeting();      // blocks until the melody ends
void soundEvent(Event e);  // does not block
void soundNoAction();      // the action button on a page without an action; does not block
void soundUpdate();        // call about once per millisecond while sounding
bool soundPlaying();
