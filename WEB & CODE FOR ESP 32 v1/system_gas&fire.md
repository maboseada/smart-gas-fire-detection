You are a senior embedded systems and IoT engineer.

I want to build a Smart Fire and Gas Detection System using ESP32 (WROOM) with a clean modular architecture and a simple web application interface.

### 🔹 Project Requirements:

Build the system with a layered and modular structure, separating the code into drivers and application logic.

---

### ⚙️ Hardware Components:

* ESP32 WROOM
* Gas Sensor (MQ-2 or MQ-5) → Analog Input
* Flame Sensor → Digital Input
* 5V Fan connected via Motor Driver (PWM control)
* Buzzer
* LED

---

### 🧩 Embedded System Architecture:

Structure the firmware into the following layers:

#### 1. Drivers Layer:

Create separate driver files/modules for:

* Gas Sensor Driver (read + calibration support)
* Flame Sensor Driver
* Fan Driver (PWM speed control)
* Buzzer Driver
* LED Driver

Each driver should expose clean functions like:

* init()
* read()
* write()
* setSpeed()

---

#### 2. Services / Logic Layer:

* Fire detection logic
* Gas threshold handling (multi-level: low, medium, high)
* Alarm management
* Fan automatic control

---

#### 3. Modes:

* AUTO Mode → system reacts based on sensors
* MANUAL Mode → controlled from web interface

---

### 🌐 Web Application Requirements:

Create a lightweight web server hosted on ESP32 that serves a simple responsive web UI.

#### Features:

* Display real-time Gas Value
* Display Fire Status (SAFE / FIRE DETECTED)
* Fan control (ON/OFF)
* Fan speed slider (PWM control)
* Mode switch (AUTO / MANUAL)

---

### 🔌 API Endpoints:

* `/` → Web UI
* `/data` → returns JSON (gas, fire status)
* `/fan` → control fan (state + speed)
* `/mode` → switch AUTO / MANUAL

---

### 💻 Technical Requirements:

* Use C++ with Arduino framework for ESP32
* Use PWM (ledc) for fan control
* Non-blocking code (avoid delay if possible)
* Clean, readable, well-commented code
* Separate files/modules (not one big file)

---

### 🎯 Expected Output:

* Full ESP32 project structure (multiple files)
* Clean drivers implementation
* Main application logic
* Complete Web UI (HTML + CSS + minimal JS)
* Example of data exchange (JSON)

---

### 🚀 Bonus (if possible):

* Smooth real-time updates (AJAX or fetch)
* Basic styling for UI
* Simple calibration method for gas sensor

---

Focus on clean architecture, readability, and scalability. This is an academic project but should reflect real embedded system design practices.
