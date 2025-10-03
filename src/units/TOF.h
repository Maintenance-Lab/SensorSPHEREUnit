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

        if ((millis() - lastMeasurementStart) > timeout) { // Just in case we're looping faster than the sensor
            JsonObject measurement = DataStorage::getNewMeasurementObject();
            measurement["sensorType"] = getModel();
            JsonObject ms = measurement.createNestedObject("measurements");
            ms["t"] = millis();
            ms["mm"] = lox.readRangeContinuousMillimeters();
        }
    }

    virtual bool testSensorConnection() override {
        bool success = lox.init();
        if (!success)
            return false;
        timeout = lox.getTimeout();
        lox.startContinuous();
        return true;
    }

    virtual const std::vector<Property>& getProperties() const override {
        static const std::vector<Property> properties = {{"distance", "d", "m", "±3%", 0.3f, 2.0f}};
        return properties;
    }

  private:
    VL53L0X lox = VL53L0X();
    uint32_t lastMeasurementStart = 0;
    uint32_t timeout = 0;
};
} // namespace Core2Client