#include "MPU6886.h"

namespace Core2Client {

    MPU6886::MPU6886(uint8_t address, uint8_t channel) : Sensor(address, channel) {}
    MPU6886::MPU6886(uint8_t address) : Sensor(address) {}

    MPU6886::~MPU6886() {}

    std::string MPU6886::getName() const { return "MPU6886"; }

    bool MPU6886::testConnection() { return true; }
} // namespace Core2Client