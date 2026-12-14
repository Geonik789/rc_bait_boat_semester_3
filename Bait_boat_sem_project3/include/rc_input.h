
#pragma once          // include this file only once, even if several files include it
#include <Arduino.h>

// Start listening to the receiver pins. Call once in setup().
void rcBegin();

// True if BOTH channels have received a valid pulse in the last 100 ms.
bool rcSignalOk();

// Stick positions as numbers from -1.0 to +1.0 (0.0 = centre or no signal).
float rcThrottle();
float rcSteering();