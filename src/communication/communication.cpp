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
    doc["chargingStatus"] = (bool)M5.Axp.isCharging();

    JsonArray sensorModules = doc.createNestedArray("sensorModules");
    for (auto& unit : SensorRegistry::getConnectedUnits()) {
        JsonObject moduleObj = sensorModules.createNestedObject();
        moduleObj["manufacturer"] = unit->getManufacturer();
        moduleObj["moduleName"] = unit->getModel();
        JsonArray sensorsArray = moduleObj.createNestedArray("sensors");
        JsonObject sensorObj = sensorsArray.createNestedObject();
        // TODO FIND A BETTER NAME THEN MAIN ->
        sensorObj["sensorType"] = "main"; // We currently don't support multiple sensor types per unit
        JsonArray measurementsArray = sensorObj.createNestedArray("measurements");
        for (const auto& measurement : unit->getProperties()) {
            JsonObject measObj = measurementsArray.createNestedObject();
            measObj["type"] = measurement.type;
            measObj["alias"] = measurement.alias;
            measObj["unit"] = measurement.unit;
            measObj["accuracy"] = measurement.accuracy;
            measObj["minRange"] = measurement.minValue;
            measObj["maxRange"] = measurement.maxValue;
            measObj["active"] = measurement.isActive;
        }
    }

    // A handshake payload smaller than this buffer would be silently truncated,
    // which sends invalid JSON and breaks the portal/gateway consumers.
    constexpr size_t HANDSHAKE_BUFFER_SIZE = 2048;
    static char buffer[HANDSHAKE_BUFFER_SIZE];
    const size_t n = serializeJson(doc, buffer, sizeof(buffer));
    if (n >= sizeof(buffer) - 1) {
        LOGLN("WARNING: handshake payload exceeds buffer, JSON was truncated");
    }
    String s = String(buffer);

    MQTT::writeMessage(s_handshakeTopic, s.c_str());
    announced = true;
}

void Communication::validateConfigurationResult(unsigned long sampleRate) {
    JsonDocument doc;

    doc["mac"] = MQTT::getMACAddress();
    doc["sampleRate"] = sampleRate;

    static char buffer[512];
    size_t n = serializeJson(doc, buffer, sizeof(buffer)); // bounded: cannot overflow
    if (n >= sizeof(buffer) - 1) {
        LOGLN("WARNING: config result payload exceeds buffer, JSON was truncated");
    }
    String s = String(buffer);

    MQTT::writeMessage(s_validateConfigurationResultTopic, s.c_str());
}

static StaticJsonDocument<384> s_doc;
static char s_payload[384];
void Communication::heartbeat() {
    s_doc.clear();  

    const uint32_t uptimeSec = (uint32_t)(millis() / 1000UL);   
    
    s_doc["mac"]            = MQTT::getMACAddress();   
    s_doc["firmware"]       = FIRMWARE_VERSION;     
    s_doc["uptime"]         = uptimeSec;
    s_doc["batteryLevel"]   = (uint8_t)getBatteryPercentage();
    s_doc["chargingStatus"] = (bool)M5.Axp.isCharging();
    s_doc["ipAddress"]      = WiFi.localIP().toString();         
    s_doc["status"]         = "OK"; 

    const size_t n = serializeJson(s_doc, s_payload, sizeof(s_payload));
    s_payload[min(n, sizeof(s_payload)-1)] = '\0';       // ensure termination  

    MQTT::writeMessage(s_heartbeatTopic, s_payload);
}
} // namespace Core2Client