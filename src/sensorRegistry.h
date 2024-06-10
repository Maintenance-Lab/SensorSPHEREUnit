#pragma once

#include <functional>
#include <map>
#include <memory>
#include <typeindex>
#include <typeinfo>
#include <vector>

#include "./mediators/PaHUB.h"

// Sensors
#include "./sensors/QMP6988.h"
#include "./sensors/SHT30.h"
#include "./sensors/MPU6886.h"
#include "./sensors/sensor.h"

// Units
#include "./units/IMU.h"
#include "./units/ENV3.h"
#include "./units/unit.h"

namespace Core2Client {

using SensorFactory = std::function<std::unique_ptr<Sensor>(uint8_t chan)>;

class SensorRegistry {
  public:
    SensorRegistry();

    std::vector<Sensor> getSupportedSensorTypes() const;
    std::vector<Unit> getSupportedUnitTypes() const;
    
    // void registerSupportedSensor();
    // void registerSupportedUnit();
    // std::vector<std::type_index> getSupportedSensorTypes() const;
    // std::vector<std::type_index> getSupportedUnitTypes() const;

    // uint8_t getSensorAddress(const std::type_index& type) const;
    // std::vector<Sensor::Factory> getSupportedSensorFactories() const;
  private:
    std::vector<unique_ptr<Sensor>> supportedSensorTypes;
    std::vector<unique_ptr<Unit>> supportedUnitTypes;

    // std::vector<Sensor> supportedSensorTypes;
    // std::vector<Unit> supportedUnitTypes;
    // std::vector<std::type_index> supportedSensorTypes;
    // std::vector<std::type_index> supportedUnitTypes;



    // ---------- OLD CODE ----------


    // std::vector<Sensor::Factory> supportedSensorFactories;

    // Define sensor addresses as for type safety and inlining
    // uint8_t VL53L0X_SENSOR_ADDRESS = 0x29;
    // uint8_t BH1750FVI_SENSOR_ADDRESS = 0x23;
    // uint8_t MLX90640_SENSOR_ADDRESS = 0x33;
    // uint8_t AXP192_SENSOR_ADDRESS = 0x34;
    // uint8_t TCA9548A_I2C_SENSOR_ADDRESS = 0x70;
    // uint8_t UNK2_SENSOR_ADDRESS = 0x38;
    // uint8_t UNK3_SENSOR_ADDRESS = 0x51;
    

    // void registerFactory(uint8_t address, SensorFactory factory);
    // std::map<uint8_t, std::vector<SensorFactory>>& getRegistry();
    // std::unique_ptr<Sensor> createSensorFromAddress(uint8_t address, uint8_t chan);

    // template <typename SensorType> void SensorRegistry::registerSupportedSensor() {
    //   uint8_t address = SensorType::SENSOR_ADDRESS;
    //   registerFactory(address, [address]() -> std::unique_ptr<Sensor> {
    //       return std::make_unique<SensorType>(address);
    //   });
    // }
    // template <typename SensorType> void registerSensor(uint8_t address) {
    //     registerFactory(address, [address](uint8_t chan) -> std::unique_ptr<Sensor> {
    //         return std::unique_ptr<Sensor>(new SensorType(address, chan));
    //     });
    // }

  // private:
  //   std::map<uint8_t, std::vector<SensorFactory>> m_registry;
};
} // namespace Core2Client