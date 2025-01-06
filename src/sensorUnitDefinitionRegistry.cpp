#include "sensorUnitDefinitionRegistry.h"
#include "units/IMU_ext.h"
#include "units/IMU_int.h"
#include "units/IMUPRO.h"
#include "units/ENV3.h"

namespace Core2Client {

SensorUnitDefinitionRegistry::SensorUnitDefinitionRegistry() {
    // Register supported sensor units
    m_sensorUnitDefinitionRegistry.push_back(std::unique_ptr<UnitDefinitionBase>(new IMU_extDefinition()));
    m_sensorUnitDefinitionRegistry.push_back(std::unique_ptr<UnitDefinitionBase>(new IMU_intDefinition()));
    //m_sensorUnitDefinitionRegistry.push_back(std::unique_ptr<UnitDefinitionBase>(new IMUPRODefinition()));
    m_sensorUnitDefinitionRegistry.push_back(std::unique_ptr<UnitDefinitionBase>(new ENV3Definition()));
}

const std::vector<std::unique_ptr<UnitDefinitionBase>>& SensorUnitDefinitionRegistry::getRegisteredUnitDefinitions() const {
    return m_sensorUnitDefinitionRegistry;
}


} // namespace Core2Client