#pragma once
#include "unit.h"
#include "utils/logging.h"
#include <functional>
#include <map>
#include <memory>
#include <sensors/sensor.h>

/*
namespace Core2Client {
class Unit;
using SensorFactory = std::function<std::unique_ptr<Sensor>(Unit* unit)>;

class UnitDefinitionBase {
  protected:
    std::map<uint8_t, std::vector<SensorFactory>> m_sensorFactories;

  public:
    virtual std::unique_ptr<Unit> create() const = 0;
    const std::map<uint8_t, std::vector<SensorFactory>>& getSensorFactories() const { return m_sensorFactories; }

    virtual const String getManufacturer() const = 0;
    virtual const String getModel() const = 0;
};

template <typename T> class UnitDefinition : public UnitDefinitionBase {
  protected:
    void registerFactory(uint8_t address, SensorFactory factory) { m_sensorFactories[address].push_back(factory); }

    template <typename SensorType> void registerSensor(uint8_t address) {
        registerFactory(address, [address](Unit* unit) -> std::unique_ptr<Sensor> {
            return std::unique_ptr<Sensor>(new SensorType(unit));
        });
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
                unit->getSensors().push_back(std::move(factory(unit.get())));
            }
        }
        return std::move(unit);
    }
};
} // namespace Core2Client
*/