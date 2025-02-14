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
        sensor["model"] = unit->getModel();
    }

    static char buffer[512];
    size_t n = serializeJson(doc, buffer);
    buffer[511] = '\0';
    String s = String(buffer);

    writeMessageOnTopic(s_announceTopic.c_str(), s.c_str());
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

    writeMessageOnTopic(s_heartbeatTopic.c_str(), s.c_str());
}
} // namespace MQTT
} // namespace Core2Client