#pragma once
#include "units/unit.h"
#include <vector>

namespace Core2Client {
class SensorRegistry {
  public:
    static void gatherConnectedSensors();
    static void gatherDataLoop();
    static bool sensorsDiscovered();
    static const std::vector<Unit*>& getConnectedUnits();
};
} // namespace Core2Client
