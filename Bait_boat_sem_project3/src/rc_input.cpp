#include "rc_input.h"
#include <math.h>
#include <Arduino.h>
#include "config.h"

namespace {

struct RcChannel {
  uint8_t pin;
  volatile uint32_t riseTimeUs;   // when the current pulse started
  volatile uint32_t widthUs;      // width of the last valid pulse
  volatile uint32_t lastValidUs;  // when that pulse ended
};
// "volatile" tells the compiler that the interrupt can change these at any
// moment, so it must always re-read them from memory.

RcChannel throttleCh = { PIN_THROTTLE, 0, 0, 0 };
RcChannel steeringCh = { PIN_STEERING, 0, 0, 0 };

void IRAM_ATTR onPulseEdge(void* arg) {
  RcChannel* ch = static_cast<RcChannel*>(arg);
  uint32_t now = micros();

  if (digitalRead(ch->pin)) {
    ch->riseTimeUs = now;                    // pulse just started
  } else {
    uint32_t width = now - ch->riseTimeUs;   // pulse just ended
    if (width >= PULSE_MIN_US && width <= PULSE_MAX_US) {
      ch->widthUs = width;
      ch->lastValidUs = now;
    }
  }
}

void rcChannelBegin(RcChannel& ch) {
  pinMode(ch.pin, INPUT_PULLDOWN);   // a disconnected pin reads LOW, not random noise
  attachInterruptArg(digitalPinToInterrupt(ch.pin), onPulseEdge, &ch, CHANGE);
}

// True if this channel has received a valid pulse recently.
bool channelIsFresh(const RcChannel& ch) {
  uint32_t last  = ch.lastValidUs;   // read the timestamp first,
  uint32_t width = ch.widthUs;
  return (width != 0) && ((micros() - last) < SIGNAL_TIMEOUT_US);   // then the clock
}

// Turns a channel into a number from -1.0 to +1.0 (0 = centre or no signal).
float stickValue(const RcChannel& ch) {
  if (!channelIsFresh(ch)) return 0.0f;

  float offset = (float)ch.widthUs - PULSE_CENTRE_US;    // -500 .. +500
  if (fabsf(offset) <= DEADBAND_US) return 0.0f;         // dead-band around the centre

  float value = offset / PULSE_HALF_RANGE;               // -1 .. +1
  return constrain(value, -1.0f, 1.0f);
}


}  // namespace

void rcBegin() {
  rcChannelBegin(throttleCh);
  rcChannelBegin(steeringCh);
}

bool rcSignalOk() {
  return channelIsFresh(throttleCh) && channelIsFresh(steeringCh);
}

float rcThrottle() {
  return stickValue(throttleCh);
}

float rcSteering() {
  return stickValue(steeringCh);
}