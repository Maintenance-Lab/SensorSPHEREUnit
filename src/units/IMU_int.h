#pragma once

#include "unit.h"
#include "UnitDefinition.h"
#include "sensors/MPU6886_int.h"

namespace Core2Client {

class IMU_int : public Unit {
  public:
    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU_int"; }
};

class IMU_intDefinition : public UnitDefinition<IMU_int> {
  public:
    IMU_intDefinition() : UnitDefinition() { registerSensor<MPU6886_int>(MPU6886_int::ADDRESS); }

    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU_int"; }
};
} // namespace Core2Client