#pragma once

#include "ClosedCube_SHT31D.h"
#include "sensor.h"

namespace Core2Client {

class SHT30 : public Sensor {
  private:
    ClosedCube_SHT31D m_device;

  public:
    static constexpr uint8_t SENSOR_ADDRESS = 0x44;

    SHT30(uint8_t address, uint8_t channel = 0);
    ~SHT30() override;

    std::string getName() const override;
    bool testConnection() override;
    uint8_t getAddress() const override { return SENSOR_ADDRESS; }
    void gatherDataLoop() override {}
};
} // namespace Core2Client