#pragma once
#include "buttons.h"

void soundGreeting();      // blocks until the melody ends
void soundEvent(Event e);  // does not block
void soundNoAction();      // a hold on a page without an action; does not block
void soundUpdate();        // call about once per millisecond while sounding
bool soundPlaying();
