#pragma once

#include "../sensors/sensor.h"
#include <Arduino.h>
#include <memory>
#include <vector>

namespace Core2Client {

class Unit {
  private:
    std::map<uint8_t, std::vector<SensorFactory>> m_sensorFactories;
    std::vector<std::unique_ptr<Sensor>> m_sensors;

  public:
    virtual ~Unit() = default;

    virtual const String getManufacturer() const = 0;
    virtual const String getModel() const = 0;

    std::vector<std::unique_ptr<Sensor>>& getSensors() { return m_sensors; }
};
} // namespace Core2Client