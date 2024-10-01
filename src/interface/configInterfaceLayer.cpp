#include "configInterfaceLayer.h"
#include "core2client.h"
#include "fileStorage.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <WiFi.h>
#include <utils/logging.h>

namespace Core2Client {
static AsyncWebServer s_server = AsyncWebServer(80);
static String s_receivedSSID, s_receivedPassword;
static AsyncWebServerRequest* s_receivedRequest;
static const char index_html[] PROGMEM = R"rawliteral(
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
            xhr.timeout = 10000;
            xhr.onreadystatechange = function () {
                if (xhr.readyState == 4) {
                    if (xhr.status == 200 && xhr.responseText === "success") {
                        // Success feedback
                        document.getElementById('status').innerHTML = 'Successfully connected to the network!';
                        document.getElementById('status').classList.remove('error');
                        document.getElementById('status').classList.add('success');
                    } else if (xhr.status == 500){
                        // Failure feedback
                        document.getElementById('status').innerHTML = 'Connection failed. Please try again.';
                        document.getElementById('status').classList.remove('success');
                        document.getElementById('status').classList.add('error');
                    }
                }
            };

            xhr.ontimeout = function () {
            document.getElementById('status').innerHTML = 'Request timed out. Are you still connected to the network?';
            document.getElementById('status').classList.remove('success');
            document.getElementById('status').classList.add('error');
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
    m_storageAvailable = FileStorage::storageAvailable();
    String config = FileStorage::readFile("/SensorSPHERE.conf");
    m_configurationFileAvailable = !config.isEmpty();

    if (m_configurationFileAvailable) {
        StaticJsonDocument<192> doc;
        DeserializationError error = deserializeJson(doc, config);

        m_networkConfigurationAvailable = error == DeserializationError::Ok;
        if (m_networkConfigurationAvailable) {
            Client::getConfig().m_networkSSID = doc["m_networkSSID"].as<String>();
            Client::getConfig().m_networkPassword = doc["m_networkPassword"].as<String>();

            if (Client::getConfig().m_networkSSID.isEmpty())
                m_networkConfigurationAvailable = false;
        }
    }

    if (m_networkConfigurationAvailable) {
        m_continueToMainLayer = true;
        m_countdownStartTime = millis();
    } else {
        setupNetwork();
    }

    LOG("Storage available: ");
    LOGLN(m_storageAvailable);
    LOG("Configuration file available: ");
    LOGLN(m_configurationFileAvailable);
    LOG("Network configuration available: ");
    LOGLN(m_networkConfigurationAvailable);
}

void ConfigInterfaceLayer::saveConfig() {
    StaticJsonDocument<128> doc;

    doc["m_networkSSID"] = Client::getConfig().m_networkSSID;
    doc["m_networkPassword"] = Client::getConfig().m_networkPassword;

    String output = "";
    serializeJson(doc, output);

    FileStorage::writeFile("/SensorSPHERE.conf", output);
}

void ConfigInterfaceLayer::setupNetwork() {
    uint8_t mac[6];
    WiFi.macAddress(mac);
    String macSuffix = String(mac[4], HEX) + String(mac[5], HEX);
    macSuffix.toUpperCase();

    m_localNetworkSSID += macSuffix;

    WiFi.softAP(m_localNetworkSSID, m_localNetworkPassword);

    s_server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) { request->send_P(200, "text/html", index_html); });

    s_server.on("/get", HTTP_GET, [this](AsyncWebServerRequest* request) {
        if (request->hasParam("ssid") && request->hasParam("password")) {
            Client::getConfig().m_networkSSID = request->getParam("ssid")->value();
            Client::getConfig().m_networkPassword = request->getParam("password")->value();

            updateConnectionStatus(NetworkConfigurationStatus::CONNECTING);

            // We can't block this task (will cause the task watchdog to trigger), so we store the request and the parameters and handle it in the loop
            s_receivedRequest = request;
            s_receivedSSID = Client::getConfig().m_networkSSID.c_str();
            s_receivedPassword = Client::getConfig().m_networkPassword.c_str();
        } else {
            request->send(400, "text/plain", "Missing parameters");
        }
    });

    s_server.begin();
}

void ConfigInterfaceLayer::onDraw() {
    if (!m_storageAvailable) {
        M5.Lcd.setCursor(0, 80);
        M5.Lcd.printf("No SD storage available");
    }

    if (!m_networkConfigurationAvailable) {
        M5.Lcd.setCursor(0, 100);
        M5.Lcd.printf("Configuration network");
        M5.Lcd.setCursor(0, 120);
        M5.Lcd.printf(" SSID: %s\n", m_localNetworkSSID);
        M5.Lcd.printf(" Password: %s\n", m_localNetworkPassword);
        M5.Lcd.printf(" IP Address: %s\n", WiFi.softAPIP().toString().c_str());

        if (m_connectionStatus != NetworkConfigurationStatus::NONE) {
            M5.Lcd.setCursor(0, 180);
            M5.Lcd.printf("Status: %s", getConnectionStatusString(m_connectionStatus).c_str());
        }
    } else {
        M5.Lcd.setCursor(0, 100);
        M5.Lcd.printf("Configured network found");
        M5.Lcd.setCursor(0, 120);
        M5.Lcd.printf(Client::getConfig().m_networkSSID.c_str());
    }

    if (m_continueToMainLayer) {
        M5.Lcd.setCursor(0, 200);
        M5.Lcd.printf("Continuing in 5 seconds");

        M5.Lcd.setCursor(20, 240 - 20);
        M5.Lcd.printf("Reset");
    }
}

void ConfigInterfaceLayer::onLoop() {
    if (!s_receivedSSID.isEmpty() && !m_continueToMainLayer) {
        WiFi.begin(s_receivedSSID.c_str(), s_receivedPassword.c_str());
        if (WiFi.waitForConnectResult(2500) == WL_CONNECTED) {
            Serial.println("Connected to Wi-Fi!");
            updateConnectionStatus(NetworkConfigurationStatus::CONNECTED);
            s_receivedRequest->send(200, "text/plain", "success");
            saveConfig();
            m_continueToMainLayer = true;
            m_countdownStartTime = millis();
        } else {
            Serial.println("Failed to connect to Wi-Fi.");
            updateConnectionStatus(NetworkConfigurationStatus::CONNECTION_FAILED);
            s_receivedRequest->send(500, "text/plain", "failed");
        }
        s_receivedSSID = "";
        s_receivedPassword = "";
    }
    if (m_continueToMainLayer) {
        if ((millis() - m_countdownStartTime) >= m_countdownTime) {
            setLayer(InterfaceType::MAIN);
        }

        if (M5.BtnA.isPressed()) {
            Client::getConfig().m_networkSSID = "";
            Client::getConfig().m_networkPassword = "";
            saveConfig();
            ESP.restart();
        }
    }
}

void ConfigInterfaceLayer::onClose() { s_server.end(); }
} // namespace Core2Client