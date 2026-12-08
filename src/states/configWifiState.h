#pragma once
#include "state.h"
#include <WiFi.h>
#include <WiFiManager.h>

namespace Core2Client {
enum class NetworkConfigurationStatus { NONE, CONFIGURATION_PORTAL };

class ConfigWifiState : public State {
  public:
    ConfigWifiState() {}
    virtual ~ConfigWifiState() {}

    void saveConfig();
    void setupNetwork();

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    bool isFullScreen() const override { return true; }

    DEFINE_STATE_NAME(ConfigWifiState);

  private:
    Context* m_ctx = nullptr;
    WiFiManager m_wifiManager;
    String m_localNetworkPassword = "";
    String m_apName = "";
    String m_apIP = "";
    bool m_continueToHandshake = false;
    bool m_portalActive = false;
    bool m_configuredNetworkAvailable = false;
    unsigned long m_countdownStartTime = 0;
    unsigned long m_countdownTime = 5000;

    // Per-Unit MQTT credentials, shown as extra fields on the portal's WiFi page.
    // The password field is never pre-filled; leaving it empty keeps the stored one.
    WiFiManagerParameter m_mqttUserParam{"mqtt_user", "MQTT username", "", 64};
    WiFiManagerParameter m_mqttPassParam{"mqtt_pass", "MQTT password (leave empty to keep current)", "", 64,
                                         "type='password' autocomplete='off'"};
    bool m_paramsAdded = false;
    String m_apNameForPortal = "";

    void setupWiFiManager();
    void startPortal();
    void onConfigPortalStart(WiFiManager* myWiFiManager);
    void onSaveConfig();
    void onSaveParams();
};
} // namespace Core2Client
