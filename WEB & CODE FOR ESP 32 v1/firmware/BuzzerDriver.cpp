#include "BuzzerDriver.h"

BuzzerDriver::BuzzerDriver(uint8_t pin) : _pin(pin) {}

void BuzzerDriver::init() {
    pinMode(_pin, OUTPUT);
    turnOff();
}

void BuzzerDriver::turnOn() {
    digitalWrite(_pin, HIGH);
}

void BuzzerDriver::turnOff() {
    digitalWrite(_pin, LOW);
}
