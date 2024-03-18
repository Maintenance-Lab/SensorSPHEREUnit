#pragma once

#include "sensor.h"
#include "ClosedCube_SHT31D.h"

class SHT30 : public Sensor {
private:
  ClosedCube_SHT31D device;

public:
  SHT30(uint8_t address, uint8_t channel = 0);
  ~SHT30() override;

  std::string getName() const override;
  bool testConnection() override;
};
