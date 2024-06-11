#include "VL53L0X.h"
#include <Wire.h>

namespace Core2Client {

/**
 * @name VL53L0X
 */

bool VL53L0X::testConnection() {
    return lox.begin();
}
} // namespace Core2Client