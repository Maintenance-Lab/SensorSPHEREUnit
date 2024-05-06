#pragma once
#include "MQTT.h"
#include "sensor.h"
#include "utils/logging.h"
#include <Adafruit_VL53L0X.h>
#include <ArduinoJson.h>
#include <dataStorage.h>
#include <ui.h>

namespace Core2Client {
class VL53L0X : public Sensor {
  private:
    Adafruit_VL53L0X lox;
    bool started = false;

  public:
    VL53L0X() {}
    static constexpr uint8_t SENSOR_ADDRESS = 0x29;

    VL53L0X(uint8_t address, uint8_t channel);
    VL53L0X(uint8_t address);
    ~VL53L0X() override;

    std::string getName() const override;
    bool testConnection() override;
    uint8_t getAddress() const override { return SENSOR_ADDRESS; }
    void gatherDataLoop() override {
        if (!started) {
            lox.begin();
            lox.startRangeContinuous();
        }
        lox.waitRangeComplete();

        JsonDocument doc;
        doc["sensor"] = getName();
        doc["channel"] = getChannel();
        doc["data"]["t"] = millis();
        doc["data"]["mm"] = lox.readRange();

        std::string output;
        serializeJson(doc, output);
        appendToConsole(this, output);
        DataStorage::StoreData(output + "\n");
    }
};
} // namespace Core2Client