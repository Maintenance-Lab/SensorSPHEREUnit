#pragma once
#include "sensor.h"

namespace Core2Client {

class QMP6988 : public Sensor {
  private:
    static constexpr uint8_t QMP6988_CHIP_ID_REG = 0xD1;
    static constexpr uint8_t QMP6988_CHIP_ID_VALUE = 0x5C;

  public:
    static constexpr uint8_t SENSOR_ADDRESS = 0x70;

    QMP6988(uint8_t address, uint8_t channel) : Sensor(address, channel) {
        // device.begin(&Wire, address, (uint8_t)32,
        //             (uint8_t)33); // We currently cant use this library because it reinitializes Wire which causes us
        //                           // to connect to internal sensors instead of the external connection
    }
    QMP6988(uint8_t address) : Sensor(address) {}
    ~QMP6988() override;

    std::string getName() const override;
    bool testConnection() override;
    uint8_t getAddress() const override { return SENSOR_ADDRESS; }
    void gatherDataLoop() override {}
};
} // namespace Core2Client