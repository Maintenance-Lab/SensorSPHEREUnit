#pragma once
#include "sensors/sensor.h"

namespace Core2Client {

class PaHUB : public Sensor {
  public:
    PaHUB(Unit* unit) : Sensor(unit) {}
    
    static constexpr uint8_t ADDRESS = 0x70;

    const String getName() const override { return "PaHUB"; }
    uint8_t getAddress() const override { return ADDRESS; }
    bool testConnection() override;
    void gatherData() override {}
};
} // namespace Core2Client