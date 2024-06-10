#pragma once

#include "ClosedCube_TCA9548A.h"
#include "sensor.h"
#include "sensorRegistry.h"
#include <memory>
#include <string>
#include <vector>
#include "utils/periodicExecutor.h"

namespace Core2Client {
#define TCA9548A_I2C_ADDRESS 0x70

class SensorManager {
  public:
    PeriodicExecutor pe;

    // TODO: define own functionality for multiplexer (TCA9548A) in PaHUB
    SensorManager()
        : m_multiplexer(TCA9548A_I2C_ADDRESS), m_isUsingMultiplexer(false), pe(100, [this]() { gatherData(); }) {
        m_sensorRegistry.initialize();
    }

    void discoverAndRegisterSensors();
    bool getIsUsingMultiplexer() const;
    void searchForSensorWithAddress(uint8_t address);
    void gatherDataLoop();
    void gatherData();
    const std::vector<std::unique_ptr<Sensor>>& getConnectedSensors() const { return m_connectedSensors; }

  private:
    std::vector<std::unique_ptr<Sensor>> m_sensors; // Store sensors directly in SensorManager

    SensorUnitDefinitionRegistry m_sensorRegistry;
    ClosedCube::Wired::TCA9548A m_multiplexer;
    bool m_isUsingMultiplexer;
    std::vector<std::unique_ptr<Sensor>> m_connectedSensors;

    void detectI2CSensors(uint8_t channel);
    void serialPrintAvailableSensors();
};

} // namespace Core2Client