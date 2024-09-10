#pragma once
#include "interfaceType.h"

namespace Core2Client {
class Interface;
class InterfaceLayer {
  private:
    Interface* m_interface;

  public:
    InterfaceLayer(Interface* interface) : m_interface(interface) {}

    virtual void onOpen() = 0;
    virtual void onDraw() = 0;
    virtual void onLoop() = 0;
    virtual void onClose() = 0;

    void setLayer(InterfaceType layer);
    void redraw();
};
} // namespace Core2Client