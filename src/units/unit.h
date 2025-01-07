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

    virtual void gatherData()  = 0;
    virtual bool testSensorConnection() = 0;
};
} // namespace Core2Client