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
    // Does not yet containt the right naming(MPU6886) -> name based on sensorType from Portal
    const String getModel() const override { return "IMU_int"; }
    const String getDisplayName() const override { return "Internal motion sensor"; }

    virtual void gatherData() override {
        LiveMeasurement live;
        if (!readLiveMeasurement(live)) return;

        JsonObject measurement = DataStorage::getNewMeasurementObject();
        measurement["sensorType"] = getModel();
        JsonObject ms = measurement.createNestedObject("measurements");
        ms["t"] = live.timestamp;
        if (m_configuration[ACC_X].isActive)
            ms["aX"] = live.values[ACC_X];
        if (m_configuration[ACC_Y].isActive)
            ms["aY"] = live.values[ACC_Y];
        if (m_configuration[ACC_Z].isActive)
            ms["aZ"] = live.values[ACC_Z];
        if (m_configuration[GYRO_X].isActive)
            ms["gX"] = live.values[GYRO_X];
        if (m_configuration[GYRO_Y].isActive)
            ms["gY"] = live.values[GYRO_Y];
        if (m_configuration[GYRO_Z].isActive)
            ms["gZ"] = live.values[GYRO_Z];
        if (m_configuration[TEMP].isActive)
            ms["tmp"] = live.values[TEMP];
    }
    bool readLiveMeasurement(LiveMeasurement& measurement) override {
        measurement = LiveMeasurement();
        measurement.sensorType = getModel();
        measurement.valueCount = 7;
        uint8_t data[14];
        if (!readRegisters(0x3b, data, sizeof(data))) return false;
        measurement.values[ACC_X] = toInt16(data[0], data[1]) * (8.0f / 32768.0f);
        measurement.values[ACC_Y] = toInt16(data[2], data[3]) * (8.0f / 32768.0f);
        measurement.values[ACC_Z] = toInt16(data[4], data[5]) * (8.0f / 32768.0f);
        measurement.values[TEMP] = 25.0f + toInt16(data[6], data[7]) / 326.8f;
        measurement.values[GYRO_X] = toInt16(data[8], data[9]) * (2000.0f / 32768.0f);
        measurement.values[GYRO_Y] = toInt16(data[10], data[11]) * (2000.0f / 32768.0f);
        measurement.values[GYRO_Z] = toInt16(data[12], data[13]) * (2000.0f / 32768.0f);
        measurement.timestamp = millis();
        measurement.valid = true;
        return true;
    }
    virtual bool testSensorConnection() override {
        bool connected = m_imu.begin() != -1;
        if (connected) Wire1.setClock(400000);
        return connected;
    }
    uint32_t getMaxSampleRateHz() const override { return 100; }

    virtual const std::vector<Property>& getProperties() const override {
        static const std::vector<Property> properties = {// Accelerometer axes
                                                         {"acceleration_x", "aX", "g", "±1%", -16.0f, 16.0f},
                                                         {"acceleration_y", "aY", "g", "±1%", -16.0f, 16.0f},
                                                         {"acceleration_z", "aZ", "g", "±1%", -16.0f, 16.0f},

                                                         // Gyroscope axes
                                                         {"gyroscope_x", "gX", "dps", "±1%", -2000.0f, 2000.0f},
                                                         {"gyroscope_y", "gY", "dps", "±1%", -2000.0f, 2000.0f},
                                                         {"gyroscope_z", "gZ", "dps", "±1%", -2000.0f, 2000.0f},

                                                         // Temperature
                                                         {"temperature", "temp", "°C", "±2.5%", -40.0f, 85.0f}};
        return properties;
    }

  private:
    static int16_t toInt16(uint8_t high, uint8_t low) {
        return static_cast<int16_t>((static_cast<uint16_t>(high) << 8) | low);
    }

    bool readRegisters(uint8_t start, uint8_t* data, size_t length) {
        Wire1.beginTransmission(I2C_MPU6886_DEFAULT_ADDRESS);
        Wire1.write(start);
        if (Wire1.endTransmission(false) != 0) return false;
        if (Wire1.requestFrom(I2C_MPU6886_DEFAULT_ADDRESS, static_cast<uint8_t>(length)) != length) return false;
        for (size_t i = 0; i < length; ++i) data[i] = Wire1.read();
        return true;
    }

    I2C_MPU6886 m_imu;
};
} // namespace Core2Client
