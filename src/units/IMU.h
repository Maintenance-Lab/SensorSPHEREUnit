#pragma once

#include "../sensors/MPU6886.h"
#include "unit.h"
#include "UnitDefinition.h"

namespace Core2Client {

class IMU : public Unit {
  public:
    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU"; }
};

class IMUDefinition : public UnitDefinition<IMU> {
  public:
    IMUDefinition() : UnitDefinition() { registerSensor<MPU6886>(MPU6886::ADDRESS); }
};
} // namespace Core2Client