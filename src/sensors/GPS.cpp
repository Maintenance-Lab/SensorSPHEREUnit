#include "GPS.h"

namespace Core2Client {
GPS::GPS(uint8_t address, uint8_t channel) {}

GPS::GPS(uint8_t address) {}

GPS::~GPS() {}

std::string GPS::getName() const { return "GPS"; }

bool GPS::testConnection() { return gps.location.isValid(); }
} // namespace Core2Client