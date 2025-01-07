#pragma once

#include "UnitDefinition.h"
#include "unit.h"
#include <I2C_MPU6886.h>

namespace Core2Client {
class IMU_int : public Unit {
  public:
    IMU_int() : m_imu(I2C_MPU6886_DEFAULT_ADDRESS, Wire1) {}

    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU_int"; }

    virtual void gatherData() override {
        struct Data {
            float gyroX, gyroY, gyroZ;
        };
        Data data;
        m_imu.getGyro(&data.gyroX, &data.gyroY, &data.gyroZ);
        LOG(data.gyroX);
        LOG(" ");
        LOG(data.gyroY);
        LOG(" ");
        LOG(data.gyroZ);
    }
    virtual bool testSensorConnection() override { return m_imu.begin() != -1; }

  private:
    I2C_MPU6886 m_imu;
};
} // namespace Core2Client