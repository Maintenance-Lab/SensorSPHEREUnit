#pragma once
#include "interfaceLayer.h"

namespace Core2Client {
class Interface;
class MainInterfaceLayer : public InterfaceLayer {
  public:
    MainInterfaceLayer(Interface* interface) : InterfaceLayer(interface) {}
    virtual void onOpen() {}
    virtual void onDraw() {}
    virtual void onLoop() {}
    virtual void onClose() {}
};
} // namespace Core2Client