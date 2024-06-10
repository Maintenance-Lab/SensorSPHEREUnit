#pragma once

#include "sensor.h"

namespace Core2Client {

class SHT30 : public Sensor {
  public:
    static constexpr uint8_t ADDRESS = 0x44;
    SHT30() : Sensor() {}

    const String getName() const override { return "SHT30"; }

    uint8_t getAddress() const override { return ADDRESS; }
  };
} // namespace Core2Client