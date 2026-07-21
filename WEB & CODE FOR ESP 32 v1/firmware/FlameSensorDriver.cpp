#include "FlameSensorDriver.h"

FlameSensorDriver::FlameSensorDriver(uint8_t pin) : _pin(pin) {}

void FlameSensorDriver::init() {
    pinMode(_pin, INPUT);
}

bool FlameSensorDriver::isFireDetected() {
    // Usually, digital flame sensors return LOW when fire is detected (active low)
    return digitalRead(_pin) == HIGH; 
}
