#pragma once

#include "storage/dataStorage.h"
#include "unit.h"
#include "unitDefinition.h"
#include <ArduinoJson.h>
#include <Arduino_BMI270_BMM150.h>

namespace Core2Client {
class IMU_BMI270 : public Unit {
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

    IMU_BMI270() : m_imu(Wire1) {}

    const String getManufacturer() const override { return "Bosch"; }
    const String getModel() const override { return "BMI270"; }
    const String getDisplayName() const override { return "BMI270"; }
    const String getFieldTag() const override { return "BMI270"; }

    virtual void gatherData() override {
        LiveMeasurement live;
        if (!readLiveMeasurement(live)) return;

        JsonObject measurement = DataStorage::getNewMeasurementObject();
        if (measurement.isNull()) return; // Check if measurement object is valid
        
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

        // readAcceleration/readGyroscope return 1 on success, 0 on failure
        float ax, ay, az;
        if (m_imu.readAcceleration(ax, ay, az) == 0) return false;

        float gx, gy, gz;
        if (m_imu.readGyroscope(gx, gy, gz) == 0) return false;

        measurement.values[ACC_X] = ax;
        measurement.values[ACC_Y] = ay;
        measurement.values[ACC_Z] = az;
        measurement.values[GYRO_X] = gx;
        measurement.values[GYRO_Y] = gy;
        measurement.values[GYRO_Z] = gz;
        measurement.values[TEMP] = 25.0f; // BMI270 temp not easily accessible, use default
        measurement.timestamp = millis();
        measurement.valid = true;
        return true;
    }

    virtual bool testSensorConnection() override {
        // begin() returns 1 (true) on success, 0 on failure
        if (!m_imu.begin(BOSCH_ACCELEROMETER_ONLY)) return false;
        m_imu.setContinuousMode();
        Wire1.setClock(400000);
        return true;
    }

    uint32_t getMaxSampleRateHz() const override { return 100; }

    virtual const std::vector<Property>& getProperties() const override {
        static const std::vector<Property> properties = {// Accelerometer axes (±4g default)
                                                         {"acceleration_x", "aX", "g", "±1%", -4.0f, 4.0f},
                                                         {"acceleration_y", "aY", "g", "±1%", -4.0f, 4.0f},
                                                         {"acceleration_z", "aZ", "g", "±1%", -4.0f, 4.0f},

                                                         // Gyroscope axes (±2000dps default)
                                                         {"gyroscope_x", "gX", "dps", "±1%", -2000.0f, 2000.0f},
                                                         {"gyroscope_y", "gY", "dps", "±1%", -2000.0f, 2000.0f},
                                                         {"gyroscope_z", "gZ", "dps", "±1%", -2000.0f, 2000.0f},

                                                         // Temperature
                                                         {"temperature", "temp", "°C", "±2.5%", -40.0f, 85.0f}};
        return properties;
    }

  private:
    BoschSensorClass m_imu;
};
} // namespace Core2Client
