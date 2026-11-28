#pragma once
#include <stdint.h>

enum class Volume : uint8_t { Off, Low, Medium, Loud };

// OFF -> LOW -> MEDIUM -> LOUD -> OFF.
Volume nextVolume(Volume v);
// The saved number as a volume; Loud if it is missing or out of range.
Volume volumeFromStored(int stored);

// True for a reading the BMP280 can really report (-40..85 °C); false for NaN.
bool validTemp(float c);
// Ink width of text in the 6x8 console font: no trailing column.
int textWidth(int chars, int size);

constexpr int THERMOMETER_WIDTH = 9;
constexpr int TEMP_UNIT_SIZE = 2;  // text size of "°C"

// Thermometer, value and "°C" in one row, centred in a width x height area.
struct TempLayout {
    int size;  // text size of the value: 4 where the row fits, else 3
    int iconX, iconY, iconHeight;
    int valueX, valueY;
    int unitX;  // "°C" shares the value's top
};
// chars is the length of the printed value.
TempLayout tempLayout(int chars, int width, int height);

// Next page index, wrapping around; delta is -1 or 1.
int stepPage(int page, int delta, int count);
