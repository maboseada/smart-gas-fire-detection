#ifndef GAS_SENSOR_DRIVER_H
#define GAS_SENSOR_DRIVER_H

#include <Arduino.h>

class GasSensorDriver {
public:
    GasSensorDriver(uint8_t pin);
    void init();
    int readGasLevel();
    void calibrate();

private:
    uint8_t _pin;
    int _baseline;
};

#endif
