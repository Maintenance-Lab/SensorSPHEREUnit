#include "PaHUB.h"
#include "Wire.h"

namespace Core2Client {

PaHUB::PaHUB(uint8_t address, uint8_t channel) : Sensor(address, channel) {}

PaHUB::PaHUB(uint8_t address) : Sensor(address) {}

PaHUB::~PaHUB() {}

std::string PaHUB::getName() const { return "PaHUB"; }

bool PaHUB::testConnection() {
    Wire.beginTransmission(m_address);
    Wire.write(0x01); // Command to select channel 0
    if (Wire.endTransmission() == 0) {
        Wire.requestFrom(static_cast<uint8_t>(m_address),
                         static_cast<uint8_t>(1)); // Request 1 byte from the control register
        if (Wire.available()) {
            if (Wire.read() == 0x01) {
                return true;
            }
        }
    }
    return false;
}
} // namespace Core2Client