#pragma once

#include "configuration/property.h"
#include "sensors/sensor.h"
#include <Arduino.h>
#include <memory>
#include <vector>

namespace Core2Client {

class Unit {
  public:
    virtual ~Unit() = default;

    virtual const String getManufacturer() const = 0;
    virtual const String getModel() const = 0;

    virtual void gatherData() = 0;
    virtual bool testSensorConnection() = 0;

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