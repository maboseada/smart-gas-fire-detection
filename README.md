<img width="868" height="1160" alt="WhatsApp Image 2026-05-22 at 2 23 39 AM" src="https://github.com/user-attachments/assets/b19991af-d327-4e8b-b3dc-f726abf6d66b" />
[README.md](https://github.com/user-attachments/files/30246903/README.md)
# 🛡️ Smart Gas & Fire Detection System (ESP32)

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Microcontroller](https://img.shields.io/badge/MCU-ESP32--WROOM--32-blue.svg)](https://www.espressif.com/en/products/socs/esp32)
[![Language](https://img.shields.io/badge/Language-Embedded%20C%2B%2B-green.svg)](https://www.iso.org/standard/79307.html)
[![Web Server](https://img.shields.io/badge/Protocol-HTTP%20REST%20%7C%20CORS-orange.svg)]()
[![CAD Design](https://img.shields.io/badge/CAD-SolidWorks%20%7C%20DXF-purple.svg)]()

> An IoT-enabled dual-hazard monitoring and automated ventilation system engineered on ESP32 with a non-blocking C++ driver architecture, Finite State Machine (FSM) control, and a real-time responsive HTTP web interface.

---

![Smart Gas & Fire Detection System Hero Setup](media/images/hero.webp)

---

## 📌 Table of Contents

- [Overview](#-overview)
- [Key Features](#-key-features)
- [System Architecture](#-system-architecture)
- [Hardware Stack & Pinout](#-hardware-stack--pinout)
- [Firmware Architecture](#-firmware-architecture)
- [REST API Endpoints](#-rest-api-endpoints)
- [Mechanical Design & Enclosure](#-mechanical-design--enclosure)
- [Web Dashboard](#-web-dashboard)
- [Getting Started](#-getting-started)
- [License](#-license)

---

## 🔍 Overview

The **Smart Gas & Fire Detection System** is an embedded safety solution designed to detect combustible gas leaks (e.g., LPG, methane, smoke) and open flame hazards in residential, industrial, or laboratory settings. 

Unlike traditional passive alarms that only sound a buzzer, this system actively mitigates hazards by automatically triggering **PWM-controlled exhaust ventilation** proportional to the threat level, while hosting an **on-chip HTTP REST server** for live telemetry and remote manual control via web browser.

---

## ✨ Key Features

- ⚡ **Dual Hazard Sensing**: Real-time analog gas concentration monitoring (MQ-2 / MQ-5) and digital infrared open-flame detection.
- 🌀 **Automated Active Ventilation**: Dynamic PWM speed scaling (0% to 100%) driven by a 3-tier state machine (`NORMAL`, `WARNING`, `DANGER`).
- ⏱️ **Non-Blocking Architecture**: Fully asynchronous `millis()` control loop evaluating sensors every 500ms without delay blocks.
- 🌐 **Embedded Web Dashboard**: On-chip HTTP REST API with mDNS support (`http://smartsafety.local`) and full CORS compatibility.
- ⚙️ **Dual Operation Modes**: 
  - **AUTO Mode**: Autonomous hazard detection and ventilation response.
  - **MANUAL Mode**: Remote Web UI control with mandatory safety alarm overrides.
- 📐 **Laser-Cut Acrylic Enclosure**: Custom SolidWorks 3D chassis design with ready-to-cut DXF manufacturing files.

---

## 🏗️ System Architecture

```
                  +-----------------------------------+
                  |        Sensors & Actuators        |
                  |  [MQ Gas] [Flame] [Fan] [Buzzer]  |
                  +-----------------+-----------------+
                                    |
                                    v
                  +-----------------+-----------------+
                  |     Hardware Drivers Layer (HAL)  |
                  |  (GasSensor, FanDriver, etc.)     |
                  +-----------------+-----------------+
                                    |
                                    v
                  +-----------------+-----------------+
                  |   System Logic FSM (AUTO/MANUAL)  |
                  +-----------------+-----------------+
                                    |
            +-----------------------+-----------------------+
            |                                               |
            v                                               v
+-----------------------+                       +-----------------------+
|  Automated Actuation  |                       |  ESP32 Web Server     |
| (PWM Ventilation/Alarm|                       |  (Port 80 / JSON API) |
+-----------------------+                       +-----------------------+
                                                            |
                                                            v
                                                +-----------------------+
                                                |  Responsive Web UI    |
                                                |  (HTML5/CSS3/ES6)     |
                                                +-----------------------+
```

---

## 🔌 Hardware Stack & Pinout

![ESP32 Circuit & Hardware Setup](media/images/hardware.webp)

### Component Specification

| Component | Model / Spec | Interface / Pin | Function |
| :--- | :--- | :--- | :--- |
| **Microcontroller** | ESP32 WROOM-32 | Wi-Fi / 3.3V Logic | Main MCU & Web Server Host |
| **Gas Sensor** | MQ-2 / MQ-5 | Analog ADC1 (`GPIO 34`) | Combustible Gas & Smoke Sensor |
| **Flame Sensor** | IR Flame Sensor Module | Digital Input (`GPIO 32`) | Open Flame Hazard Detection |
| **Exhaust Fan** | 5V DC Brushless Fan | PWM Output (`GPIO 25`) | Active Exhaust Air Circulation |
| **Fan Driver** | Transistor / MOSFET Module | PWM Driven (`ledc ch 0`)| Fan Speed & Power Switching |
| **Audible Alarm** | 5V Active Buzzer | Digital Output (`GPIO 26`)| Acoustic Warning Alarm |
| **Visual Indicator** | High-Brightness Red LED | Digital Output (`GPIO 27`)| Visual Alarm Indicator |

### GPIO Pin Mapping Table

```
ESP32 GPIO 34 ----> [Analog ADC1] MQ Gas Sensor Output
ESP32 GPIO 32 ----> [Digital IN]  IR Flame Sensor Output
ESP32 GPIO 25 ----> [PWM OUT]     Fan Motor Driver Gate (ledc Channel 0, 5 kHz)
ESP32 GPIO 26 ----> [Digital OUT] Active Buzzer Positive Terminal
ESP32 GPIO 27 ----> [Digital OUT] Status / Alarm LED Anode
```

> ⚠️ **Hardware Note**: The MQ Gas Sensor is intentionally wired to `GPIO 34` (**ADC1**) because ESP32 **ADC2** pins are disabled during Wi-Fi transmission.

---

## 💻 Firmware Architecture

The firmware is structured into clean modular layers:

```
src/
├── drivers/                   # Hardware Abstraction Drivers
│   ├── GasSensor.h / .cpp
│   ├── FlameSensor.h / .cpp
│   ├── Fan.h / .cpp
│   ├── Buzzer.h / .cpp
│   └── Led.h / .cpp
├── firmware/                  # Embedded FSM & Web Logic
│   ├── firmware.ino           # Main entry point (setup & loop)
│   ├── GasSensorDriver.h / .cpp
│   ├── FlameSensorDriver.h / .cpp
│   ├── FanDriver.h / .cpp
│   ├── BuzzerDriver.h / .cpp
│   ├── LedDriver.h / .cpp
│   ├── SystemLogic.h / .cpp   # FSM State Machine & Threshold Rules
│   └── WebServerManager.h / .cpp # HTTP Server & REST Endpoints
└── frontend/                  # Web Dashboard Source
    ├── index.html
    ├── style.css
    └── app.js
```

### Hazard Decision Matrix (AUTO Mode)

| Gas ADC Value | Flame Detected | System State | Fan Speed | Buzzer | LED |
| :--- | :--- | :--- | :--- | :--- | :--- |
| $< 150$ | ❌ No | `NORMAL` | 0% (OFF) | OFF | OFF |
| $150 - 300$ | ❌ No | `WARNING` | 50% PWM | OFF | Blinking |
| $> 300$ | ❌ No | `DANGER` | 100% PWM | ON | Solid ON |
| Any | ✅ Yes | `DANGER` | 100% PWM | ON | Solid ON |

---

## 🌐 REST API Endpoints

The embedded HTTP server running on port 80 exposes RESTful JSON endpoints:

| Endpoint | Method | Request Payload | Response Example | Description |
| :--- | :--- | :--- | :--- | :--- |
| `/` | `GET` | — | `HTML File` | Serves web application dashboard |
| `/data` | `GET` | — | `{"gas": 120, "fire": false, "mode": "AUTO", "fanSpeed": 0}` | Returns live telemetry data |
| `/fan` | `POST` | `{"state": "on", "speed": 75}` | `{"state": "on", "speed": 75}` | Controls fan state & PWM speed (MANUAL mode) |
| `/mode` | `POST` | `{"val": "AUTO" \| "MANUAL"}` | `{"status": "success", "mode": "AUTO"}` | Toggles system operating mode |

---

## 🛠️ Mechanical Design & Enclosure

The project includes custom 3D CAD modeling and manufacturing blueprints in `hardware/`:

- **SolidWorks 3D Assembly**: `hardware/cad/Assem1.SLDASM`
- **Laser-Cut DXF Blueprints**:
  - `hardware/dxf/Base.DXF` — Chassis base plate with mounting standoffs.
  - `hardware/dxf/back.DXF` — Rear panel.
  - `hardware/dxf/side(x2).DXF` — Ventilation side walls.
  - `hardware/dxf/upper.DXF` — Exhaust fan mounting top plate.

---

## 📊 Web Dashboard

![Smart Safety System Web Dashboard UI](media/images/dashboard.webp)

Open any web browser connected to the same Wi-Fi network and navigate to:
```
http://smartsafety.local
```
*(or enter the ESP32 IP address directly, e.g., `http://192.168.1.100`)*

The dashboard provides live updates every 1 second, showing real-time gas PPM levels, flame detection status, active operating mode, and interactive fan controls.

---

## 🚀 Getting Started

### Prerequisites

1. **Arduino IDE** (v2.0+) or **PlatformIO**.
2. **ESP32 Board Package** installed in Arduino IDE.
3. Micro-USB cable to program the ESP32.

### Flashing Firmware

1. Open `src/firmware/firmware.ino` in Arduino IDE or PlatformIO.
2. Configure your Wi-Fi credentials in `firmware.ino`:
   ```cpp
   const char* WIFI_SSID     = "YOUR_WIFI_SSID";
   const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
   ```
3. Select Board: **ESP32 Dev Module**.
4. Click **Upload**.
5. Open Serial Monitor at **115200 baud** to view the connected IP address and mDNS URL:
   ```
   [WiFi] Connected — IP: 192.168.1.100
   [mDNS] Responder started: http://smartsafety.local
   ```

---

## 📜 License

This project is open-source and available under the [MIT License](LICENSE).
