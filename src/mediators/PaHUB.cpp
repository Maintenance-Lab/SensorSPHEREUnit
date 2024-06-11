#include "PaHUB.h"
#include "Wire.h"

namespace Core2Client {

bool PaHUB::testConnection() {
    Wire.beginTransmission(getAddress());
    Wire.write(0x01); // Command to select channel 0
    if (Wire.endTransmission() == 0) {
        Wire.requestFrom(static_cast<uint8_t>(getAddress()),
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