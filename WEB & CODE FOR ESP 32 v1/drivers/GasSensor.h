#ifndef GAS_SENSOR_H
#define GAS_SENSOR_H

#include <Arduino.h>

class GasSensor {
private:
    uint8_t pin;
    uint16_t calibrationOffset;

public:
    GasSensor(uint8_t analogPin);
    void init();
    uint16_t read();
    void calibrate();
};

#endif
