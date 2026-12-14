#pragma once

#include "MPU6886Unit.h"

namespace Core2Client {
// Core2's built-in MPU6886 on the internal I2C bus (Wire1).
class IMU_int : public MPU6886Unit {
  public:
    IMU_int() : MPU6886Unit(Wire1) {}

    // "IMU_int" is the SensorSPHERE protocol id the Portal matches; keep it.
    const String getModel() const override { return "IMU_int"; }
    const String getDisplayName() const override { return "MPU6886 (internal)"; }
    const String getFieldTag() const override { return "MPU6886_int"; }
};
} // namespace Core2Client
