#include "VL53L0X.h"
#include <Wire.h>

namespace Core2Client {

/**
 * @name VL53L0X
 */

VL53L0X::VL53L0X(uint8_t address, uint8_t channel) : Sensor(address, channel) {}
VL53L0X::VL53L0X(uint8_t address) : Sensor(address) {}

VL53L0X::~VL53L0X() {}

std::string VL53L0X::getName() const { return "TOF VL53L0X"; }

bool VL53L0X::testConnection() {
    return lox.begin();
}
} // namespace Core2Client