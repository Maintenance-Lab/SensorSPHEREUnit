#pragma once
#include "utils/constants.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <vector>

namespace Core2Client {
namespace Messages {
class Unit;

struct Measurement {
    String type;
    bool active;
};

struct Sensor {
    String sensorType;
    std::vector<Measurement> measurements;
};

struct UnitConfiguration {
    String moduleName;
    String manufacturer;
    std::vector<Sensor> sensors;
};

struct DeviceConfiguration {
    String mac;
    std::vector<UnitConfiguration> configurationSettings;
};

static DeviceConfiguration parseDeviceConfiguration(StaticJsonDocument<MAX_JSON_SIZE>& json) {
    DeviceConfiguration device;

    device.mac = json["mac"].as<String>();
    JsonArray settingsArray = json["configurationSettings"].as<JsonArray>();
    for (JsonObject settingObj : settingsArray) {
        UnitConfiguration unitConfiguration;
        unitConfiguration.moduleName = settingObj["moduleName"].as<String>();
        unitConfiguration.manufacturer = settingObj["manufacturer"].as<String>();

        JsonArray sensorsArray = settingObj["sensors"].as<JsonArray>();
        for (JsonObject sensorObj : sensorsArray) {
            Sensor sensor;
            sensor.sensorType = sensorObj["sensorType"].as<String>();

            JsonArray measurementsArray = sensorObj["measurements"].as<JsonArray>();
            for (JsonObject measObj : measurementsArray) {
                Measurement m;
                m.type = measObj["type"].as<String>();
                m.active = measObj["active"].as<bool>();
                sensor.measurements.push_back(m);
            }

            unitConfiguration.sensors.push_back(sensor);
        }

        device.configurationSettings.push_back(unitConfiguration);
    }

    return device;
}

const UnitConfiguration* findUnitConfiguration(const DeviceConfiguration& config, const Unit* unit);
Measurement* findMeasurementByType(Messages::Sensor& sensor, const String& type);

} // namespace Messages
} // namespace Core2Client