#pragma once

#include "sensor.h"

namespace Core2Client {

class PaHUB : public Sensor {
  public:
    PaHUB(uint8_t address, uint8_t channel);
    PaHUB(uint8_t address);
    ~PaHUB() override;

    std::string getName() const override;
    bool testConnection() override;
};
} // namespace Core2Client