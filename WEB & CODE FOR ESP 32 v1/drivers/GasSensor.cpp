#include "GasSensor.h"

GasSensor::GasSensor(uint8_t analogPin) : pin(analogPin), calibrationOffset(0) {}

void GasSensor::init() {
    // Configure ADC precision if necessary for ESP32
    // analogReadResolution(12);
}

uint16_t GasSensor::read() {
    uint16_t rawValue = analogRead(pin);
    // Apply calibration offset
    if (rawValue > calibrationOffset) {
        return rawValue - calibrationOffset;
    }
    return 0; // Return 0 if the value is below the clean air baseline
}

void GasSensor::calibrate() {
    // Basic calibration: average 50 readings in clean air to establish a baseline
    uint32_t sum = 0;
    for (int i = 0; i < 50; i++) {
        sum += analogRead(pin);
        delay(10); // 10ms delay between readings
    }
    calibrationOffset = sum / 50;
}
