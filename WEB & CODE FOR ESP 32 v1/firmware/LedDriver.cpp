#include "LedDriver.h"

LedDriver::LedDriver(uint8_t pin) : _pin(pin), _state(false) {}

void LedDriver::init() {
    pinMode(_pin, OUTPUT);
    turnOff();
}

void LedDriver::turnOn() {
    _state = true;
    digitalWrite(_pin, HIGH);
}

void LedDriver::turnOff() {
    _state = false;
    digitalWrite(_pin, LOW);
}

void LedDriver::toggle() {
    _state = !_state;
    digitalWrite(_pin, _state ? HIGH : LOW);
}
