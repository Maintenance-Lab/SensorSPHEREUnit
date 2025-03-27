#pragma once
#include "state.h"
#include <ESPAsyncWebServer.h>

namespace Core2Client {
enum class NetworkConfigurationStatus { NONE, CONNECTING, CONNECTED, CONNECTION_FAILED };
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

    DEFINE_STATE_NAME(ConfigWifiState);

  private:
    Context* m_ctx;
    AsyncWebServer m_webServer = AsyncWebServer(80);
    String m_receivedSSID, m_receivedPassword;
    AsyncWebServerRequest* m_receivedRequest;

    String m_localNetworkSSID = "M5Stack_";
    String m_localNetworkPassword = "";

    const uint32_t m_countdownTime = 5000;
    uint32_t m_countdownStartTime = 0;
    bool m_networkConfigurationAvailable = false;
    bool m_configurationFileAvailable = false;
    bool m_continueToMainLayer = false;
    bool m_storageAvailable = false;

    void updateConnectionStatus(NetworkConfigurationStatus status);
    NetworkConfigurationStatus m_connectionStatus = NetworkConfigurationStatus::NONE;
};
} // namespace Core2Client