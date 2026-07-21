#include "FanDriver.h"
#include <Arduino.h>

FanDriver::FanDriver(uint8_t pin, uint8_t channel, double freq, uint8_t resolution)
    : _pin(pin), _channel(channel), _freq(freq), _resolution(resolution), _currentSpeed(0) {}

void FanDriver::init() {
    // ESP32 Core 3.x API
    ledcAttachChannel(_pin, _freq, _resolution, _channel);
    turnOff();
}

void FanDriver::setSpeed(uint8_t speed) {
    if (speed > 100) speed = 100;
    _currentSpeed = speed;

    // Map 0-100% to PWM duty cycle
    uint32_t duty = map(speed, 0, 100, 0, (1 << _resolution) - 1);

    // Core 3.x: write using pin (not channel)
    ledcWrite(_pin, duty);
}

void FanDriver::turnOn() {
    setSpeed(100);
}

void FanDriver::turnOff() {
    setSpeed(0);
}

uint8_t FanDriver::getSpeed() {
    return _currentSpeed;
}