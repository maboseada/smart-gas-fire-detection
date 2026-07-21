#include "SystemLogic.h"

#define UPDATE_INTERVAL_MS 500
#define GAS_WARN_THRESHOLD 150 
#define GAS_DANGER_THRESHOLD 300

SystemLogic::SystemLogic(GasSensorDriver& gas, FlameSensorDriver& flame, FanDriver& fan, BuzzerDriver& buzzer, LedDriver& led)
    : _gas(gas), _flame(flame), _fan(fan), _buzzer(buzzer), _led(led), _mode(MODE_AUTO), _lastUpdate(0) {}

void SystemLogic::init() {
    _gas.init();
    _flame.init();
    _fan.init();
    _buzzer.init();
    _led.init();
    _mode = MODE_AUTO;
}

void SystemLogic::update() {
    unsigned long currentMillis = millis();
    if (currentMillis - _lastUpdate >= UPDATE_INTERVAL_MS) {
        _lastUpdate = currentMillis;

        bool fireDetected = _flame.isFireDetected();
        int gasValue = _gas.readGasLevel();

        // Debug output to Serial Monitor
        Serial.print("[System] Mode: ");
        Serial.print((_mode == MODE_AUTO) ? "AUTO" : "MANUAL");
        Serial.print(" | Gas: ");
        Serial.print(gasValue);
        Serial.print(" | Fire: ");
        Serial.println(fireDetected ? "YES" : "NO");

        if (_mode == MODE_AUTO) {
            handleAutoMode(fireDetected, gasValue);
        } else {
            // Manual mode: do not automatically control fan, but keep alarms active for safety
            if (fireDetected || gasValue > GAS_DANGER_THRESHOLD) {
                _buzzer.turnOn();
                _led.turnOn();
            } else {
                _buzzer.turnOff();
                _led.turnOff();
            }
        }
    }
}

void SystemLogic::handleAutoMode(bool fireDetected, int gasValue) {
    if (fireDetected) {
        _fan.setSpeed(100); // Full speed to clear smoke/gas
        _buzzer.turnOn();
        _led.turnOn();
    } else if (gasValue > GAS_DANGER_THRESHOLD) {
        _fan.setSpeed(100); // Danger level
        _buzzer.turnOn();
        _led.turnOn();
    } else if (gasValue > GAS_WARN_THRESHOLD) {
        _fan.setSpeed(50); // Warning level
        _buzzer.turnOff();
        _led.toggle(); // Blink LED
    } else {
        _fan.setSpeed(0); // Normal
        _buzzer.turnOff();
        _led.turnOff();
    }
}

SystemMode SystemLogic::getMode() {
    return _mode;
}

void SystemLogic::setMode(SystemMode mode) {
    _mode = mode;
}

void SystemLogic::setManualFanSpeed(uint8_t speed) {
    if (_mode == MODE_MANUAL) {
        _fan.setSpeed(speed);
    }
}

int SystemLogic::getCurrentGasLevel() {
    return _gas.readGasLevel();
}

bool SystemLogic::getFireStatus() {
    return _flame.isFireDetected();
}

uint8_t SystemLogic::getCurrentFanSpeed() {
    return _fan.getSpeed();
}
