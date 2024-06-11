#pragma once
#include "MQTT.h"
#include "sensors/sensor.h"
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
    static constexpr uint8_t ADDRESS = 0x29;

    const String getName() const override { return "VL53L0X";}
    uint8_t getAddress() const override { return ADDRESS; }

    bool testConnection() override;
    void gatherDataLoop() override {
        if (!started) {
            lox.begin();
            lox.startRangeContinuous();
        }
        lox.waitRangeComplete();

        JsonDocument doc;
        doc["sensor"] = getName();
        //doc["channel"] = getChannel();
        doc["data"]["t"] = millis();
        doc["data"]["mm"] = lox.readRange();

        String output;
        serializeJson(doc, output);
        appendToConsole(this, output);
        DataStorage::StoreData(output + "\n");
    }
};
} // namespace Core2Client