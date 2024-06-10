#pragma once

#include "ClosedCube_SHT31D.h"
#include "dataStorage.h"
#include "sensor.h"
#include "ui.h"
#include <ArduinoJson.h>

namespace Core2Client {

class SHT30 : public Sensor {
  private:
    ClosedCube_SHT31D m_device;

  public:
    static constexpr uint8_t SENSOR_ADDRESS = 0x44;

    ~SHT30() override;

    String getName() const override;
    bool testConnection() override;
    uint8_t getAddress() const override { return SENSOR_ADDRESS; }
    void gatherDataLoop() override {
        m_device.begin(m_address);
        auto result = m_device.readTempAndHumidity(SHT31D_Repeatability::SHT3XD_REPEATABILITY_MEDIUM,
                                                   SHT31D_Mode::SHT3XD_MODE_POLLING, 0);
        JsonDocument doc;
        doc["sensor"] = getName();
        doc["channel"] = getChannel();
        doc["data"]["t"] = millis();
        doc["data"]["hu"] = result.rh;
        doc["data"]["te"] = result.t;
        String output;
        serializeJson(doc, output);
        appendToConsole(this, output);
        DataStorage::StoreData(output + "\n");
    }
};
} // namespace Core2Client