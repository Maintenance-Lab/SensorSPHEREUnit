#include "communication.h"
#include "MQTT.h"
#include "MQTTTopic.h"
#include "interface/interface.h"
#include "sensors/sensorRegistry.h"
#include "storage/battery.h"
#include "utils/constants.h"
#include "utils/logging.h"
#include <ArduinoJson.h>
#include <WiFi.h>

namespace Core2Client {
static MQTTTopic s_handshakeTopic;
static MQTTTopic s_validateConfigurationResultTopic;
static MQTTTopic s_heartbeatTopic;
static bool announced = false;

void Communication::initialize() {
    s_handshakeTopic = MQTTTopic::create(MQTTCategories::OPERATION, MQTTTopics::HANDSHAKEHELLO);
    s_heartbeatTopic = MQTTTopic::create(MQTTCategories::OPERATION, MQTTTopics::HEARTBEAT);
    s_validateConfigurationResultTopic =
        MQTTTopic::create(MQTTCategories::OPERATION, MQTTTopics::VALIDATECONFIGURATIONRESULT);
}

void Communication::handshake() {
    JsonDocument doc;
    doc["mac"] = MQTT::getMACAddress();
    doc["firmware"] = FIRMWARE_VERSION;
    doc["manufacturer"] = "M5Stack";
    doc["model"] = "Core2";
    doc["batteryLevel"] = getBatteryPercentage();

    JsonArray sensorModules = doc.createNestedArray("sensorModules");
    for (auto& unit : SensorRegistry::getConnectedUnits()) {
        JsonObject moduleObj = sensorModules.createNestedObject();
        moduleObj["manufacturer"] = unit->getManufacturer();
        moduleObj["moduleName"] = unit->getModel();
        JsonArray sensorsArray = moduleObj.createNestedArray("sensors");
        JsonObject sensorObj = sensorsArray.createNestedObject();
        sensorObj["sensorType"] = "main"; // We currently don't support multiple sensor types per unit
        JsonArray measurementsArray = sensorObj.createNestedArray("measurements");
        for (const auto& measurement : unit->getProperties()) {
            JsonObject measObj = measurementsArray.createNestedObject();
            measObj["type"] = measurement.type;
            measObj["unit"] = measurement.unit;
            measObj["accuracy"] = measurement.accuracy;
            measObj["minValue"] = measurement.minValue;
            measObj["maxValue"] = measurement.maxValue;
            measObj["isActive"] = measurement.isActive;
        }
    }

    static char buffer[2048];
    size_t n = serializeJson(doc, buffer);
    buffer[2047] = '\0';
    String s = String(buffer);

    MQTT::writeMessage(s_handshakeTopic, s.c_str());
    announced = true;
}

void Communication::validateConfigurationResult(unsigned long sampleRate, unsigned long runtimeSeconds) {
    JsonDocument doc;

    doc["mac"] = MQTT::getMACAddress();
    doc["sampleRate"] = sampleRate;
    doc["runtimeSeconds"] = runtimeSeconds;

    static char buffer[512];
    size_t n = serializeJson(doc, buffer);
    buffer[511] = '\0'; // Ensure null-termination in case of overflow
    String s = String(buffer);

    MQTT::writeMessage(s_validateConfigurationResultTopic, s.c_str());
}

void Communication::heartbeat() {
    StaticJsonDocument<512> doc;
    doc["mac"] = MQTT::getMACAddress();
    doc["firmware"] = FIRMWARE_VERSION;
    doc["uptime"] = millis() / 1000;
    doc["batteryLevel"] = getBatteryPercentage();
    doc["chargingStatus"] = M5.Axp.isCharging();
    doc["ipAddress"] = WiFi.localIP().toString();
    doc["mqttStatus"] = ConnectionStatusToString(MQTT::getConnectionStatus());
    doc["status"] = "OK"; // OK/WARNING/ERROR/CRITICAL/UNKNOWN

    static char buffer[512];
    size_t n = serializeJson(doc, buffer);
    buffer[511] = '\0'; // Ensure null-termination in case of overflow
    String s = String(buffer);

    MQTT::writeMessage(s_heartbeatTopic, s.c_str());
}
} // namespace Core2Client