#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>

class Buzzer {
private:
    uint8_t pin;
    bool isOn;

public:
    Buzzer(uint8_t buzzerPin);
    void init();
    void setState(bool state);
    void write(bool state); // Alias for setState
    bool getState();
};

#endif
