#include "sensorRegistry.h"

namespace Core2Client {

// std::map<uint8_t, std::vector<SensorFactory>>& SensorRegistry::getRegistry() { return m_registry; }

SensorRegistry::SensorRegistry() {
    // Register supported sensors
    supportedSensorTypes.push_back(SHT30());
    supportedSensorTypes.push_back(QMP6988());
    supportedSensorTypes.push_back(MPU6886());

    // Register supported sensor units
    supportedUnitTypes.push_back(IMU());
    supportedUnitTypes.push_back(ENV3());
}

std::vector<Sensor> SensorRegistry::getSupportedSensorTypes() const {
    return supportedSensorTypes;
}

std::vector<Unit> SensorRegistry::getSupportedUnitTypes() const {
    return supportedUnitTypes;
}














// std::vector<std::type_index> SensorRegistry::getSupportedSensorTypes() const {
//     return supportedSensorTypes;
// }

// std::vector<std::type_index> SensorRegistry::getSupportedUnitTypes() const {
//     return supportedUnitTypes;
// }


// void SensorRegistry::registerFactory(uint8_t address, SensorFactory factory) {
//     getRegistry()[address].push_back(factory);
// }

// std::vector<Sensor::Factory> SensorRegistry::getSupportedSensorFactories() const {
//     return supportedSensorFactories;
// }
// std::vector<Sensor> SensorRegistry::getSupportedSensors() {
//     return supportedSensors;
// }

// implement getRegistry() and registerFactory() as static methods
// std::map<uint8_t, std::vector<SensorFactory>>& SensorRegistry::getRegistry() {
//     static std::map<uint8_t, std::vector<SensorFactory>> registry;
//     return registry;
// }

// std::unique_ptr<Sensor> SensorRegistry::createSensorFromAddress(uint8_t address, uint8_t chan) {
//     auto it = getRegistry().find(address);
//     if (it != getRegistry().end()) {
//         for (auto& factory : it->second) {
//             auto sensor = factory(chan);
//             if (sensor->testConnection()) {
//                 return sensor;
//             }
//         }
//     }
//     return nullptr;
// }
} // namespace Core2Client