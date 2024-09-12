#pragma once
#include "interfaceLayer.h"
#include <Arduino.h>

namespace Core2Client {
enum class NetworkConfigurationStatus { NONE, CONNECTING, CONNECTED, CONNECTION_FAILED };
class ConfigInterfaceLayer : public InterfaceLayer {
  public:
    ConfigInterfaceLayer(Interface* interface) : InterfaceLayer(interface) {}
    virtual void onOpen() override;
    virtual void onDraw() override;
    virtual void onLoop() override;
    virtual void onClose() override;

    void saveConfig();
    void setupNetwork();

  private:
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