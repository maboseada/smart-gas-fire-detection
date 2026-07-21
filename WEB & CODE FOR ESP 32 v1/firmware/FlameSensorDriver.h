#ifndef FLAME_SENSOR_DRIVER_H
#define FLAME_SENSOR_DRIVER_H

#include <Arduino.h>

class FlameSensorDriver {
public:
    FlameSensorDriver(uint8_t pin);
    void init();
    bool isFireDetected();

private:
    uint8_t _pin;
};

#endif
