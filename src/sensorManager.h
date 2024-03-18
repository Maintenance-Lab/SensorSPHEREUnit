#pragma once

#include "ClosedCube_TCA9548A.h"
#include "sensor.h"
#include "sensorRegistry.h"
#include <vector>
#include <string>
#include <memory>

namespace Core2Client {
#define TCA9548A_I2C_ADDRESS 0x70

class SensorManager {
public:
    // TODO: define own functionality for multiplexer (TCA9548A) in PaHUB
    SensorManager() : multiplexer(TCA9548A_I2C_ADDRESS), isUsingMultiplexer(false) {
        sensorRegistry.initialize();
     }

    void discoverAndRegisterSensors();
    bool getIsUsingMultiplexer() const;
    std::vector<std::string> getSensorNames();

private:
    SensorRegistry sensorRegistry;
    ClosedCube::Wired::TCA9548A multiplexer;
    bool isUsingMultiplexer;
    std::vector<std::unique_ptr<Sensor>> connectedSensors;

    void detectI2CSensors(uint8_t channel);
    void serialPrintAvailableSensors();
};

} // namespace Core2Client