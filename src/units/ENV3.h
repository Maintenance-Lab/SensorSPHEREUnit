#pragma once

#include "UnitDefinition.h"
#include "unit.h"
#include "sensors/SHT30.h"
#include "sensors/QMP6988.h"

namespace Core2Client {

class ENV3 : public Unit {
  public:
    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "ENV3"; }
};

class ENV3Definition : public UnitDefinition<ENV3> {
  public:
    ENV3Definition() : UnitDefinition() {
        registerSensor<SHT30>(SHT30::ADDRESS);
        registerSensor<QMP6988>(QMP6988::ADDRESS);
    }
    
    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "ENV3"; }
};
} // namespace Core2Client