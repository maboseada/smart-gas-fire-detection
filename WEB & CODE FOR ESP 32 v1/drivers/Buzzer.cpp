#include "Buzzer.h"

Buzzer::Buzzer(uint8_t buzzerPin) : pin(buzzerPin), isOn(false) {}

void Buzzer::init() {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
}

void Buzzer::setState(bool state) {
    isOn = state;
    digitalWrite(pin, isOn ? HIGH : LOW);
}

void Buzzer::write(bool state) {
    setState(state);
}

bool Buzzer::getState() {
    return isOn;
}
