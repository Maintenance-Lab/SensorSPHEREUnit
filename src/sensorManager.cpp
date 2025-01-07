#include "sensorManager.h"
#include "core2client.h"
#include "mediators/PaHUB.h"
#include "utils/executionTimer.h"
#include "utils/logging.h"
#include "utils/periodicExecutor.h"
#include <Wire.h>
/*
namespace Core2Client {
#define TCA9548A_I2C_ADDRESS 0x70

bool SensorManager::getIsUsingMultiplexer() const { return m_isUsingMultiplexer; }

void discoverActiveAddresses(uint8_t startAddress, uint8_t endAddress) {
    for (uint8_t address = startAddress; address < endAddress; address++) {

        // Check for successful transmission (status code 0)
        Wire.beginTransmission(address);
        if (Wire.endTransmission() == 0) {
            LOG("Detected sensor at address 0x");
            LOGLN(address, HEX);
        }
    }
}

void SensorManager::discoverAndRegisterSensors() {
    m_connectedUnits.clear(); // Clear registery of sensor units before discovering new ones
    PaHUB tca(nullptr);
    m_isUsingMultiplexer = tca.testConnection();
    LOG("IsUsingMultiplexer: ");
    LOGLN(m_isUsingMultiplexer);
    //discoverActiveAddresses(0, 127);
    if (m_isUsingMultiplexer) {
        for (uint8_t channel = 0; channel < TCA9548A_MAX_CHANNELS; channel++) {
            if (m_multiplexer.selectChannel(channel) == 0) {
                detectI2CSensors(channel, Wire);
                detectI2CSensors(channel, Wire1);
            }
        }
    } else {
        detectI2CSensors(0, Wire);
        detectI2CSensors(0, Wire1);
    }
    serialPrintAvailableSensors();
}

void SensorManager::detectI2CSensors(uint8_t channel, TwoWire wire) {
    for (const auto& unitDefinition : m_sensorRegistry.getRegisteredUnitDefinitions()) {
        LOGLN(unitDefinition->getModel().c_str());
        bool allAddressesDetected = true;
        for (const auto& sensorDefinition : unitDefinition->getSensorFactories()) {
            const uint8_t& address = sensorDefinition.first;
            const std::vector<SensorFactory>& factories = sensorDefinition.second;

            wire.beginTransmission(address);
            if (wire.endTransmission() != 0) {
                allAddressesDetected = false;
            }
        }
        LOG(unitDefinition->getModel().c_str());
        LOGLN(allAddressesDetected ? " detected" : " not detected");
        if (allAddressesDetected) {
            std::unique_ptr<Unit> unit = unitDefinition->create();
            if (unit->testSensorConnection()) {
                m_connectedUnits.push_back(std::move(unit));
            }
        }
    }
}

void SensorManager::serialPrintAvailableSensors() {
    if (m_connectedUnits.empty()) {
        LOGLN("No sensor units detected");
        return;
    }

    LOGLN("Connected sensor units:");
    for (const auto& unit : m_connectedUnits) {
        LOG("Unit name: ");
        LOG(unit->getModel().c_str());
        LOG(" by ");
        LOGLN(unit->getManufacturer().c_str());
        //for (const auto& sensor : unit->getSensors()) {
        //    LOG("   Sensor name: ");
        //    LOGLN(sensor->getName().c_str());
        //}
    }
}

void SensorManager::gatherDataLoop() {
    pe.update();
    //timer.update();
}

struct MultiplexerSensor {
    uint8_t channel;
    Sensor* sensor;
};

std::vector<MultiplexerSensor> multiplexerSensors;
Sensor* sensor;

void SensorManager::gatherData() {
    count++;
    for (auto& unit : m_connectedUnits) {
        if (m_isUsingMultiplexer) {
            // if (m_multiplexer.selectChannel(sensor->getChannel()) == 0) { // Switching channel takes 1 ms
            //    unit->gatherData();
            //}
        } else {
            unit->gatherData();
        }
    }
}
} // namespace Core2Client
*/