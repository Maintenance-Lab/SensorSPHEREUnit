#pragma once

#include "unit.h"
#include "UnitDefinition.h"
#include "sensors/MPU6886_ext.h"

namespace Core2Client {

class IMU_ext : public Unit {
  public:
    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU_ext"; }
};

class IMU_extDefinition : public UnitDefinition<IMU_ext> {
  public:
    IMU_extDefinition() : UnitDefinition() { registerSensor<MPU6886_ext>(MPU6886_ext::ADDRESS); }

    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU_ext"; }
};
} // namespace Core2Client