#pragma once

#include "units/unitDefinition.h"
#include <vector>
#include <memory>
#include "units/unit.h"

namespace Core2Client {

class SensorUnitDefinitionRegistry {
  private:
    std::vector<std::unique_ptr<UnitDefinition<Unit>>> m_sensorUnitDefinitionRegistry;

  public:
    SensorUnitDefinitionRegistry();

    std::vector<std::unique_ptr<UnitDefinition<Unit>>> getRegisteredUnitDefinitions() const;
};
} // namespace Core2Client