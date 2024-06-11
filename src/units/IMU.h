#pragma once

#include "unit.h"
#include "UnitDefinition.h"
#include "sensors/MPU6886.h"

namespace Core2Client {

class IMU : public Unit {
  public:
    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU"; }
};

class IMUDefinition : public UnitDefinition<IMU> {
  public:
    IMUDefinition() : UnitDefinition() { registerSensor<MPU6886>(MPU6886::ADDRESS); }

    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU"; }
};
} // namespace Core2Client