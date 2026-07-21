#ifndef SYSTEM_LOGIC_H
#define SYSTEM_LOGIC_H

#include "GasSensorDriver.h"
#include "FlameSensorDriver.h"
#include "FanDriver.h"
#include "BuzzerDriver.h"
#include "LedDriver.h"

enum SystemMode {
    MODE_AUTO,
    MODE_MANUAL
};

enum GasLevel {
    GAS_NORMAL,
    GAS_WARNING,
    GAS_DANGER
};

class SystemLogic {
public:
    SystemLogic(GasSensorDriver& gas, FlameSensorDriver& flame, FanDriver& fan, BuzzerDriver& buzzer, LedDriver& led);
    
    void init();
    void update(); // Non-blocking update loop
    
    // API hooks
    SystemMode getMode();
    void setMode(SystemMode mode);
    void setManualFanSpeed(uint8_t speed);
    int getCurrentGasLevel();
    bool getFireStatus();
    uint8_t getCurrentFanSpeed();
    
private:
    GasSensorDriver& _gas;
    FlameSensorDriver& _flame;
    FanDriver& _fan;
    BuzzerDriver& _buzzer;
    LedDriver& _led;

    SystemMode _mode;
    unsigned long _lastUpdate;
    
    void handleAutoMode(bool fireDetected, int gasValue);
};

#endif
