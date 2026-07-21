#ifndef FAN_DRIVER_H
#define FAN_DRIVER_H

#include <Arduino.h>

class FanDriver {
public:
    FanDriver(uint8_t pin, uint8_t channel, double freq, uint8_t resolution);
    void init();
    void setSpeed(uint8_t speed); // 0 to 100%
    void turnOn();
    void turnOff();
    uint8_t getSpeed();

private:
    uint8_t _pin;
    uint8_t _channel;
    double _freq;
    uint8_t _resolution;
    uint8_t _currentSpeed;
};

#endif
