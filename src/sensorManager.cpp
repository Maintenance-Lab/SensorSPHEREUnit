#include "sensorManager.h"
#include "core2client.h"
#include "mediators/PaHUB.h"
#include "utils/executionTimer.h"
#include "utils/logging.h"
#include "utils/periodicExecutor.h"


namespace Core2Client {
#define TCA9548A_I2C_ADDRESS 0x70

bool SensorManager::getIsUsingMultiplexer() const { return m_isUsingMultiplexer; }

void SensorManager::searchForSensorWithAddress(uint8_t address) {
    for (const auto& sensor : m_sensors) {
        if (sensor->getAddress() == address) {
            LOG("Sensor with address 0x");
            LOG(address, HEX);
            LOGLN(" found:");
            LOG("Sensor name: ");
            LOGLN(sensor->getName().c_str());
            return;
        }
    }
}

void SensorManager::discoverAndRegisterSensors() {
    // m_connectedSensors.clear(); // Clear registery of sensors before discovering new ones
    //
    //// Try to connect to the multiplexer
    // PaHUB tca(0x70);
    // m_isUsingMultiplexer = tca.testConnection();
    // LOG("IsUsingMultiplexer: ");
    // LOGLN(m_isUsingMultiplexer);
    //
    // if (m_isUsingMultiplexer) {
    //    // If multiplexer is detected, scan all channels of the multiplexer
    //    for (uint8_t channel = 0; channel < TCA9548A_MAX_CHANNELS; channel++) {
    //        // Go through all channels of the multiplexer
    //        if (m_multiplexer.selectChannel(channel) == 0) {
    //            detectI2CSensors(channel); // Detect sensor per channel
    //        }
    //    }
    //} else {
    //    // If no multiplexer is detected scan only channel 0
    //    detectI2CSensors(0);
    //}
    // serialPrintAvailableSensors();
}

void SensorManager::detectI2CSensors(uint8_t channel) {
    // for (uint8_t address = 0x00; address < 0x7F; address++) {
    //    Wire.beginTransmission(address);
    //    if (Wire.endTransmission() == 0) {
    //        LOG("Detected sensor at address 0x");
    //        LOGLN(address, HEX);
    //        auto sensor = m_sensorRegistry.createSensorFromAddress(address, channel);
    //        if (sensor != nullptr) {
    //            m_connectedSensors.push_back(std::move(sensor));
    //        }
    //    }
    //}
}

void SensorManager::serialPrintAvailableSensors() {
    if (m_connectedSensors.empty()) {
        LOGLN("No sensors detected");
        return;
    }

    LOGLN("Available sensors:");
    for (const auto& sensor : m_connectedSensors) {
        LOG("Sensor address: 0x");
        LOG(sensor->getAddress(), HEX);
        LOG("Sensor channel: ");
        LOG("unk");
        // LOG(sensor->m_channel);
        LOG("Sensor name: ");
        LOGLN(sensor->getName().c_str());
    }
}

void SensorManager::gatherDataLoop() { pe.update(); }

struct MultiplexerSensor {
    uint8_t channel;
    Sensor* sensor;
};

std::vector<MultiplexerSensor> multiplexerSensors;
Sensor* sensor;

void SensorManager::gatherData() {
    //for (auto& sensor : m_connectedSensors) {
    //    if (m_isUsingMultiplexer) {
    //        if (m_multiplexer.selectChannel(sensor->getChannel()) == 0) { // Switching channel takes 1 ms
    //            sensor->gatherDataLoop();
    //        }
    //    } else {
    //        sensor->gatherDataLoop();
    //    }
    //}
}
} // namespace Core2Client
