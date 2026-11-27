#include "sensor.h"

#include <Adafruit_BMP280.h>
#include <Arduino.h>
#include <Wire.h>
#include <math.h>

namespace {
// Added to every reading; trim against a reference thermometer.
constexpr float TEMP_OFFSET_C = 0.0f;
constexpr uint8_t ADDRESSES[] = {0x76, 0x77};
// Below the 1000 ms page redraw, so every periodic redraw gets a fresh reading.
constexpr uint32_t READ_INTERVAL_MS = 900;
constexpr uint32_t MEASURE_TIMEOUT_MS = 100;
constexpr uint8_t STATUS_MEASURING = 0x08;

Adafruit_BMP280 bmp(&Wire);
uint8_t address = 0;  // 0 = not ready
float cached = NAN;
uint32_t lastReadMs = 0;
bool haveRead = false;

bool answers(uint8_t addr) {
    Wire.beginTransmission(addr);
    return Wire.endTransmission() == 0;
}

// One forced conversion. The library's takeForcedMeasurement() has no timeout:
// a failed I2C read ends its loop, but it hangs while reads succeed with the
// measuring bit set. So the wait is done here instead: in forced mode,
// setSampling() itself starts a conversion.
float measure() {
    bmp.setSampling(Adafruit_BMP280::MODE_FORCED, Adafruit_BMP280::SAMPLING_X2,
                    Adafruit_BMP280::SAMPLING_X1, Adafruit_BMP280::FILTER_OFF);
    const uint32_t start = millis();
    delay(10);  // longer than a conversion at this oversampling
    uint8_t status;
    while ((status = bmp.getStatus()) & STATUS_MEASURING) {
        if (millis() - start >= MEASURE_TIMEOUT_MS) return NAN;
        delay(1);
    }
    // The library reports no read errors: a failed read returns the register
    // address it sent.
    if (status == BMP280_REGISTER_STATUS) return NAN;
    // The registers hold still after a forced conversion, so two good reads are
    // identical; a single read that failed on the bus does not match.
    const float c = bmp.readTemperature();
    if (bmp.readTemperature() != c) return NAN;
    return c + TEMP_OFFSET_C;
}

float readNow() {
    if (address && !answers(address)) address = 0;
    if (!address) sensorBegin();  // also picks up a re-plugged sensor
    if (!address) return NAN;

    const float c = measure();
    if (!answers(address)) {  // lost during the read: the value is garbage
        address = 0;
        return NAN;
    }
    return c;
}
}  // namespace

void sensorBegin() {
    address = 0;
    for (uint8_t addr : ADDRESSES) {
        if (answers(addr) && bmp.begin(addr)) {
            address = addr;
            return;
        }
    }
}

float sensorReadC() {
    if (!haveRead || millis() - lastReadMs >= READ_INTERVAL_MS) {
        lastReadMs = millis();  // before the read, which takes about 10 ms
        cached = readNow();
        haveRead = true;
    }
    return cached;
}
