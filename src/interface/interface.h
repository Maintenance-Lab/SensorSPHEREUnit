#pragma once
#include "interfaceLayer.h"
#include "interfaceType.h"
#include <unordered_map>

namespace Core2Client {
class Interface {
  private:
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