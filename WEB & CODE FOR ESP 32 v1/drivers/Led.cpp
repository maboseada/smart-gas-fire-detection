#include "Led.h"

Led::Led(uint8_t ledPin) : pin(ledPin), isOn(false) {}

void Led::init() {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
}

void Led::setState(bool state) {
    isOn = state;
    digitalWrite(pin, isOn ? HIGH : LOW);
}

void Led::write(bool state) {
    setState(state);
}

bool Led::getState() {
    return isOn;
}
