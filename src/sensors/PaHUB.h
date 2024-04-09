#pragma once

#include "sensor.h"

namespace Core2Client {

class PaHUB : public Sensor {
  public:
    static constexpr uint8_t SENSOR_ADDRESS2 = 0x70;

    PaHUB(uint8_t address, uint8_t channel);
    PaHUB(uint8_t address);
    ~PaHUB() override;

    std::string getName() const override;
    bool testConnection() override;
    uint8_t getAddress() const override { return SENSOR_ADDRESS2; }
    void gatherDataLoop() override {}
};
} // namespace Core2Client