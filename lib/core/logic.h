#pragma once

float toFahrenheit(float c);
// True for a reading the BMP280 can really report (-40..85 °C); false for NaN.
bool validTemp(float c);
// Filled pixels of a 0..40 °C bar that is width pixels long.
int barFill(float c, int width);
// Next page index, wrapping around; delta is -1 or 1.
int stepPage(int page, int delta, int count);
