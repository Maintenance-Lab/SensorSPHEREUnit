#pragma once
#include "sensors/libs/QMP6988.h"
#include "unit.h"

namespace Core2Client {

// M5Stack ENV III unit on Port A (external I2C bus, Wire on GPIO 32/33).
//  - SHT30   @ 0x44: temperature + relative humidity
//  - QMP6988 @ 0x70: barometric pressure
//
// The SHT30 takes one single-shot measurement per sample (about 16 ms
// blocking), so every record holds a fresh temperature and humidity value.
// Sampling faster than ~5 Hz self-heats the SHT30 and skews the temperature.
class ENV3 : public Unit {
  public:
    // Derived values (dew point, absolute humidity, pressure trend) are computed
    // from averaged data by the Field logger, see storage/environmentLog.h.
    enum MeasurementIndex { TEMPERATURE = 0, HUMIDITY = 1, PRESSURE = 2, MEASUREMENT_COUNT = 3 };

    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "ENV3"; }
    const String getDisplayName() const override { return "Environment sensor (ENV III)"; }

    void gatherData() override;
    bool readLiveMeasurement(LiveMeasurement& measurement) override;
    bool testSensorConnection() override;
    uint32_t getMaxSampleRateHz() const override { return 5; }
    void setSamplingRate(uint32_t callRateHz) override;

    const std::vector<Property>& getProperties() const override {
        static const std::vector<Property> properties = {
            {"temperature", "temp", "°C", "±0.2°C", -40.0f, 125.0f},
            {"humidity", "hum", "%RH", "±2%", 0.0f, 100.0f},
            {"pressure", "pres", "hPa", "±0.06hPa", 300.0f, 1100.0f}};
        return properties;
    }

  private:
    bool readSht30();
    bool sampleDue();

    uint32_t m_decimation = 0;  // sample every Nth gatherData() call; 0 = rate unknown
    uint32_t m_callCount = 0;
    uint32_t m_lastSampleAt = 0;
    bool m_hasSampled = false;

    QMP6988 m_qmp;
    float m_temperature = 0.0f;
    float m_humidity = 0.0f;
};
} // namespace Core2Client
