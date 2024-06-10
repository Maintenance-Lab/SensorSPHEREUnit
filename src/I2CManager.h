#pragma once

#include "ClosedCube_TCA9548A.h"
#include <Wire.h>
#include <vector>
#include <map>

namespace Core2Client {
#define TCA9548A_I2C_ADDRESS 0x70

class I2CManager {
    public:
        SensorUnitDefinitionRegistry sensorRegistry;

        void discoverAllPeripherals();

        Unit identifySensorUnit(std::vector<Sensor> sensors);
        std::vector<Unit> discoverUnits();
        std::vector<Sensor> discoverSensors();
        std::vector<uint8_t> discoverActiveAddresses(uint8_t startAddress = 0x00, uint8_t endAddress = 0x7F);

        // std::vector<uint8_t> discoverSensors();
        // std::map<uint8_t, std::vector<uint8_t>> discoverSensorsOnMultiplexer();
        // std::map<uint8_t, std::vector<uint8_t>> discoverActiveAddressesOnMultiplexer(uint8_t startChannel = 0, uint8_t endChannel = TCA9548A_MAX_CHANNELS);
    private:
        ClosedCube::Wired::TCA9548A m_multiplexer;

};

} // namespace Core2Client