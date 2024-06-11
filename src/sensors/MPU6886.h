#pragma once

#include "sensor.h"

namespace Core2Client {

class MPU6886 : public Sensor {
  public:
    static constexpr uint8_t ADDRESS = 0x68;
    MPU6886() : Sensor() {}

    const String getName() const override { return "MPU6886"; }
    uint8_t getAddress() const override { return ADDRESS; }

    bool testConnection() override { return true; }
    void gatherDataLoop() override {}
};

} // namespace Core2Client