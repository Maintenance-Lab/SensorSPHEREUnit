#include "sensorRegistry.h"
#include "sensors/GPS.h"
#include "sensors/VL53L0X.h"

namespace Core2Client {

std::map<uint8_t, std::vector<SensorFactory>>& SensorRegistry::getRegistry() { return m_registry; }

void SensorRegistry::registerFactory(uint8_t address, SensorFactory factory) {
    getRegistry()[address].push_back(factory);
}

void SensorRegistry::initialize() {
    registerSensor<SHT30>(SHT30::SENSOR_ADDRESS);
    registerSensor<QMP6988>(QMP6988::SENSOR_ADDRESS);
    registerSensor<MPU6886>(MPU6886::SENSOR_ADDRESS);
    registerSensor<VL53L0X>(VL53L0X::SENSOR_ADDRESS);
    registerSensor<GPS>(0);
}

std::unique_ptr<Sensor> SensorRegistry::createSensorFromAddress(uint8_t address, uint8_t chan) {
    auto it = getRegistry().find(address);
    if (it != getRegistry().end()) {
        for (auto& factory : it->second) {
            auto sensor = factory(chan);
            if (sensor->testConnection()) {
                return sensor;
            }
        }
    }
    return nullptr;
}
} // namespace Core2Client