#pragma once

#include "unit.h"
#include "../sensors/SHT30.h"
#include "../sensors/QMP6988.h"

namespace Core2Client {

  class ENV3 : public Unit {
    public:
      ENV3() : Unit("M5Stack", "ENV3") {
        registerSensor(std::unique_ptr<Sensor>(new SHT30()));
        registerSensor(std::unique_ptr<Sensor>(new QMP6988()));
      }
  };
} // namespace Core2Client