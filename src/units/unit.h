#pragma once

#include "configuration/property.h"
#include "sensors/sensor.h"
#include <Arduino.h>
#include <memory>
#include <vector>

namespace Core2Client {

struct LiveMeasurement {
    String sensorType;
    uint32_t timestamp = 0;
    float values[7] = {0};
    size_t valueCount = 0;
    bool valid = false;
};

class Unit {
  public:
    virtual ~Unit() = default;

    virtual const String getManufacturer() const = 0;
    virtual const String getModel() const = 0;
    virtual const String getDisplayName() const { return getModel(); }

    virtual void gatherData() = 0;
    virtual bool readLiveMeasurement(LiveMeasurement& measurement) {
        measurement = LiveMeasurement();
        return false;
    }
    virtual bool testSensorConnection() = 0;
    virtual uint32_t getMaxSampleRateHz() const { return 10; }
    // Rate (Hz) at which gatherData() is about to be called; 0 = unknown / as
    // fast as possible. Units slower than the caller can use it to decimate.
    virtual void setSamplingRate(uint32_t callRateHz) { (void)callRateHz; }

    // Properties define the characteristics of the sensor and are constant
    // across all instances of the sensor. The configuration is specific to the instance and specified by the user.
    virtual const std::vector<Property>& getProperties() const = 0;
    std::vector<Property>& getConfiguration() { return m_configuration; }

    virtual void initializeConfiguration() {
        m_configuration.clear();
        for (const auto& property : getProperties()) {
            m_configuration.push_back(property);
        }
    }

  protected:
    // We used to have a vector of sensor objects, but this just makes things more complicated
    // we access sensors through the unit directly.
    // std::vector<std::unique_ptr<Sensor>> m_sensors;
    std::vector<Property> m_configuration;
};
} // namespace Core2Client
