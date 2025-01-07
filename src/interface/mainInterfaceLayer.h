#pragma once
#include "interfaceLayer.h"
#include <vector>
#include "units/unit.h"

namespace Core2Client {
class Interface;
class Unit;

class MainInterfaceLayer : public InterfaceLayer {
  public:
    MainInterfaceLayer(Interface* interface) : InterfaceLayer(interface) {}
    virtual void onOpen();
    virtual void onDraw();
    virtual void onLoop();
    virtual void onClose();

    //static const std::vector<std::unique_ptr<Unit>>& getConnectedUnits();
};
} // namespace Core2Client