#include "states/configWifiState.h"
#include "communication/mqttCredentials.h"
#include "core/context.h"
#include "core/core2client.h"
#include "storage/fileStorage.h"
#include <WiFiManager.h>
#include <utils/logging.h>

namespace Core2Client {

void ConfigWifiState::onConfigPortalStart(WiFiManager* myWiFiManager) {
    LOGLN("Config portal started");

    m_apName = myWiFiManager->getConfigPortalSSID();
    m_apIP = WiFi.softAPIP().toString();
    m_portalActive = true;
    if (m_ctx) m_ctx->getInterface().redraw();
}

void ConfigWifiState::onSaveConfig() {
    LOGLN("WiFi credentials saved");
    m_continueToHandshake = true;
    m_countdownStartTime = millis();
    m_portalActive = false;
    if (m_ctx) m_ctx->getInterface().redraw();
}

void ConfigWifiState::onSaveParams() {
    String user = m_mqttUserParam.getValue();
    String pass = m_mqttPassParam.getValue();
    user.trim();

    if (user.length() == 0) user = MqttCredentials::defaultUsername();
    // Empty password field = keep the password that is already stored.
    if (pass.length() == 0) pass = MqttCredentials::getPassword();

    MqttCredentials::save(user, pass);
}

void ConfigWifiState::startPortal() {
    LOGLN("Starting config portal (MQTT credentials missing)");
    m_continueToHandshake = false;
    m_wifiManager.startConfigPortal(m_apNameForPortal.c_str(), m_localNetworkPassword.c_str());
}

void ConfigWifiState::enter(Context& ctx) {
    m_ctx = &ctx;
    m_portalActive = false;
    setupWiFiManager();
}

void ConfigWifiState::setupWiFiManager() {
    uint8_t mac[6];
    WiFi.macAddress(mac);
    String macSuffix = String(mac[4], HEX) + String(mac[5], HEX);
    macSuffix.toUpperCase();

    String apName = "SensorSPHERE_" + macSuffix;
    m_apNameForPortal = apName;

    // MQTT credential fields. Username is pre-filled with the stored value, or
    // the default "unit-<mac>" that the Gateway script also uses.
    if (!m_paramsAdded) {
        m_wifiManager.addParameter(&m_mqttUserParam);
        m_wifiManager.addParameter(&m_mqttPassParam);
        m_wifiManager.setSaveParamsCallback([this]() { this->onSaveParams(); });
        m_paramsAdded = true;
    }
    String currentUser =
        MqttCredentials::getUsername().length() ? MqttCredentials::getUsername() : MqttCredentials::defaultUsername();
    m_mqttUserParam.setValue(currentUser.c_str(), 64);
    m_mqttPassParam.setValue("", 64);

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
    m_configuredNetworkAvailable = m_wifiManager.getWiFiIsSaved();
    m_continueToHandshake = false;

    // Without MQTT credentials the Unit can never reach the broker, so open
    // the portal even when a WiFi network is already saved.
    if (!MqttCredentials::isConfigured()) {
        startPortal();
        return;
    }

    bool connected = m_wifiManager.autoConnect(apName.c_str(), m_localNetworkPassword.c_str());

    if (connected || WiFi.status() == WL_CONNECTED) {
        m_continueToHandshake = true;
        LOGLN("WiFi connected successfully");
        m_countdownStartTime = millis();
    } else {
        LOGLN("WiFi connection portal opened");
    }
}

void ConfigWifiState::loop(Context& ctx) {
    Event& event = M5.Buttons.event;
    if ((event & E_RELEASE) && event.to.y >= 198 && event.to.x >= 170) {
        ctx.setOnlineMeasurementActive(false);
        ctx.changeState(StateType::MODE_SELECT);
        return;
    }

    // WiFi was saved but the MQTT password was left empty and none is stored:
    // reopen the portal instead of going to a handshake that cannot succeed.
    if (m_continueToHandshake && !MqttCredentials::isConfigured() && !m_wifiManager.getConfigPortalActive()) {
        startPortal();
    }

    if (m_continueToHandshake && MqttCredentials::isConfigured()) {
        if ((millis() - m_countdownStartTime) >= m_countdownTime) {
            ctx.changeState(StateType::HANDSHAKE);
        }
    }

    if ((event & E_RELEASE) && event.to.y >= 198 && event.to.x < 150) {
        LOGLN("Resetting WiFi settings");
        m_wifiManager.resetSettings();
        ESP.restart();
    }

    m_wifiManager.process();
    if (!m_continueToHandshake && WiFi.status() == WL_CONNECTED && MqttCredentials::isConfigured()) {
        m_continueToHandshake = true;
        m_portalActive = false;
        m_countdownStartTime = millis();
        ctx.getInterface().redraw();
    }
    bool portalActive = m_wifiManager.getConfigPortalActive();
    if (portalActive != m_portalActive) {
        m_portalActive = portalActive;
        ctx.getInterface().redraw();
    }
}

void ConfigWifiState::draw(Interface& ctx) {
    (void)ctx;
    uint16_t blue = M5.Lcd.color565(23, 104, 172);
    uint16_t panel = M5.Lcd.color565(15, 32, 47);
    M5.Lcd.fillScreen(TFT_BLACK);
    ctx.drawHeader(blue, "Online");
    ctx.drawFooter();
    M5.Lcd.fillRoundRect(10, 42, 300, 151, 8, panel);

    if (m_continueToHandshake) {
        M5.Lcd.setTextColor(TFT_GREEN, panel);
        M5.Lcd.setTextSize(2);
        M5.Lcd.drawCentreString("NETWORK SAVED", 160, 65, 2);
        M5.Lcd.setTextColor(TFT_WHITE, panel);
        M5.Lcd.setTextSize(1);
        M5.Lcd.drawCentreString(m_wifiManager.getWiFiSSID(), 160, 117, 2);
        M5.Lcd.setTextColor(TFT_LIGHTGREY, panel);
        M5.Lcd.drawCentreString("Connecting to the Gateway...", 160, 151, 2);
    } else if (m_portalActive) {
        M5.Lcd.setTextColor(TFT_CYAN, panel);
        M5.Lcd.setTextSize(2);
        M5.Lcd.drawCentreString("CONNECT YOUR PHONE", 160, 60, 2);
        M5.Lcd.setTextColor(TFT_LIGHTGREY, panel);
        M5.Lcd.setTextSize(1);
        M5.Lcd.drawCentreString("1. Open Wi-Fi settings", 160, 103, 2);
        M5.Lcd.setTextColor(TFT_WHITE, panel);
        M5.Lcd.drawCentreString(m_apName, 160, 124, 2);
        M5.Lcd.setTextColor(TFT_LIGHTGREY, panel);
        M5.Lcd.drawCentreString("2. Join this open network", 160, 148, 2);
        M5.Lcd.drawCentreString("3. Pick Wi-Fi + MQTT password", 160, 168, 2);
    } else {
        M5.Lcd.setTextColor(TFT_YELLOW, panel);
        M5.Lcd.setTextSize(2);
        M5.Lcd.drawCentreString("STARTING WI-FI", 160, 72, 2);
        M5.Lcd.setTextColor(TFT_LIGHTGREY, panel);
        M5.Lcd.setTextSize(1);
        M5.Lcd.drawCentreString("Preparing connection options...", 160, 130, 2);
    }

    M5.Lcd.fillRoundRect(8, 198, 136, 30, 6, M5.Lcd.color565(49, 55, 72));
    M5.Lcd.fillRoundRect(176, 198, 136, 30, 6, M5.Lcd.color565(49, 55, 72));
    M5.Lcd.setTextColor(TFT_WHITE, M5.Lcd.color565(49, 55, 72));
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawCentreString("RESET WI-FI", 76, 207, 2);
    M5.Lcd.drawCentreString("MODE MENU", 244, 207, 2);
}

void ConfigWifiState::exit(Context& ctx) {}
} // namespace Core2Client
