#ifndef BUZZER_DRIVER_H
#define BUZZER_DRIVER_H

#include <Arduino.h>

class BuzzerDriver {
public:
    BuzzerDriver(uint8_t pin);
    void init();
    void turnOn();
    void turnOff();

private:
    uint8_t _pin;
};

#endif
