#include "MPU6886.h"
#include <Wire.h>

namespace Core2Client {

MPU6886::MPU6886(uint8_t address, uint8_t channel) : Sensor(address, channel) {}
MPU6886::MPU6886(uint8_t address) : Sensor(address) {}

MPU6886::~MPU6886() {}

std::string MPU6886::getName() const { return "MPU6886"; }

bool MPU6886::testConnection() {
    Wire.beginTransmission(m_address);
    Wire.write(WHO_AM_I_REG); // Request the WHO_AM_I register
    if (Wire.endTransmission(false) == 0 && Wire.requestFrom(m_address, (uint8_t)1) == 1) {
        uint8_t whoAmI = Wire.read();
        return whoAmI == WHO_AM_I_VALUE; // Check if the read value matches the expected value
    }
    return false; // Communication failure or wrong device
}
} // namespace Core2Client