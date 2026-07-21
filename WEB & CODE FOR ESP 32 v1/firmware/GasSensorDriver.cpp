#include "GasSensorDriver.h"

GasSensorDriver::GasSensorDriver(uint8_t pin) : _pin(pin), _baseline(0) {}

void GasSensorDriver::init() {
    // Note: for analog GPIO on ESP32 pinMode is not required,
    // but it is harmless and improves code clarity.
    pinMode(_pin, INPUT);

    // Calibrate on startup (runs once — 500 ms blocking is acceptable here)
    calibrate();
}

int GasSensorDriver::readGasLevel() {
    int raw = analogRead(_pin);
    // Subtract the clean-air baseline established during calibration.
    // Clamp to 0 so we never return a negative "gas level".
    int adjusted = raw - _baseline;
    return (adjusted > 0) ? adjusted : 0;
}

void GasSensorDriver::calibrate() {
    // Average 50 readings taken 10 ms apart in clean air to set baseline.
    // Only called once during init() so the blocking delay is acceptable.
    long sum = 0;
    for (int i = 0; i < 50; i++) {
        sum += analogRead(_pin);
        delay(10);
    }
    _baseline = (int)(sum / 50);
    Serial.print("[GasSensor] Baseline calibrated: ");
    Serial.println(_baseline);
}
