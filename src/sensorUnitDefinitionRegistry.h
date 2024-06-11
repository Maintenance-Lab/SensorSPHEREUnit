#pragma once

#include "units/unitDefinition.h"
#include <vector>
#include <memory>
#include "units/unit.h"

namespace Core2Client {

class SensorUnitDefinitionRegistry {
  private:
    std::vector<std::unique_ptr<UnitDefinitionBase>> m_sensorUnitDefinitionRegistry;

  public:
    SensorUnitDefinitionRegistry();

    const std::vector<std::unique_ptr<UnitDefinitionBase>>& getRegisteredUnitDefinitions() const;
};
} // namespace Core2Client