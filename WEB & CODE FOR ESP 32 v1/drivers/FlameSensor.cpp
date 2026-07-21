#include "FlameSensor.h"

FlameSensor::FlameSensor(uint8_t digitalPin) : pin(digitalPin) {}

void FlameSensor::init() {
    pinMode(pin, INPUT);
}

bool FlameSensor::read() {
    // Most flame sensors pull the data pin LOW when a flame is detected
    // Returns true if flame is detected, false otherwise
    return digitalRead(pin) == LOW;
}
