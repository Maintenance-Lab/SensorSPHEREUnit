#include "SHT30.h"
#include "ClosedCube_SHT31D.h"

namespace Core2Client {

/**
 * @name SHT30 (Sensirion Humidity and Temperature, model 30)
 */

bool SHT30::testConnection() {
    m_device.begin(getAddress());
     return m_device.readSerialNumber() != SHT3XD_NO_ERROR; }
} // namespace Core2Client