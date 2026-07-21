#ifndef LED_DRIVER_H
#define LED_DRIVER_H

#include <Arduino.h>

class LedDriver {
public:
    LedDriver(uint8_t pin);
    void init();
    void turnOn();
    void turnOff();
    void toggle();

private:
    uint8_t _pin;
    bool _state;
};

#endif
