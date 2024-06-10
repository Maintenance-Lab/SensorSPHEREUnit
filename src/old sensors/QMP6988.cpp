#include "QMP6988.h"
#include <Wire.h>

namespace Core2Client {

/**
 * @name QMP6988
 */

QMP6988::~QMP6988() {}

bool QMP6988::testConnection() {
    Wire.beginTransmission(getAddress());
    Wire.write(QMP6988_CHIP_ID_REG);

    if (Wire.endTransmission(false) != 0) {
        return false;
    }

    if (Wire.requestFrom(static_cast<uint8_t>(getAddress()), static_cast<uint8_t>(1)) != 1) {
        return false;
    }

    uint8_t chipId = Wire.read();
    return chipId == QMP6988_CHIP_ID_VALUE;
}
} // namespace Core2Client