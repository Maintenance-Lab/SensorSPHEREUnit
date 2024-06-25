#pragma once

#include "sensor.h"

namespace Core2Client {

class SHT30 : public Sensor {
  public:
    static constexpr uint8_t ADDRESS = 0x44;
    SHT30(Unit* unit) : Sensor(unit) {}

    const String getName() const override { return "SHT30"; }
    uint8_t getAddress() const override { return ADDRESS; }

    bool testConnection() override { return true; }
    void gatherData() override {}
};
} // namespace Core2Client