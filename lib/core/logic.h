#pragma once

// True for a reading the BMP280 can really report (-40..85 °C); false for NaN.
bool validTemp(float c);
// Next page index, wrapping around; delta is -1 or 1.
int stepPage(int page, int delta, int count);
