#pragma once

#include <Arduino.h>
#include <vector>
#include <memory>
#include "../sensors/sensor.h"

namespace Core2Client {

  class Unit {
    public:
      Unit(const String& manufacturer, const String& model)
          : m_manufacturer(manufacturer), m_model(model) {}
      
      virtual ~Unit() = default;

      String getManufacturer() const {
        return m_manufacturer;
      }

      String getModel() const {
        return m_model;
      }

      void registerSensor(std::unique_ptr<Sensor> sensor) {
        sensors.push_back(std::move(sensor));
      }

      const std::vector<std::unique_ptr<Sensor>>& getSensors() const {
        return sensors;
      }

    private:
      const String m_manufacturer;
      const String m_model;
      std::vector<std::unique_ptr<Sensor>> sensors;

  };
} // namespace Core2Client