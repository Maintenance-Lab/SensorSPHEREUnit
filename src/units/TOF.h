#pragma once
#include "unit.h"
#include "VL53L0X.h"
#include "utils/constants.h"
#include <utils/logging.h>
#include "storage/dataStorage.h"
#include <ArduinoJson.h>

namespace Core2Client {

// TOF VL53L0X 
class TOF : public Unit {
  public:
    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "Ultrasonic"; }

    virtual void gatherData() override {
        if ((millis() - lastMeasurementStart) > timeout) { // Just in case we're looping faster than the sensor
            JsonObject measurement = DataStorage::getNewMeasurementObject();
            measurement["sensor"] = getModel();
            JsonObject d = measurement.createNestedObject("d");
            d["t"] = millis();
            d["mm"] = lox.readRangeContinuousMillimeters();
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
        static const std::vector<Property> properties = {{"distance", "m", "±3%", 0.3f, 2.0f}};
        return properties;
    }


  private:
    VL53L0X lox = VL53L0X();
    uint32_t lastMeasurementStart = 0;
    uint32_t timeout = 0;
};
} // namespace Core2Client