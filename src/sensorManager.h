#pragma once

#include "ClosedCube_TCA9548A.h"
#include "sensor.h"
#include "sensorUnitDefinitionRegistry.h"
#include "utils/periodicExecutor.h"
#include <memory>
#include <string>
#include <vector>
#include <Wire.h>

namespace Core2Client {
#define TCA9548A_I2C_ADDRESS 0x70

class SensorManager {
  private:
    SensorUnitDefinitionRegistry m_sensorRegistry;
    ClosedCube::Wired::TCA9548A m_multiplexer;
    bool m_isUsingMultiplexer;
    std::vector<std::unique_ptr<Unit>> m_connectedUnits;

    void detectI2CSensors(uint8_t channel, TwoWire wire);
    void serialPrintAvailableSensors();

  public:
    int count = 0;
    PeriodicExecutor pe;
    //PeriodicExecutor timer;

    // TODO: define own functionality for multiplexer (TCA9548A) in PaHUB
    SensorManager()
        : m_multiplexer(TCA9548A_I2C_ADDRESS), m_isUsingMultiplexer(false), pe(10, [this]() { gatherData(); })/*, timer(1000, [this] {Serial.println(count); count = 0;})*/ {}

    void discoverAndRegisterSensors();
    bool getIsUsingMultiplexer() const;
    //void searchForSensorWithAddress(uint8_t address);
    void gatherDataLoop();
    void gatherData();
    const std::vector<std::unique_ptr<Unit>>& getConnectedUnits() const { return m_connectedUnits; }
};

} // namespace Core2Client