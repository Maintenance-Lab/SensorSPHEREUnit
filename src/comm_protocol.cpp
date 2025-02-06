#include "comm_protocol.h"
#include "MQTT.h"
#include <PubSubClient.h>
#include "utils/logging.h"
#include <ArduinoJson.h>
#include "sensorRegistry.h"
#include "interface/interface.h"


namespace Core2Client {
namespace MQTT {
static String s_handshakeTopic = "data/handshake/cfg";
static String s_heartbeatTopic = "data/hartbeat/cfg";


void Comm_Protocol::announce() {
    StaticJsonDocument<512> doc;
    doc["mac"] = getMACAddress();

    JsonArray sensors = doc.createNestedArray("sensors");

    // Add sensor details
     for (auto& unit : SensorRegistry::getConnectedUnits()) {
        JsonObject sensor = sensors.createNestedObject();
        sensor["manufacturer"] = unit->getModel().c_str();
        sensor["model"] = unit->getManufacturer().c_str();
    }

    static char buffer[512];
    size_t n = serializeJson(doc, buffer);
    buffer[511] = '\0';
    String s = String(buffer);
    LOGLN("INFO: " + s);

    s_pubSubClient.publish(s_handshakeTopic.c_str(), s.c_str());
    // s_pubSubClient.publish(s_handshakeTopic.c_str(), "Hello, world!");
    LOGLN("Announced to gateway:" + s_handshakeTopic);
}

void Comm_Protocol::hartbeat() {
    StaticJsonDocument<512> doc;
    doc["status"] = "alive";	
    static char buffer[512];
    size_t n = serializeJson(doc, buffer);
    buffer[511] = '\0';
    String s = String(buffer);
    s_pubSubClient.publish(s_heartbeatTopic.c_str(), s.c_str());
}
} // namespace MQTT
} // namespace Core2Client