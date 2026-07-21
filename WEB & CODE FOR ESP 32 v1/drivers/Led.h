#ifndef LED_H
#define LED_H

#include <Arduino.h>

class Led {
private:
    uint8_t pin;
    bool isOn;

public:
    Led(uint8_t ledPin);
    void init();
    void setState(bool state);
    void write(bool state); // Alias for setState
    bool getState();
};

#endif
