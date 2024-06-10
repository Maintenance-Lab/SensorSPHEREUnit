#pragma once
#include "sensor.h"
#include <TinyGPS++.h>

namespace Core2Client {

class GPS : public Sensor {
  public:
    TinyGPSPlus gps;

    GPS(uint8_t address, uint8_t channel);
    GPS(uint8_t address);
    ~GPS() override;

    String getName() const override;
    bool testConnection() override;
    uint8_t getAddress() const override { return -1; }
    void gatherDataLoop() override {}
};
} // namespace Core2Client