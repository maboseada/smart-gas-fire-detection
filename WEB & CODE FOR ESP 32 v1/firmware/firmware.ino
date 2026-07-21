/**
 * @file firmware.ino
 * @brief Smart Fire & Gas Detection System — Main Entry Point
 *
 * Layer structure:
 *   firmware/GasSensorDriver  → reads MQ-2/MQ-5 analog ADC
 *   firmware/FlameSensorDriver → reads digital flame sensor
 *   firmware/FanDriver         → PWM fan via ledc
 *   firmware/BuzzerDriver      → simple digital buzzer
 *   firmware/LedDriver         → status LED with toggle
 *   firmware/SystemLogic       → AUTO / MANUAL FSM
 *   firmware/WebServerManager  → HTTP REST API + CORS
 *
 * GPIO Map:
 *   PIN 34 → Gas Sensor (analog, ADC1)
 *   PIN 32 → Flame Sensor (digital)
 *   PIN 25 → Fan PWM (ledc channel 0)
 *   PIN 26 → Buzzer (digital)
 *   PIN 27 → Status LED (digital)
 *
 * API Endpoints (all served on port 80):
 *   GET  /data  → { "gas": int, "fire": bool, "mode": str, "fanSpeed": int }
 *   POST /fan   → body JSON { "state": "on"|"off", "speed": 0-100 }
 *   POST /mode  → body JSON { "val": "AUTO"|"MANUAL" }
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

#include "GasSensorDriver.h"
#include "FlameSensorDriver.h"
#include "FanDriver.h"
#include "BuzzerDriver.h"
#include "LedDriver.h"
#include "SystemLogic.h"
#include "WebServerManager.h"

// ─── GPIO Mapping ──────────────────────────────────────────────────────────────
#define PIN_GAS_SENSOR   34   // Analog (ADC1 — must not use ADC2 with WiFi)
#define PIN_FLAME_SENSOR 32   // Digital input
#define PIN_FAN_PWM      25   // PWM output
#define PIN_BUZZER       26   // Digital output
#define PIN_LED          27   // Digital output

// ─── PWM Settings ──────────────────────────────────────────────────────────────
#define FAN_PWM_CHANNEL  0
#define FAN_PWM_FREQ     5000   // 5 kHz — below audible range for most fans
#define FAN_PWM_RES      8      // 8-bit → duty values 0–255

// ─── WiFi Credentials — CONFIGURE BEFORE FLASHING ─────────────────────────────
const char* WIFI_SSID     = "Mi";
const char* WIFI_PASSWORD = "00000000";

// ─── Hardware Driver Instances ─────────────────────────────────────────────────
GasSensorDriver   gasSensor(PIN_GAS_SENSOR);
FlameSensorDriver flameSensor(PIN_FLAME_SENSOR);
FanDriver         fanDriver(PIN_FAN_PWM, FAN_PWM_CHANNEL, FAN_PWM_FREQ, FAN_PWM_RES);
BuzzerDriver      buzzerDriver(PIN_BUZZER);
LedDriver         ledDriver(PIN_LED);

// ─── Application Logic ─────────────────────────────────────────────────────────
SystemLogic    systemLogic(gasSensor, flameSensor, fanDriver, buzzerDriver, ledDriver);
WebServerManager webServer(systemLogic, WIFI_SSID, WIFI_PASSWORD);

// ──────────────────────────────────────────────────────────────────────────────
void setup() {
    Serial.begin(115200);
    Serial.println("\n[Boot] Smart Fire & Gas Detection System");

    // Initialise hardware drivers + system logic
    systemLogic.init();

    // Connect WiFi and start HTTP server

    webServer.init();
}

void loop() {
    // Non-blocking sensor polling + FSM (every 200 ms via millis)
    systemLogic.update();

    // Serve pending HTTP clients
    webServer.handleClient();
}
