#include <Arduino.h>

#include "config.h"

#include "esc_output.h"


void writePulseUs(uint8_t which, float us) {      // which: 0 = left, 1 = right
  uint32_t duty = (uint32_t)(us * (float)(1UL << PWM_BITS) / PWM_PERIOD_US);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(which == 0 ? PIN_ESC_left : PIN_ESC_right, duty);
#else
  ledcWrite(which, duty);                          // old API uses channel numbers 0 and 1
#endif
}

void escStop() {
  writePulseUs(0, ESC_NEUTRAL_US);
  writePulseUs(1, ESC_NEUTRAL_US);
}

// Starts the PWM hardware and immediately sends neutral, because ESCs
// only arm when they see 1500 us right after power-up.

void escBegin() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_ESC_left,  PWM_FREQ_HZ, PWM_BITS);
  ledcAttach(PIN_ESC_right, PWM_FREQ_HZ, PWM_BITS);
#else
  ledcSetup(0, PWM_FREQ_HZ, PWM_BITS);
  ledcSetup(1, PWM_FREQ_HZ, PWM_BITS);
  ledcAttachPin(PIN_ESC_LEFT,  0);
  ledcAttachPin(PIN_ESC_RIGHT, 1);
#endif
  escStop();
}

void escWrite(float left, float right) {
  if (INVERT_LEFT)  left  = -left;
  if (INVERT_RIGHT) right = -right;
  left  = constrain(left,  -1.0f, 1.0f);
  right = constrain(right, -1.0f, 1.0f);
  writePulseUs(0, ESC_NEUTRAL_US + left  * ESC_RANGE_US);
  writePulseUs(1, ESC_NEUTRAL_US + right * ESC_RANGE_US);
}