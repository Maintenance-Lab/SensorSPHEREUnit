#pragma once

#include "unitDefinition.h"
#include "unit.h"
#include <I2C_MPU6886.h>
#include <ArduinoJson.h>
#include "dataStorage.h"

namespace Core2Client {
class IMU_int : public Unit {
  public:
    IMU_int() : m_imu(I2C_MPU6886_DEFAULT_ADDRESS, Wire1) {}

    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU_int"; }

    virtual void gatherData() override {
        struct Data {
            float accX, accY, accZ;
            float gyroX, gyroY, gyroZ;
            float temp;
        };
        Data data;
        m_imu.getAccel(&data.accX, &data.accY, &data.accZ);
        m_imu.getGyro(&data.gyroX, &data.gyroY, &data.gyroZ);
        m_imu.getTemp(&data.temp);

        JsonDocument doc;
        doc["sensor"] = getModel();
        doc["d"]["t"] = millis();
        doc["d"]["aX"] = data.accX;
        doc["d"]["aY"] = data.accY;
        doc["d"]["aZ"] = data.accZ;
        doc["d"]["gX"] = data.gyroX;
        doc["d"]["gY"] = data.gyroY;
        doc["d"]["gZ"] = data.gyroZ;
        doc["d"]["tmp"] = data.temp;

        // DataStorage::StoreData(doc);
    }
    virtual bool testSensorConnection() override { return m_imu.begin() != -1; }

  private:
    I2C_MPU6886 m_imu;
};
} // namespace Core2Client