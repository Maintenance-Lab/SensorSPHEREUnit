#pragma once

#include "unit.h"
#include "../sensors/MPU6886.h"

namespace Core2Client {

  class IMU : public Unit {
    public:
      IMU() : Unit("M5Stack", "IMU") {
        registerSensor(std::unique_ptr<Sensor>(new MPU6886()));
      }
  };
} // namespace Core2Client