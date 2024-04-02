#pragma once
#include "./sensors/PaHUB.h"
#include "./sensors/QMP6988.h"
#include "./sensors/SHT30.h"
#include "./sensors/MPU6886.h"
#include "sensor.h"
#include <functional>
#include <map>
#include <memory>
#include <vector>

namespace Core2Client {

using SensorFactory = std::function<std::unique_ptr<Sensor>(uint8_t chan)>;

class SensorRegistry {
  public:
    // Define sensor addresses as for type safety and inlining
    // uint8_t VL53L0X_SENSOR_ADDRESS = 0x29;
    // uint8_t BH1750FVI_SENSOR_ADDRESS = 0x23;
    // uint8_t MLX90640_SENSOR_ADDRESS = 0x33;
    uint8_t SHT30_SENSOR_ADDRESS = 0x44; // Same module as QMP6988
    uint8_t MPU6886_SENSOR_ADDRESS = 0x68;
    uint8_t QMP6988_SENSOR_ADDRESS = 0x70; // Same module as SHT30
    // uint8_t AXP192_SENSOR_ADDRESS = 0x34;
    // uint8_t TCA9548A_I2C_SENSOR_ADDRESS = 0x70;
    // uint8_t UNK2_SENSOR_ADDRESS = 0x38;
    // uint8_t UNK3_SENSOR_ADDRESS = 0x51;

    void initialize();

    void registerFactory(uint8_t address, SensorFactory factory);

    std::map<uint8_t, std::vector<SensorFactory>>& getRegistry();

    std::unique_ptr<Sensor> createSensorFromAddress(uint8_t address, uint8_t chan);

    template <typename SensorType> void registerSensor(uint8_t address) {
        registerFactory(address, [address](uint8_t chan) -> std::unique_ptr<Sensor> {
            return std::unique_ptr<Sensor>(new SensorType(address, chan));
        });
    }

  private:
    std::map<uint8_t, std::vector<SensorFactory>> m_registry;
};
} // namespace Core2Client