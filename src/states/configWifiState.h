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

    void setupWiFiManager();
    void onConfigPortalStart(WiFiManager* myWiFiManager);
    void onSaveConfig();
};
} // namespace Core2Client
