#include "configWifiState.h"
#include "context.h"
#include "core2Client.h"
#include "fileStorage.h"
#include <WiFiManager.h>
#include <utils/logging.h>

namespace Core2Client {

void ConfigWifiState::onConfigPortalStart(WiFiManager* myWiFiManager) {
    LOGLN("Config portal started");
    updateConnectionStatus(NetworkConfigurationStatus::CONFIGURATION_PORTAL);

    m_apName = myWiFiManager->getConfigPortalSSID();
    m_apIP = WiFi.softAPIP().toString();
}

void ConfigWifiState::onSaveConfig() {
    LOGLN("WiFi credentials saved");
    updateConnectionStatus(NetworkConfigurationStatus::CONNECTED);
    m_continueToMainLayer = true;
    m_countdownStartTime = millis();
}

void ConfigWifiState::enter(Context& ctx) {
    m_ctx = &ctx;

    updateConnectionStatus(NetworkConfigurationStatus::CONNECTING);
    setupWiFiManager();
}

void ConfigWifiState::setupWiFiManager() {
    uint8_t mac[6];
    WiFi.macAddress(mac);
    String macSuffix = String(mac[4], HEX) + String(mac[5], HEX);
    macSuffix.toUpperCase();

    String apName = "SensorSPHERE_" + macSuffix;

    m_wifiManager.setConfigPortalTimeout(300);
    m_wifiManager.setConfigPortalBlocking(false);

    m_wifiManager.setSaveConfigCallback([this]() { this->onSaveConfig(); });
    m_wifiManager.setAPCallback([this](WiFiManager* wifiManager) { this->onConfigPortalStart(wifiManager); });

    // Customize portal
    m_wifiManager.setTitle("SensorSPHERE WiFi Setup");
    m_wifiManager.setBreakAfterConfig(true);
    m_wifiManager.setClass("invert");

    std::vector<const char*> menu = {"wifi", "info", "sep", "restart", "exit"};
    m_wifiManager.setMenu(menu);

    LOGLN("Starting WiFiManager autoConnect");
    m_continueToHandshake = m_wifiManager.autoConnect(apName.c_str(), m_localNetworkPassword.c_str());

    if (m_continueToHandshake) {
        LOGLN("WiFi connected successfully");
        m_countdownStartTime = millis();
    } else {
        LOGLN("WiFi connection portal opened");
    }
}

void ConfigWifiState::loop(Context& ctx) {
    if (m_continueToHandshake) {
        if ((millis() - m_countdownStartTime) >= m_countdownTime) {
            ctx.changeState(StateType::HANDSHAKE);
        }
    }

    if (M5.BtnA.wasPressed()) {
        LOGLN("Resetting WiFi settings");
        m_wifiManager.resetSettings();
        ESP.restart();
    }

    m_wifiManager.process();
}

void ConfigWifiState::draw(Interface& ctx) {
    if (m_continueToHandshake) {
        M5.Lcd.setCursor(0, 100);
        M5.Lcd.printf("Configuration network");
        M5.Lcd.setCursor(0, 120);
        M5.Lcd.printf(" SSID: %s\n", m_apName.c_str());
        M5.Lcd.printf(" Password: %s\n", m_localNetworkPassword.c_str());
        M5.Lcd.printf(" Web portal: %s\n", m_apIP.c_str());

        M5.Lcd.setCursor(0, 180);
        M5.Lcd.printf("Status: %s", "WiFi Portal active");
    } else {
        M5.Lcd.setCursor(0, 100);
        M5.Lcd.printf("Configured network found:");
        M5.Lcd.setCursor(0, 120);
        M5.Lcd.printf(WiFi.SSID().c_str());
    }

    if (m_continueToHandshake) {
        M5.Lcd.setCursor(0, 200);
        M5.Lcd.printf("Continuing in 5 seconds");
    }

    M5.Lcd.setCursor(5, 220);
    M5.Lcd.printf("Reset WiFi");
}

void ConfigWifiState::exit(Context& ctx) {}
} // namespace Core2Client