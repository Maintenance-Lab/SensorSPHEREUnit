#pragma once

#include <Arduino.h>

namespace Core2Client {

class Sensor {
  public:
    Sensor() = default;
    //virtual ~Sensor() = default;

    virtual const String getName() const = 0;
    virtual uint8_t getAddress() const = 0;

    virtual bool testConnection() = 0;
    virtual void gatherDataLoop() = 0;
};
} // namespace Core2Client