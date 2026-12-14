#include <Arduino.h>
#include <math.h>

//(for test purpose)
#define LOOPBACK_TEST 1
//Receiver inputs
const uint8_t PIN_THROTTLE = D2;
const uint8_t PIN_STEERING = D3;

//ESC ouputs(what we send to the ESC)
const uint8_t PIN_ESC_left = D8;
const uint8_t PIN_ESC_right = D9;


// Fake receiver outputs, only used when LOOPBACK_TEST is 1
// (for test purpose )
const uint8_t PIN_TEST_THROTTLE = D5;
const uint8_t PIN_TEST_STEERING = D6;

// Pulse measuring 
const uint32_t PULSE_MIN_US      = 800;      // shorter pulses are treated as noise
const uint32_t PULSE_MAX_US      = 2200;     // longer pulses are treated as noise
const uint32_t SIGNAL_TIMEOUT_US = 100000;   // no good pulse for 100 ms = signal lost
const float    PULSE_CENTRE_US   = 1500.0f;
const float    PULSE_HALF_RANGE  = 500.0f;   // 1000..2000 us maps to -1..+1
const float    DEADBAND_US       = 25.0f;    // ignore tiny stick movement around the centre

// --- Mixer ---
const float STEER_GAIN = 0.6f;   // how strongly steering changes the thrusters (0..1)
// can be adjusted in the future 

// --- ESC output ---
const uint32_t PWM_FREQ_HZ    = 50;                        // ESCs expect 50 pulses per second
const uint8_t  PWM_BITS       = 14;                        // timer resolution: 16384 steps per period
const float    PWM_PERIOD_US  = 1000000.0f / PWM_FREQ_HZ;  // 20000 us
const float    ESC_NEUTRAL_US = 1500.0f;                   // stop
const float    ESC_RANGE_US   = 400.0f;                    // full speed = 1500 +/- 400 us (start gentle)
const bool     INVERT_LEFT    = false;                     // set true if the left thruster spins the wrong way
const bool     INVERT_RIGHT   = false;

// --- Safety and timing ---
const uint32_t LOOP_MS         = 10;     // control loop runs every 10 ms (100 times a second)
const float    ARM_BAND        = 0.05f;  // sticks must be this close to centre before we arm
const uint32_t ARM_AFTER_OK_MS = 500;    // the signal must be good this long before we arm


// --- Ultrasonic sensor ---

const uint8_t PIN_TRIG_RX = D10;
const uint8_t PIN_ECHO_TX = D11;

const uint32_t ECHO_TIMEOUT_US = 30000;   // give up after 30 ms (about 5 m)
const float    MIN_CM          = 20.0f;   // below this the sensor is unreliable
const float    MAX_CM          = 450.0f;  // above this, treat as "nothing there"
const uint32_t PERIOD_MS       = 1000;     // one measurement every 100 ms

const float    SaafetyDistance = 70.0f; // minimum distance to avoid obstacles
extern int Stopboat; // stop the boat when an obstacle is detected
    