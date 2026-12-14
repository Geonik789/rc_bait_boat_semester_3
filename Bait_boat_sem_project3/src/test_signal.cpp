#include "test_signal.h"
#include "config.h"      // LOOPBACK_TEST, PIN_TEST_THROTTLE, PIN_TEST_STEERING
#include <math.h>

#if LOOPBACK_TEST

namespace {

void sendTestPulse(uint8_t pin, uint16_t widthUs) {
  digitalWrite(pin, HIGH);
  delayMicroseconds(widthUs);
  digitalWrite(pin, LOW);
}

}  // end of private namespace

void testSignalsBegin() {
  pinMode(PIN_TEST_THROTTLE, OUTPUT);
  pinMode(PIN_TEST_STEERING, OUTPUT);
  digitalWrite(PIN_TEST_THROTTLE, LOW);
  digitalWrite(PIN_TEST_STEERING, LOW);
}

void testSignalsUpdate() {
  static uint32_t lastSent = 0;
  if (millis() - lastSent < 20) return;      // one set of pulses every 20 ms
  lastSent = millis();

  float t = millis() / 1000.0f;
  float amplitude = (t < 3.0f) ? 0.0f : 1.0f;
  float throttle  = amplitude * sinf(t * 0.5f);          // slow forward / reverse sweep
  float steering  = amplitude * 0.8f * sinf(t * 1.3f);   // faster left / right sweep

  sendTestPulse(PIN_TEST_THROTTLE, (uint16_t)(1500.0f + 500.0f * throttle));
  sendTestPulse(PIN_TEST_STEERING, (uint16_t)(1500.0f + 500.0f * steering));
}

#else   // LOOPBACK_TEST is 0: the functions exist but do nothing

void testSignalsBegin() {}
void testSignalsUpdate() {}

#endif