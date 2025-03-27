#include "communication.h"
#include "MQTT.h"
#include "utils/logging.h"
#include <ArduinoJson.h>
#include "sensorRegistry.h"
#include "interface/interface.h"
#include "battery.h"

namespace Core2Client {
static String s_handshakeTopic = "";
static String s_heartbeatTopic = "";
static bool announced = false;

void Communication::initialize() {
    s_handshakeTopic += "op/" + MQTT::getMACAddress() + "/handshake/hello";
    s_heartbeatTopic += "op/" + MQTT::getMACAddress() + "/heartbeat";
}

void Communication::handshake() {
    // if already announced
    if (announced) {
        return;
    }

    StaticJsonDocument<512> doc;
    doc["mac"] = MQTT::getMACAddress();
    doc["status"] = "connected";
    doc["batteryLevel"] = getBatteryPercentage();

    JsonArray sensors = doc.createNestedArray("sensors");

    // Add sensor details
    // LOGLN(SensorRegistry::getConnectedUnits());
     for (auto& unit : SensorRegistry::getConnectedUnits()) {
        JsonObject sensor = sensors.createNestedObject();
        sensor["manufacturer"] = unit->getManufacturer();
        sensor["model"] = unit->getModel();
        sensor["channel"] = "7";
        JsonArray properties = sensor.createNestedArray("properties");
        properties.add("temperature");
        properties.add("humidity");
    }

    static char buffer[512];
    size_t n = serializeJson(doc, buffer);
    buffer[511] = '\0';
    String s = String(buffer);

    MQTT::writeMessageOnTopic(s_handshakeTopic.c_str(), s.c_str());
    announced = true;
}

void Communication::heartbeat() {
    StaticJsonDocument<512> doc;
    doc["mac"] = MQTT::getMACAddress();
    doc["status"] = "alive";
    doc["batteryLevel"] = getBatteryPercentage();	
    static char buffer[512];
    size_t n = serializeJson(doc, buffer);
    buffer[511] = '\0';
    String s = String(buffer);

    MQTT::writeMessageOnTopic(s_heartbeatTopic.c_str(), s.c_str());
}
} // namespace Core2Client