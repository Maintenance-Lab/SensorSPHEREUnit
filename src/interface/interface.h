#pragma once
#include "interfaceLayer.h"
#include "interfaceType.h"
#include "utils/periodicExecutor.h"
#include <unordered_map>

namespace Core2Client {
class Interface {
  private:
    PeriodicExecutor m_batteryRefresh = PeriodicExecutor(30000, [this] { this->redraw(); });
    bool m_redraw = true;
    InterfaceType m_currentInterfaceType = InterfaceType::CONFIG;
    std::unordered_map<InterfaceType, InterfaceLayer*> m_interfaceLayers;

  public:
    void setLayer(InterfaceType type);

    void setup();
    void loop();

    void redraw() { m_redraw = true; }
};
} // namespace Core2Client