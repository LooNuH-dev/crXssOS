#pragma once

// Draws the splash, runs init and the greeting, and returns about 2 s after the
// splash appeared. Needs a successful uiBegin().
void showSplash(void (*init)());
