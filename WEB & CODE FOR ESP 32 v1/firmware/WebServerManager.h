#ifndef WEBSERVER_MANAGER_H
#define WEBSERVER_MANAGER_H

#include <WebServer.h>
#include <ESPmDNS.h>
#include "SystemLogic.h"

/**
 * @class WebServerManager
 * @brief Manages WiFi connection and HTTP REST API for the safety system.
 *
 * All POST endpoints expect a JSON body (Content-Type: application/json).
 * Responses are always JSON. CORS headers are added on every response so
 * the dashboard can be hosted from any origin during development.
 */
class WebServerManager {
public:
    WebServerManager(SystemLogic& systemLogic, const char* ssid, const char* password);

    void init();           ///< Connect WiFi, register routes, start server
    void handleClient();   ///< Call from loop() — handles pending HTTP clients

private:
    SystemLogic& _systemLogic;
    WebServer    _server;
    const char*  _ssid;
    const char*  _password;

    void connectWiFi();
    void setupRoutes();

    // Route handlers
    void handleData();
    void handleMode();
    void handleFan();
    void handleCors();

    // Lightweight JSON field extractors (avoids ArduinoJson dependency)
    String extractJsonString(const String& json, const String& key);
    int    extractJsonInt   (const String& json, const String& key);
};

#endif // WEBSERVER_MANAGER_H
