#pragma once

#include "sensor.h"
#include <I2C_MPU6886.h>

namespace Core2Client {

class MPU6886_int : public Sensor {
  public:
    static constexpr uint8_t WHO_AM_I_REG = 0x75;
    static constexpr uint8_t WHO_AM_I_VALUE = 0x19;
    static constexpr uint8_t ADDRESS = 0x68;

    I2C_MPU6886 m_imu;

    MPU6886_int(Unit* unit) : Sensor(unit), m_imu(I2C_MPU6886_DEFAULT_ADDRESS, Wire1) { }

    const String getName() const override { return "MPU6886_int"; }
    uint8_t getAddress() const override { return ADDRESS; }

    bool testConnection() override;
    void gatherData() override;
};
} // namespace Core2Client