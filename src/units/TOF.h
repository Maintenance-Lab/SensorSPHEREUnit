#pragma once
#include "unit.h"
#include "VL53L0X.h"
#include "utils/constants.h"
#include <utils/logging.h>
#include "dataStorage.h"
#include <ArduinoJson.h>

namespace Core2Client {

// TOF VL53L0X (0 - 2000cm)
class TOF : public Unit {
  public:
    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "Ultrasonic"; }

    virtual void gatherData() override {
        if ((millis() - lastMeasurementStart) > timeout) { // Just in case we're looping faster than the sensor
            JsonDocument doc;
            doc["sensor"] = getModel();
            doc["d"]["t"] = millis();
            doc["d"]["mm"] = lox.readRangeContinuousMillimeters();

            // DataStorage::StoreData(doc);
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

  private:
    VL53L0X lox = VL53L0X();
    uint32_t lastMeasurementStart = 0;
    uint32_t timeout = 0;
};
} // namespace Core2Client