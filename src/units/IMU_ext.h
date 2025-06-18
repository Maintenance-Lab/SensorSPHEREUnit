#pragma once

#include "storage/dataStorage.h"
#include "unit.h"
#include "unitDefinition.h"
#include <ArduinoJson.h>
#include <I2C_MPU6886.h>


namespace Core2Client {
class IMU_ext : public Unit {
  public:
    IMU_ext() : m_imu(I2C_MPU6886_DEFAULT_ADDRESS, Wire) {}

    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU_ext"; }

    virtual void gatherData() override {
        float accX, accY, accZ;
        float gyroX, gyroY, gyroZ;
        float temp;
        m_imu.getAccel(&accX, &accY, &accZ);
        m_imu.getGyro(&gyroX, &gyroY, &gyroZ);
        m_imu.getTemp(&temp);

        JsonObject measurement = DataStorage::getNewMeasurementObject();
        measurement["sensor"] = getModel();
        JsonObject d = measurement.createNestedObject("d");
        d["t"] = millis();
        d["aX"] = accX;
        d["aY"] = accY;
        d["aZ"] = accZ;
        d["gX"] = gyroX;
        d["gY"] = gyroY;
        d["gZ"] = gyroZ;
        d["tmp"] = temp;
    }
    virtual bool testSensorConnection() override { return m_imu.begin() != -1; }

  private:
    I2C_MPU6886 m_imu;
};
} // namespace Core2Client