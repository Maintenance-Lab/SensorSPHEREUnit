#pragma once
#include "interfaceLayer.h"

namespace Core2Client {
enum class NetworkConfigurationStatus { NONE, CONNECTING, CONNECTED, CONNECTION_FAILED };
class ConfigInterfaceLayer : public InterfaceLayer {
  public:
    ConfigInterfaceLayer(Interface* interface) : InterfaceLayer(interface) {}
    virtual void onOpen() override;
    virtual void onDraw() override;
    virtual void onLoop() override;
    virtual void onClose() override;

  private:
    void updateConnectionStatus(NetworkConfigurationStatus status);
    NetworkConfigurationStatus m_connectionStatus = NetworkConfigurationStatus::NONE;
};
} // namespace Core2Client