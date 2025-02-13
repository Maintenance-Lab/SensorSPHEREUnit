#include "communication.h"
#include "MQTT.h"
#include "utils/logging.h"
#include <ArduinoJson.h>
#include "sensorRegistry.h"
#include "interface/interface.h"
#include "battery.h"

namespace Core2Client {
namespace MQTT {
static String s_announceTopic = "";
static String s_heartbeatTopic = "";
static String s_MAC;
static bool announced = false;

void Communication::initialize() {
    s_MAC = getMACAddress();
    s_announceTopic += "data/" + s_MAC + "/announce";
    s_heartbeatTopic += "data/" + s_MAC + "/heartbeat";
}

void Communication::announce() {
    // if not announced
    if (announced) {
        return;
    }

    StaticJsonDocument<512> doc;
    doc["deviceId"] = getMACAddress();

    JsonArray sensors = doc.createNestedArray("sensors");

    // Add sensor details
    // LOGLN(SensorRegistry::getConnectedUnits());
     for (auto& unit : SensorRegistry::getConnectedUnits()) {
        JsonObject sensor = sensors.createNestedObject();
        sensor["manufacturerName"] = unit->getManufacturer();
        LOGLN(unit->getManufacturer().c_str());
        sensor["model"] = unit->getModel();
        LOGLN(unit->getModel().c_str());
    }

    static char buffer[512];
    size_t n = serializeJson(doc, buffer);
    buffer[511] = '\0';
    String s = String(buffer);
    LOGLN("INFO: " + s);

    // s_pubSubClient.publish(s_announceTopic.c_str(), s.c_str());
    writeMessageOnTopic(s_announceTopic, s.c_str());
    // s_pubSubClient.publish(s_announceTopic.c_str(), "Hello, world!");
    LOGLN("Announced to gateway:" + s_announceTopic);
    announced = true;
}

void Communication::heartbeat() {
    StaticJsonDocument<512> doc;
    doc["status"] = "alive";
    doc["batteryLevel"] = getBatteryPercentage();	
    static char buffer[512];
    size_t n = serializeJson(doc, buffer);
    buffer[511] = '\0';
    String s = String(buffer);
    writeMessageOnTopic(s_heartbeatTopic, s.c_str());
}
} // namespace MQTT
} // namespace Core2Client