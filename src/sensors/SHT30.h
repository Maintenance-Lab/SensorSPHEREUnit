#pragma once

#include "sensor.h"

namespace Core2Client {

  class SHT30 : public Sensor {
    public:
      SHT30() : Sensor() {}

      String getName() const override {
          return "SHT30";
      }

      uint8_t getAddress() const override {
          return 0x44;
      }
  };
} // namespace Core2Client