#pragma once
//#include "M5UnitENV.h"
#include "unit.h"
#include "utils/constants.h"
#include <QMP6988.h>
#include <SHT3X.h>
#include <utils/logging.h>

namespace Core2Client {

struct PeriodicDataAcquisitionMode {
    uint8_t mostSignificantByte;
    uint8_t leastSignificantByte;
    uint32_t conversionTime;
};

enum class Repeatability {
    HIGH_2S,
    MED_2S,
    LOW_2S,
    HIGH_1S,
    MED_1S,
    LOW_1S,
    HIGH_500MS,
    MED_500MS,
    LOW_500MS,
    HIGH_250MS,
    MED_250MS,
    LOW_250MS,
    HIGH_100MS,
    MED_100MS,
    LOW_100MS
};

// https://sensirion.com/media/documents/213E6A3B/63A5A569/Datasheet_SHT3x_DIS.pdf
const std::unordered_map<Repeatability, PeriodicDataAcquisitionMode> repeatabilityToPeriodicDataAcquisitionMode = {
    // 2.0s
    {Repeatability::HIGH_2S, {0x20, 0x32, 2000}},
    {Repeatability::MED_2S, {0x20, 0x24, 2000}},
    {Repeatability::LOW_2S, {0x20, 0x2F, 2000}},
    // 1.0s
    {Repeatability::HIGH_1S, {0x21, 0x30, 1000}},
    {Repeatability::MED_1S, {0x21, 0x26, 1000}},
    {Repeatability::LOW_1S, {0x21, 0x2D, 1000}},
    // 0.5s
    {Repeatability::HIGH_500MS, {0x22, 0x36, 500}},
    {Repeatability::MED_500MS, {0x22, 0x20, 500}},
    {Repeatability::LOW_500MS, {0x22, 0x2B, 500}},
    // 0.25s
    {Repeatability::HIGH_250MS, {0x23, 0x34, 250}},
    {Repeatability::MED_250MS, {0x23, 0x22, 250}},
    {Repeatability::LOW_250MS, {0x23, 0x29, 250}},
    // 0.1s (10Hz) WARNING, at this rate, the sensor may heat up, affecting the temperature reading
    {Repeatability::HIGH_100MS, {0x27, 0x37, 100}},
    {Repeatability::MED_100MS, {0x27, 0x21, 100}},
    {Repeatability::LOW_100MS, {0x27, 0x2A, 100}}};

class ENV3 : public Unit {
  public:
    const PeriodicDataAcquisitionMode mode = repeatabilityToPeriodicDataAcquisitionMode.at(Repeatability::HIGH_2S);
    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "ENV3"; }

    virtual void gatherData() override {
        qmp.update();

        // Instead of sht3x.update(), read from SHT3X manually in periodic mode
        float cTemp = 0.0f;
        float humidity = 0.0f;
        if (readSHT3xPeriodicData(cTemp, humidity)) {
            float combinedTemp = (qmp.cTemp + cTemp) / 2.0f;

            LOG("ENV3 gather data: ");
            LOG(qmp.altitude);
            LOG(" ");
            LOG(combinedTemp);
            LOG(" ");
            LOG(qmp.pressure);
            LOG(" ");
            LOG(humidity);
            LOGLN("");
        }
    }

    virtual bool testSensorConnection() override {
        bool begin = qmp.begin(&Wire, QMP6988_SLAVE_ADDRESS_L, SDA_EXTERNAL, SCL_EXTERNAL, 400000U) &&
                     sht3x.begin(&Wire, SHT3X_I2C_ADDR, SDA_EXTERNAL, SCL_EXTERNAL, 400000U);

        if (!begin) {
            return false;
        }

        return setSHT3xPeriodicMode();
    }

  private:
    QMP6988 qmp;
    SHT3X sht3x;
    uint32_t lastMeasurementStart = 0;

    /**
     * Sends an I2C command to put SHT3X into continuous measurement based on selected mode
     */
    bool setSHT3xPeriodicMode() {
        Wire.beginTransmission(SHT3X_I2C_ADDR);
        Wire.write(mode.mostSignificantByte);
        Wire.write(mode.leastSignificantByte);
        return (Wire.endTransmission() == 0);
    }

    /**
     * Reads from the SHT3X data registers in periodic mode.
     * Returns true if 6 bytes were read successfully,
     * giving valid temperature (°C) and humidity (%).
     */
    bool readSHT3xPeriodicData(float& cTemp, float& humidity) {
        if ((millis() - lastMeasurementStart) > mode.conversionTime) {
            lastMeasurementStart = millis();
            if ((int)Wire.requestFrom(SHT3X_I2C_ADDR, (uint8_t)6) < 6) {
                return false;
            }

            uint8_t data[6];
            for (int i = 0; i < 6; i++) {
                if (!Wire.available()) {
                    return false;
                }
                data[i] = Wire.read();
            }

            uint16_t rawTemp = (data[0] << 8) | data[1];
            uint16_t rawHumi = (data[3] << 8) | data[4];

            cTemp = ((175.0f * rawTemp) / 65535.0f) - 45.0f;
            humidity = ((100.0f * rawHumi) / 65535.0f);

            return true;
        }
        return false;
    }
};
} // namespace Core2Client
