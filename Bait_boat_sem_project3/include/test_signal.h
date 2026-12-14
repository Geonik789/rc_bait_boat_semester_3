#pragma once
#include <Arduino.h>

// Set up the test pins. Call once in setup().
void testSignalsBegin();

// Send the next fake pulses when they are due. Call on every pass of loop().
void testSignalsUpdate();