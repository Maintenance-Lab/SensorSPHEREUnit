#include "configInterfaceLayer.h"
#include <Arduino.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <WiFi.h>
#include <utils/logging.h>

namespace Core2Client {

String apSSID = "M5Stack_";
String apPassword = "";

AsyncWebServer server(80);

String ssid;
String password;

unsigned long countdownStartTime = 0;
unsigned long lastRedrawTime = 0;
bool connectionSuccessful = false;
int countdownTime = 5;
const unsigned long redrawInterval = 5000;

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>SensorSPHERE Network Setup</title>
    <style>
        body {
            font-family: Arial, sans-serif;
            background-color: #f0f4f8;
            color: #333;
            margin: 0;
            padding: 0;
            display: flex;
            justify-content: center;
            align-items: center;
            height: 100vh;
        }

        .container {
            background-color: #ffffff;
            padding: 2em;
            border-radius: 10px;
            box-shadow: 0 4px 12px rgba(0, 0, 0, 0.1);
            max-width: 400px;
            width: 100%;
            text-align: center;
        }

        h2 {
            color: #009688;
            margin-bottom: 1em;
        }

        input[type="text"], input[type="password"] {
            width: 100%;
            padding: 0.75em;
            margin-bottom: 1em;
            border: 1px solid #ddd;
            border-radius: 5px;
            font-size: 16px;
        }

        input[type="submit"] {
            background-color: #009688;
            color: white;
            border: none;
            padding: 0.75em 1.5em;
            border-radius: 5px;
            font-size: 16px;
            cursor: pointer;
            transition: background-color 0.3s ease;
        }

        input[type="submit"]:hover {
            background-color: #00796b;
        }

        p {
            font-size: 14px;
            color: #666;
        }

        .status {
            margin-top: 1em;
            font-size: 16px;
            color: #009688;
        }

        .status.error {
            color: #e53935;
        }
    </style>
    <script>
        function submitForm(event) {
            event.preventDefault(); // Prevent page from refreshing
            const ssid = document.getElementById('ssid').value;
            const password = document.getElementById('password').value;

            const xhr = new XMLHttpRequest();
            xhr.open("GET", `/get?ssid=${ssid}&password=${password}`, true);
            xhr.onreadystatechange = function () {
                if (xhr.readyState == 4) {
                    if (xhr.status == 200 && xhr.responseText === "success") {
                        // Success feedback
                        document.getElementById('status').innerHTML = 'Successfully connected to the network!';
                        document.getElementById('status').classList.remove('error');
                        document.getElementById('status').classList.add('success');
                    } else {
                        // Failure feedback
                        document.getElementById('status').innerHTML = 'Connection failed. Please try again.';
                        document.getElementById('status').classList.remove('success');
                        document.getElementById('status').classList.add('error');
                    }
                }
            };
            xhr.send();
            document.getElementById('status').innerHTML = 'Attempting to connect... Please wait.';
            document.getElementById('status').classList.remove('success', 'error');
        }
    </script>
</head>
<body>
    <div class="container">
        <h2>SensorSPHERE Wi-Fi Setup</h2>
        <p>Enter your network credentials below to connect SensorSPHERE to your Wi-Fi.</p>
        <form id="wifiForm" onsubmit="submitForm(event)">
            <input type="text" id="ssid" name="ssid" placeholder="Wi-Fi SSID" required>
            <input type="password" id="password" name="password" placeholder="Wi-Fi Password" required>
            <input type="submit" value="Connect">
        </form>
        <p id="status" class="status"></p>
    </div>
</body>
</html>
)rawliteral";

String getConnectionStatusString(NetworkConfigurationStatus status) {
    switch (status) {
    case NetworkConfigurationStatus::CONNECTING:
        return "Connecting...";
    case NetworkConfigurationStatus::CONNECTED:
        return "Connected!";
    case NetworkConfigurationStatus::CONNECTION_FAILED:
        return "Connection failed!";
    }

    return "";
}

void ConfigInterfaceLayer::updateConnectionStatus(NetworkConfigurationStatus status) {
    m_connectionStatus = status;
    redraw();
}

void ConfigInterfaceLayer::onOpen() {
    uint8_t mac[6];
    WiFi.macAddress(mac);
    String macSuffix = String(mac[4], HEX) + String(mac[5], HEX);
    macSuffix.toUpperCase();

    apSSID += macSuffix;

    WiFi.softAP(apSSID, apPassword);

    server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) { request->send_P(200, "text/html", index_html); });

    server.on("/get", HTTP_GET, [this](AsyncWebServerRequest* request) {
        if (request->hasParam("ssid") && request->hasParam("password")) {
            ssid = request->getParam("ssid")->value();
            password = request->getParam("password")->value();
            Serial.printf("Received SSID: %s, Password: %s\n", ssid.c_str(), password.c_str());

            updateConnectionStatus(NetworkConfigurationStatus::CONNECTING);
            WiFi.begin(ssid.c_str(), password.c_str());
            if (WiFi.waitForConnectResult() == WL_CONNECTED) {
                Serial.println("Connected to Wi-Fi!");
                updateConnectionStatus(NetworkConfigurationStatus::CONNECTED);
                request->send(200, "text/plain", "success");
                connectionSuccessful = true;
                countdownStartTime = millis();
                lastRedrawTime = millis();
            } else {
                Serial.println("Failed to connect to Wi-Fi.");
                updateConnectionStatus(NetworkConfigurationStatus::CONNECTION_FAILED);
                request->send(500, "text/plain", "failed");
            }
        } else {
            request->send(400, "text/plain", "Missing parameters");
        }
    });

    server.begin();
}

void ConfigInterfaceLayer::onDraw() {
    M5.Lcd.setCursor(0, 100);
    M5.Lcd.printf("Configuration network");
    M5.Lcd.setCursor(0, 120);
    M5.Lcd.printf(" SSID: %s\n", apSSID);
    M5.Lcd.printf(" Password: %s\n", apPassword);
    M5.Lcd.printf(" IP Address: %s\n", WiFi.softAPIP().toString().c_str());

    if (m_connectionStatus != NetworkConfigurationStatus::NONE) {
        M5.Lcd.setCursor(0, 180);
        M5.Lcd.printf("Status: %s", getConnectionStatusString(m_connectionStatus).c_str());
    }

    if (connectionSuccessful) {
        int timeLeft = countdownTime - (millis() - countdownStartTime) / 1000;
        if (timeLeft > 0) {
            M5.Lcd.setCursor(0, 220);
            M5.Lcd.printf("Continuing in %d", timeLeft);
            LOGLN("" + timeLeft);
        }
    }
}

void ConfigInterfaceLayer::onLoop() {
    if (connectionSuccessful) {
        if ((millis() - lastRedrawTime) >= redrawInterval) {
            lastRedrawTime = millis();
            redraw();
        }
        if ((millis() - countdownStartTime) >= countdownTime * 1000) {
            setLayer(InterfaceType::MAIN);
        }
    }
}

void ConfigInterfaceLayer::onClose() { server.end(); }
} // namespace Core2Client