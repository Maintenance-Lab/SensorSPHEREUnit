#pragma once

#include <Arduino.h>
#include <vector>
#include "configuration/property.h"

namespace Core2Client {
class Unit;

class Sensor {
  private:
    Unit* m_unit;

  public:
    Sensor(Unit* unit) : m_unit(unit) {}
    // virtual ~Sensor() = default;

    virtual const String getName() const = 0;
    virtual uint8_t getAddress() const = 0;

    virtual bool testConnection() = 0;
    virtual void gatherData() = 0;

    Unit* getUnit() const { return m_unit; }
};
} // namespace Core2Client