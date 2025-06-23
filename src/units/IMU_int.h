#pragma once

#include "storage/dataStorage.h"
#include "unit.h"
#include "unitDefinition.h"
#include <ArduinoJson.h>
#include <I2C_MPU6886.h>

namespace Core2Client {
class IMU_int : public Unit {
  public:
    enum MeasurementIndex {
        ACC_X = 0,
        ACC_Y = 1,
        ACC_Z = 2,
        GYRO_X = 3,
        GYRO_Y = 4,
        GYRO_Z = 5,
        TEMP = 6,
    };

    IMU_int() : m_imu(I2C_MPU6886_DEFAULT_ADDRESS, Wire1) {}

    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU_int"; }

    virtual void gatherData() override {
        float accX, accY, accZ;
        float gyroX, gyroY, gyroZ;
        float temp;

        if (m_configuration[ACC_X].isActive || m_configuration[ACC_Y].isActive || m_configuration[ACC_Z].isActive) {
            m_imu.getAccel(&accX, &accY, &accZ);
        }
        if (m_configuration[GYRO_X].isActive || m_configuration[GYRO_Y].isActive || m_configuration[GYRO_Z].isActive) {
            m_imu.getGyro(&gyroX, &gyroY, &gyroZ);
        }
        if (m_configuration[TEMP].isActive) {
            m_imu.getTemp(&temp);
        }

        JsonObject measurement = DataStorage::getNewMeasurementObject();
        measurement["sensor"] = getModel();
        JsonObject d = measurement.createNestedObject("d");
        d["t"] = millis();
        if (m_configuration[ACC_X].isActive)
            d["aX"] = accX;
        if (m_configuration[ACC_Y].isActive)
            d["aY"] = accY;
        if (m_configuration[ACC_Z].isActive)
            d["aZ"] = accZ;
        if (m_configuration[GYRO_X].isActive)
            d["gX"] = gyroX;
        if (m_configuration[GYRO_Y].isActive)
            d["gY"] = gyroY;
        if (m_configuration[GYRO_Z].isActive)
            d["gZ"] = gyroZ;
        if (m_configuration[TEMP].isActive)
            d["tmp"] = temp;
    }
    virtual bool testSensorConnection() override { return m_imu.begin() != -1; }

    virtual const std::vector<Property>& getProperties() const override {
        static const std::vector<Property> properties = {// Accelerometer axes
                                                         {"acceleration_x", "g", "±1%", -16.0f, 16.0f},
                                                         {"acceleration_y", "g", "±1%", -16.0f, 16.0f},
                                                         {"acceleration_z", "g", "±1%", -16.0f, 16.0f},

                                                         // Gyroscope axes
                                                         {"gyroscope_x", "dps", "±1%", -2000.0f, 2000.0f},
                                                         {"gyroscope_y", "dps", "±1%", -2000.0f, 2000.0f},
                                                         {"gyroscope_z", "dps", "±1%", -2000.0f, 2000.0f},

                                                         // Temperature
                                                         {"temperature", "°C", "±2.5%", -40.0f, 85.0f}};
        return properties;
    }

  private:
    I2C_MPU6886 m_imu;
};
} // namespace Core2Client