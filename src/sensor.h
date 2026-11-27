#pragma once

void sensorBegin();
// Room temperature in °C, or NAN when the sensor is unavailable. Reads the
// hardware at most once per 900 ms, so it may be called on every redraw.
float sensorReadC();
