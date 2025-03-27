#include "configWifiState.h"
#include "context.h"
#include <ArduinoJson.h>
#include "utils/indexHtml.h"
#include <utils/logging.h>
#include "core2Client.h"
#include "fileStorage.h"

namespace Core2Client {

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

void ConfigWifiState::updateConnectionStatus(NetworkConfigurationStatus status) {
    m_connectionStatus = status;
    m_ctx->getInterface().redraw();
}

void ConfigWifiState::saveConfig() {
    StaticJsonDocument<128> doc;

    doc["m_networkSSID"] = Client::getConfig().m_networkSSID;
    doc["m_networkPassword"] = Client::getConfig().m_networkPassword;

    String output = "";
    serializeJson(doc, output);

    FileStorage::writeFile("/SensorSPHERE.conf", output);
}


void ConfigWifiState::enter(Context& ctx) {
    m_ctx = &ctx;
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


void ConfigWifiState::setupNetwork() {
    uint8_t mac[6];
    WiFi.macAddress(mac);
    String macSuffix = String(mac[4], HEX) + String(mac[5], HEX);
    macSuffix.toUpperCase();

    m_localNetworkSSID += macSuffix;

    WiFi.softAP(m_localNetworkSSID, m_localNetworkPassword);

    m_webServer.on("/", HTTP_GET, [](AsyncWebServerRequest* request) { request->send_P(200, "text/html", g_indexHtml); });

    m_webServer.on("/get", HTTP_GET, [this](AsyncWebServerRequest* request) {
        if (request->hasParam("ssid") && request->hasParam("password")) {
            Client::getConfig().m_networkSSID = request->getParam("ssid")->value();
            Client::getConfig().m_networkPassword = request->getParam("password")->value();

            updateConnectionStatus(NetworkConfigurationStatus::CONNECTING);

            // We can't block this task (will cause the task watchdog to trigger), so we store the request and the parameters and handle it in the loop
            m_receivedRequest = request;
            m_receivedSSID = Client::getConfig().m_networkSSID.c_str();
            m_receivedPassword = Client::getConfig().m_networkPassword.c_str();
        } else {
            request->send(400, "text/plain", "Missing parameters");
        }
    });

    m_webServer.begin();
}

void ConfigWifiState::loop(Context& ctx) {
    if (!m_receivedSSID.isEmpty() && !m_continueToMainLayer) {
        WiFi.begin(m_receivedSSID.c_str(), m_receivedPassword.c_str());
        if (WiFi.waitForConnectResult(2500) == WL_CONNECTED) {
            Serial.println("Connected to Wi-Fi!");
            updateConnectionStatus(NetworkConfigurationStatus::CONNECTED);
            m_receivedRequest->send(200, "text/plain", "success");
            saveConfig();
            m_continueToMainLayer = true;
            m_countdownStartTime = millis();
        } else {
            Serial.println("Failed to connect to Wi-Fi.");
            updateConnectionStatus(NetworkConfigurationStatus::CONNECTION_FAILED);
            m_receivedRequest->send(500, "text/plain", "failed");
        }
        m_receivedSSID = "";
        m_receivedPassword = "";
    }
    if (m_continueToMainLayer) {
        if ((millis() - m_countdownStartTime) >= m_countdownTime) {
            ctx.changeState(StateType::STARTUP);
        }

        if (M5.BtnA.isPressed()) {
            Client::getConfig().m_networkSSID = "";
            Client::getConfig().m_networkPassword = "";
            saveConfig();
            ESP.restart();
        }
    }
}

void ConfigWifiState::draw(Interface& ctx) {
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

void ConfigWifiState::exit(Context& ctx) {
    m_webServer.end();
}
} // namespace Core2Client