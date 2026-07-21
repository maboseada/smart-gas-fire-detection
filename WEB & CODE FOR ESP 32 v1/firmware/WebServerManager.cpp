/**
 * @file WebServerManager.cpp
 * @brief HTTP REST server for the Smart Fire & Gas Detection System.
 *
 * All POST bodies are sent as JSON by the frontend. ESP32 WebServer exposes
 * the raw body via server.arg("plain"). We do lightweight JSON parsing with
 * simple string searches — avoids pulling in the full ArduinoJson library
 * while remaining correct for our fixed, small payloads.
 *
 * API Contract:
 *   GET  /data
 *        Response: { "gas": <int>, "fire": <bool>,
 *                    "mode": "AUTO"|"MANUAL", "fanSpeed": <0-100> }
 *
 *   POST /fan
 *        Body:     { "state": "on"|"off", "speed": <0-100> }
 *        Response: { "state": "on"|"off", "speed": <0-100> }
 *
 *   POST /mode
 *        Body:     { "val": "AUTO"|"MANUAL" }
 *        Response: { "status": "success", "mode": "AUTO"|"MANUAL" }
 */

#include "WebServerManager.h"
#include <WiFi.h>

// ─── Constructor ───────────────────────────────────────────────────────────────
WebServerManager::WebServerManager(SystemLogic& systemLogic,
                                   const char* ssid,
                                   const char* password)
    : _systemLogic(systemLogic),
      _server(80),
      _ssid(ssid),
      _password(password) {}

// ─── Public ────────────────────────────────────────────────────────────────────
void WebServerManager::init() {
    connectWiFi();
    setupRoutes();
    _server.begin();
    
    // Start mDNS responder: users can now type http://smartsafety.local
    if (MDNS.begin("smartsafety")) {
        Serial.println("[mDNS] Responder started: http://smartsafety.local");
    } else {
        Serial.println("[mDNS] Error setting up responder!");
    }

    Serial.println("[WebServer] HTTP server started on port 80");
}

void WebServerManager::handleClient() {
    _server.handleClient();
}

// ─── Private ───────────────────────────────────────────────────────────────────
void WebServerManager::connectWiFi() {
    Serial.print("[WiFi] Connecting to: ");
    Serial.println(_ssid);

    WiFi.begin(_ssid, _password);
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println();
    Serial.print("[WiFi] Connected — IP: ");
    Serial.println(WiFi.localIP());
}

void WebServerManager::setupRoutes() {
    // CORS pre-flight: browsers send OPTIONS before cross-origin POSTs
    _server.onNotFound([this]() {
        if (_server.method() == HTTP_OPTIONS) {
            handleCors();
        } else {
            _server.sendHeader("Access-Control-Allow-Origin", "*");
            _server.send(404, "application/json", "{\"error\":\"Not found\"}");
        }
    });

    _server.on("/data", HTTP_GET,  [this]() { handleData(); });
    _server.on("/fan",  HTTP_POST, [this]() { handleFan();  });
    _server.on("/mode", HTTP_POST, [this]() { handleMode(); });
}

// ── CORS pre-flight response ───────────────────────────────────────────────────
void WebServerManager::handleCors() {
    _server.sendHeader("Access-Control-Allow-Origin",  "*");
    _server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    _server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
    _server.send(204);
}

// ── GET /data ─────────────────────────────────────────────────────────────────
void WebServerManager::handleData() {
    _server.sendHeader("Access-Control-Allow-Origin", "*");

    int     gas      = _systemLogic.getCurrentGasLevel();
    bool    fire     = _systemLogic.getFireStatus();
    uint8_t fanSpeed = _systemLogic.getCurrentFanSpeed();
    String  mode     = (_systemLogic.getMode() == MODE_AUTO) ? "AUTO" : "MANUAL";

    String json = "{";
    json += "\"gas\":"     + String(gas)                   + ",";
    json += "\"fire\":"    + String(fire ? "true" : "false") + ",";
    json += "\"mode\":\""  + mode                           + "\",";
    json += "\"fanSpeed\":" + String(fanSpeed);
    json += "}";

    _server.send(200, "application/json", json);
}

// ── POST /mode — body: { "val": "AUTO" | "MANUAL" } ──────────────────────────
void WebServerManager::handleMode() {
    _server.sendHeader("Access-Control-Allow-Origin", "*");

    // The raw JSON body is available via arg("plain") on ESP32 WebServer
    String body = _server.arg("plain");

    // Lightweight extraction of "val" field value
    String val = extractJsonString(body, "val");

    Serial.print("[API] Mode Command: ");
    Serial.println(val);

    if (val == "AUTO") {
        _systemLogic.setMode(MODE_AUTO);
        _server.send(200, "application/json",
                     "{\"status\":\"success\",\"mode\":\"AUTO\"}");
    } else if (val == "MANUAL") {
        _systemLogic.setMode(MODE_MANUAL);
        _server.send(200, "application/json",
                     "{\"status\":\"success\",\"mode\":\"MANUAL\"}");
    } else {
        _server.send(400, "application/json",
                     "{\"error\":\"Invalid or missing 'val' parameter. Use AUTO or MANUAL.\"}");
    }
}

// ── POST /fan — body: { "state": "on"|"off", "speed": 0-100 } ────────────────
void WebServerManager::handleFan() {
    _server.sendHeader("Access-Control-Allow-Origin", "*");

    if (_systemLogic.getMode() != MODE_MANUAL) {
        _server.send(403, "application/json",
                     "{\"error\":\"System is in AUTO mode. Switch to MANUAL first.\"}");
        return;
    }

    String body  = _server.arg("plain");
    String state = extractJsonString(body, "state");   // "on" | "off"
    int    speed = extractJsonInt(body, "speed");      // 0-100

    // Clamp speed
    if (speed < 0)   speed = 0;
    if (speed > 100) speed = 100;

    Serial.print("[API] Fan Command: ");
    Serial.print(state);
    Serial.print(" @ ");
    Serial.println(speed);

    bool fanOn = (state == "on");

    if (fanOn) {
        _systemLogic.setManualFanSpeed((uint8_t)speed);
    } else {
        _systemLogic.setManualFanSpeed(0);
    }

    // Echo back in the format the frontend expects:
    // { "state": "on"|"off", "speed": <int> }
    String resp = "{";
    resp += "\"state\":\"" + String(fanOn ? "on" : "off") + "\",";
    resp += "\"speed\":"   + String(fanOn ? speed : 0);
    resp += "}";

    _server.send(200, "application/json", resp);
}

// ── JSON helpers (lightweight, no external library needed) ─────────────────────

/**
 * Extract the value of a JSON string field.
 * e.g. extractJsonString("{\"val\":\"AUTO\"}", "val") → "AUTO"
 */
String WebServerManager::extractJsonString(const String& json, const String& key) {
    String search = "\"" + key + "\":\"";
    int start = json.indexOf(search);
    if (start == -1) return "";
    start += search.length();
    int end = json.indexOf("\"", start);
    if (end == -1) return "";
    return json.substring(start, end);
}

/**
 * Extract the value of a JSON integer field.
 * e.g. extractJsonInt("{\"speed\":75}", "speed") → 75
 */
int WebServerManager::extractJsonInt(const String& json, const String& key) {
    String search = "\"" + key + "\":";
    int start = json.indexOf(search);
    if (start == -1) return 0;
    start += search.length();
    // Skip optional whitespace
    while (start < (int)json.length() && json[start] == ' ') start++;
    int end = start;
    while (end < (int)json.length() &&
           (isDigit(json[end]) || json[end] == '-')) end++;
    return json.substring(start, end).toInt();
}
