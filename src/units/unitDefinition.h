#pragma once
#include <functional>
#include <memory>
#include <sensors/sensor.h>
#include "unit.h"
#include <map>

namespace Core2Client {

class UnitDefinitionBase {
  public:
    virtual std::unique_ptr<Unit> create() const = 0;
};

template <typename T> 
class UnitDefinition : public UnitDefinitionBase {
  private:
    using SensorFactory = std::function<std::unique_ptr<Sensor>()>;

    std::map<uint8_t, std::vector<SensorFactory>> m_sensorFactories;

  protected:
    void registerFactory(uint8_t address, SensorFactory factory) { m_sensorFactories[address].push_back(factory); }

    template <typename SensorType> void registerSensor(uint8_t address) {
        registerFactory(address,
                        [address]() -> std::unique_ptr<Sensor> { return std::unique_ptr<Sensor>(new SensorType()); });
    }

  public:
    UnitDefinition() = default;
    virtual ~UnitDefinition() = default;

    std::unique_ptr<Unit> create() const {
        std::unique_ptr<T> unit = std::unique_ptr<T>(new T());
        for (auto it = m_sensorFactories.begin(); it != m_sensorFactories.end(); ++it) {
            auto& address = it->first;
            auto& factories = it->second;
            for (auto& factory : factories) {
                unit->getSensors().push_back(factory());
            }
        }
        return unit;
    }
};
} // namespace Core2Client