#include "sensorRegistry.h"
#include "units/IMU.h"
#include "units/ENV3.h"

namespace Core2Client {

SensorUnitDefinitionRegistry::SensorUnitDefinitionRegistry() {
    // Register supported sensor units
    m_sensorUnitDefinitionRegistry.push_back(std::unique_ptr<UnitDefinitionBase>(new IMUDefinition()));

    m_sensorUnitDefinitionRegistry.push_back(std::unique_ptr<UnitDefinition<Unit>>(new IMUDefinition()));
    m_sensorUnitDefinitionRegistry.push_back(std::unique_ptr<UnitDefinition<Unit>>(new ENV3Definition()));
}

std::vector<std::unique_ptr<UnitDefinition<Unit>>> SensorUnitDefinitionRegistry::getRegisteredUnitDefinitions() const {
    return m_sensorUnitDefinitionRegistry;
}


} // namespace Core2Client