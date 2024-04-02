#pragma once

#include "sensor.h"

namespace Core2Client {
  class MPU6886 : public Sensor {
    public:
      MPU6886(uint8_t address, uint8_t channel);
      MPU6886(uint8_t address);
      ~MPU6886() override;

      std::string getName() const override;
      bool testConnection() override;
  };
} // namespace Core2Client