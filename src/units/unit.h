#pragma once

#include "../sensors/sensor.h"
#include <Arduino.h>
#include <memory>
#include <vector>

namespace Core2Client {

class Unit {
  private:
    std::vector<std::unique_ptr<Sensor>> m_sensors;

  public:
    virtual ~Unit() = default;

    virtual const String getManufacturer() const = 0;
    virtual const String getModel() const = 0;

    std::vector<std::unique_ptr<Sensor>>& getSensors() { return m_sensors; }

    bool testSensorConnection() {
        for (const auto& sensor : m_sensors) {
            if (!sensor->testConnection())
                return false;
        }
        return true;
    }

    void gatherData() {
        for (const auto& sensor : m_sensors) {
            sensor->gatherData();
        }
    }
};
} // namespace Core2Client