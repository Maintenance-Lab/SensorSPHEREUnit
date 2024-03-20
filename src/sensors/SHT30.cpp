#include "SHT30.h"
#include "ClosedCube_SHT31D.h"

namespace Core2Client {

/**
 * @name SHT30 (Sensirion Humidity and Temperature, model 30)
 */

SHT30::SHT30(uint8_t address, uint8_t channel) : Sensor(address, channel) { m_device.begin(address); }

SHT30::~SHT30() {}

std::string SHT30::getName() const { return "ENVIII SHT30"; }

bool SHT30::testConnection() { return m_device.readSerialNumber() != SHT3XD_NO_ERROR; }
} // namespace Core2Client