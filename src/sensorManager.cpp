#include "sensorManager.h"
#include "sensorRegistry.h"
#include "logging.h"
#include "client.h"

namespace Core2Client {
#define TCA9548A_I2C_ADDRESS 0x70 // Adjust this value based on your TCA9548A's actual I2C address

bool SensorManager::getIsUsingMultiplexer() const { return isUsingMultiplexer; }

void SensorManager::discoverAndRegisterSensors() {
    connectedSensors.clear();

    PaHUB tca(0x70);
    isUsingMultiplexer = tca.testConnection();
    LOG("IsUsingMultiplexer: ");
    LOGLN(isUsingMultiplexer);

    if (isUsingMultiplexer) {
        for (uint8_t channel = 0; channel < TCA9548A_MAX_CHANNELS; channel++) {
            if (multiplexer.selectChannel(channel) == 0) {
                detectI2CSensors(channel);
            }
        }
    } else {
        detectI2CSensors(0);
    }
    serialPrintAvailableSensors();
}

std::vector<std::string> SensorManager::getSensorNames() {
    std::vector<std::string> names;
    for (const auto& sensor : connectedSensors) {
        std::string name = sensor->getName();
        if (sensor->getChannel() != 0) {
            name += ":" + std::to_string(sensor->getChannel());
        }
        names.push_back(name);
    }
    return names;
}

void SensorManager::detectI2CSensors(uint8_t channel) {
    for (uint8_t address = 0x01; address < 0x7F; address++) {
        Wire.beginTransmission(address);
        if (Wire.endTransmission() == 0) {
            LOG("Detected sensor at address 0x");
            LOGLN(address, HEX);
            auto sensor = sensorRegistry.createSensorFromAddress(address, channel);
            if (sensor != nullptr) {
                connectedSensors.push_back(std::move(sensor));
            }
        }
    }
}

void SensorManager::serialPrintAvailableSensors() {
    if (connectedSensors.empty()) {
        LOGLN("No sensors detected");
        return;
    }

    LOGLN("Available sensors:");
    for (const auto& sensor : connectedSensors) {
        LOG("Sensor address: 0x");
        LOG(sensor->m_address, HEX);
        LOG(" Sensor channel: ");
        LOG(sensor->m_channel);
        LOG(" Sensor name: ");
        LOGLN(sensor->getName().c_str());
    }
}

} // namespace Core2Client
