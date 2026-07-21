#ifndef FAN_H
#define FAN_H

#include <Arduino.h>

class Fan {
private:
    uint8_t pin;
    uint8_t pwmChannel;
    uint32_t pwmFreq;
    uint8_t pwmResolution;
    bool isOn;
    uint8_t currentSpeed;

public:
    Fan(uint8_t pwmPin, uint8_t channel = 0);
    void init();
    void setSpeed(uint8_t speed); // Speed 0 to 255
    void setState(bool state);
    bool getState();
    uint8_t getSpeed();
};

#endif
