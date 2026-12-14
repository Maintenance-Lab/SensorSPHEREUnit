#pragma once

#include "MPU6886Unit.h"

namespace Core2Client {
// M5Stack IMU unit (MPU6886) on Port A, external I2C bus (Wire, GPIO 32/33).
class IMU_ext : public MPU6886Unit {
  public:
    IMU_ext() : MPU6886Unit(Wire) {}

    // "IMU_ext" is the SensorSPHERE protocol id the Portal matches; keep it.
    const String getModel() const override { return "IMU_ext"; }
    const String getDisplayName() const override { return "MPU6886 (Port A)"; }
    const String getFieldTag() const override { return "MPU6886_ext"; }
};
} // namespace Core2Client
