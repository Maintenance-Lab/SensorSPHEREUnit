#pragma once
#include "VL53L0X.h"
#include "storage/dataStorage.h"
#include "unit.h"
#include "utils/constants.h"
#include <ArduinoJson.h>
#include <utils/logging.h>

namespace Core2Client {

// TOF VL53L0X
class TOF : public Unit {
  public:
    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "Ultrasonic"; }

    virtual void gatherData() override {
        if (!m_configuration[0].isActive) {
            return;
        }

        if ((millis() - lastMeasurementStart) > measurementInterval) {
            LiveMeasurement live;
            if (!readLiveMeasurement(live)) return;
            JsonObject measurement = DataStorage::getNewMeasurementObject();
            measurement["sensorType"] = getModel();
            JsonObject ms = measurement.createNestedObject("measurements");
            ms["t"] = live.timestamp;
            ms["mm"] = live.values[0];
        }
    }

    bool readLiveMeasurement(LiveMeasurement& measurement) override {
        measurement = LiveMeasurement();
        measurement.sensorType = getModel();
        measurement.valueCount = 1;
        measurement.values[0] = lox.readRangeContinuousMillimeters();
        measurement.timestamp = millis();
        measurement.valid = !lox.timeoutOccurred();
        lastMeasurementStart = measurement.timestamp;
        return measurement.valid;
    }

    virtual bool testSensorConnection() override {
        bool success = lox.init();
        if (!success)
            return false;
        lox.setTimeout(100);
        lox.startContinuous();
        return true;
    }
    uint32_t getMaxSampleRateHz() const override { return 20; }

    virtual const std::vector<Property>& getProperties() const override {
        static const std::vector<Property> properties = {{"distance", "d", "m", "±3%", 0.3f, 2.0f}};
        return properties;
    }

  private:
    VL53L0X lox = VL53L0X();
    uint32_t lastMeasurementStart = 0;
    uint32_t measurementInterval = 50;
};
} // namespace Core2Client
