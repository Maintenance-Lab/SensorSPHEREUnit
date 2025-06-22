#include "messages.h"
#include "units/unit.h"

namespace Core2Client {
namespace Messages {
const UnitConfiguration* findUnitConfiguration(const DeviceConfiguration& config,
                                                      const Core2Client::Unit* unit) {
    return std::find_if(config.configurationSettings.begin(), config.configurationSettings.end(),
                        [&](const UnitConfiguration& uc) {
                            return uc.moduleName == unit->getModel() && uc.manufacturer == unit->getManufacturer();
                        })
        .base();
}

// Find measurement by type
Measurement* findMeasurementByType(Messages::Sensor& sensor, const String& type) {
    auto it = std::find_if(sensor.measurements.begin(), sensor.measurements.end(),
                           [&](const Measurement& m) { return m.type == type; });

    return (it != sensor.measurements.end()) ? &(*it) : nullptr;
}
} // namespace Messages
} // namespace Core2Client
