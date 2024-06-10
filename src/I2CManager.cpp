#include "I2CManager.h"
#include "core2client.h"
#include "sensorRegistry.h"
#include "utils/executionTimer.h"
#include "utils/logging.h"
#include "utils/periodicExecutor.h"
#include "units/unit.h"
#include "units/IMU.h"
#include "mediators/PaHUB.h"

namespace Core2Client {

    I2CManager::I2CManager() {
        sensorRegistry = SensorUnitDefinitionRegistry();        
    }    

    // public
    void I2CManager::discoverAllPeripherals(){
        PaHUB tca(0x70);
        // if (tca.testConnection()) {
            // Multiplexer configuration
            // discoverActiveAddressesOnMultiplexer();
            // std::map<unit8_t, std::vector<Sensor>> activeAddressesPerChannel = discoverActiveAddressesOnMultiplexer();
            // std::map<uint8_t, std::vector<uint8_t>> activeAddressesPerChannel = discoverActiveAddressesOnMultiplexer();
        // } else {
            // Single unit configuration
            // std::vector<Sensor> sensors = discoverSensors();
            // std::vector<uint8_t> activeAddresses = discoverActiveAddresses();
            // std::vector<Unit> sensorUnits = identifySensorUnit(activeAddresses);
        // }



        // Identify sensor UNIT based on sensors

        // std::vector<Sensor> sensors = discoverSensors();

        // IMU imu;
        // imu.testSensors();
    }

    // Units (level 3)
    std::vector<Unit> I2CManager::discoverUnits() {
        // 1. Retreive all detected sensors
        std::vector<Sensor> detectedSensors = discoverSensors();

        // 2. Retreive all supported units
        std::vector<Unit> supportedUnitTypes = sensorRegistry.getSupportedUnitTypes();

        // ------------ FIND UNIT MATCH ------------
        for (auto const &detectedSensor : detectedSensors) {
            // MPU6886 found
            for (auto const &supportedUnitType : supportedUnitTypes) {
                // get sensors of supported type
                std::vector<Sensor> unitsSensors = supportedUnitType.getSensors();

                // Match supported unit type with detected sensor
                bool match = true;
                for (auto const &unitsSensor : unitsSensors) {
                    if (unitsSensor.getAddress() != detectedSensor.getAddress()) {
                        match = false;
                        break;
                    }
                }
                

                if (supportedUnitType.getAddress() == detectedSensor.getAddress()) {
                    // Create unit
                    std::unique_ptr<Unit> unit = std::make_unique<Unit>(detectedSensor.getAddress());
                    // Add sensor to unit
                    unit->addSensor(detectedSensor);
                }
            }
        }



        // ------------ FIND UNIT MATCH ------------





        // // 3. Creat list of supported units with the number of sensors they include
        // // sorting list structure: number, unit 
        // std::vector<std::pair<int, std::type_index>> supportedUnits;
        // for (auto const &supportedUnitType : supportedUnitTypes) {
        //     // 4. Count the number of sensors that are supported by the unit
        //     int sensorCount = 0;
        //     supportedUnits.push_back(std::make_pair(0, supportedUnitType));
        // }


        // Identify a single unit based on detected sensors
    }
    
    // std::vector<Unit> I2CManager::identifySensorUnit() {

    // Sensors (level 2)
    std::vector<Sensor> I2CManager::discoverSensors() {
        // Discover active addresses on the I2C bus
        std::vector<uint8_t> activeAddresses = discoverActiveAddresses();

        // Get supported sensor types
        // std::vector<std::type_index> supportedSensorTypes = sensorRegistry.getSupportedSensorTypes();
        std::vector<Sensor> supportedSensorTypes = sensorRegistry.getSupportedSensorTypes();

        // Identify sensors based on active addresses
        std::vector<std::unique_ptr<Sensor>> discoveredSensors;
        for (auto const &supportedSensorType : supportedSensorTypes) {
            for (uint8_t activeAddress : activeAddresses) {
                // Match supported sensor type with active address
                if (supportedSensorType.getAddress() == activeAddress) {
                    discoveredSensors.push_back(supportedSensorType.clone());
                }
            }
        }
    }
    
    // Addresses (level 1)
    std::vector<uint8_t> I2CManager::discoverActiveAddresses(uint8_t startAddress, uint8_t endAddress) {
        std::vector<uint8_t> activeAddresses;
        for (uint8_t address = startAddress; address < endAddress; address++) {
            
            // Check for successful transmission (status code 0)
            Wire.beginTransmission(address);
            if (Wire.endTransmission() == 0) { 
                activeAddresses.push_back(address);
            }
        }
        return activeAddresses;
    }

    // std::map<uint8_t, std::vector<uint8_t>> I2CManager::discoverActiveAddressesOnMultiplexer(uint8_t startChannel = 0, uint8_t endChannel = TCA9548A_MAX_CHANNELS) {
    //     std::map<uint8_t, std::vector<uint8_t>> activeAddressesPerChannel;

    //     // Go through all channels of the multiplexer
    //     for (uint8_t channel = startChannel; channel < endChannel; channel++) {
    //         // Change channel (status code 0 = success)
    //         if (m_multiplexer.selectChannel(channel) == 0) {
    //             std::vector<uint8_t> activeAddresses = discoverActiveAddresses();
    //             if (!activeAddresses.empty()) {
    //                 activeAddressesPerChannel[channel] = activeAddresses;                
    //             }
    //         }
    //     }
    // }
    // private


    // void UnitManager::testActiveI2CAddresses(bool usingMultiplexer) {
    //     if (usingMultiplexer) {
    //         for (uint8_t channel = 0; channel < TCA9548A_MAX_CHANNELS; channel++) {
    //             if (m_multiplexer.selectChannel(channel) == 0) {
    //                 detectI2CUnits();
    //             }
    //         }
    //     } else {
    //         detectI2CUnits();
    //     }
    // }

    // void UnitManager::testMultiplexerConnection() {
    //     m_isUsingMultiplexer = m_multiplexer.testConnection();
    // }

    // void UnitManager::testMultiplexerChannels() {
    //     for (uint8_t channel = 0; channel < TCA9548A_MAX_CHANNELS; channel++) {
    //         if (m_multiplexer.selectChannel(channel) == 0) {
    //             detectI2CUnits();
    //         }
    //     }
    // }

    // void UnitManager::testI2CAddress(uint8_t address, uint8_t channel) {



    //     Wire.beginTransmission(address);
    //     if (Wire.endTransmission() == 0) {
    //         auto unit = m_unitRegistry.createUnitFromAddress(address);
    //         if (unit != nullptr) {
    //             m_connectedUnits.push_back(std::move(unit));
    //         }
    //     }
    // }



} // namespace Core2Client
