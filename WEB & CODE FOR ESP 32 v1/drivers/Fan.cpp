#include "Fan.h"

Fan::Fan(uint8_t pwmPin, uint8_t channel) 
    : pin(pwmPin), pwmChannel(channel), pwmFreq(5000), pwmResolution(8), isOn(false), currentSpeed(0) {}

void Fan::init() {
    // Standard ESP32 ledc configuration (Arduino core v2.x)
    ledcSetup(pwmChannel, pwmFreq, pwmResolution);
    ledcAttachPin(pin, pwmChannel);
    ledcWrite(pwmChannel, 0);
}

void Fan::setSpeed(uint8_t speed) {
    currentSpeed = speed;
    if (isOn) {
        ledcWrite(pwmChannel, currentSpeed);
    }
}

void Fan::setState(bool state) {
    isOn = state;
    if (isOn) {
        ledcWrite(pwmChannel, currentSpeed);
    } else {
        ledcWrite(pwmChannel, 0);
    }
}

bool Fan::getState() {
    return isOn;
}

uint8_t Fan::getSpeed() {
    return currentSpeed;
}
