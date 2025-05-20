#include "communication.h"
#include "MQTT.h"
#include "utils/logging.h"
#include <ArduinoJson.h>
#include "sensorRegistry.h"
#include "interface/interface.h"
#include "battery.h"
#include "MQTTTopic.h"
#include "utils/constants.h"
#include <WiFi.h>

namespace Core2Client {
static MQTTTopic s_handshakeTopic;
static MQTTTopic s_heartbeatTopic;
static bool announced = false;

void Communication::initialize() {
    s_handshakeTopic = MQTTTopic::create("op", "handshake/hello");
    s_heartbeatTopic = MQTTTopic::create("op", "heartbeat");
}

void Communication::handshake() {
    // if already announced
    //if (announced) {
    //    return;
    //}

    StaticJsonDocument<512> doc;
    doc["mac"] = MQTT::getMACAddress();
    doc["firmware"] = FIRMWARE_VERSION;
    doc["manufacturer"] = "M5Stack";
    doc["model"] = "Core2";
    doc["batteryLevel"] = getBatteryPercentage();

    JsonArray sensors = doc.createNestedArray("sensorModules");

     for (auto& unit : SensorRegistry::getConnectedUnits()) {
        JsonObject sensor = sensors.createNestedObject();
        sensor["manufacturer"] = unit->getManufacturer();
        sensor["model"] = unit->getModel();
        sensor["channel"] = "0";
        JsonArray properties = sensor.createNestedArray("properties");
        properties.add("temperature");
        properties.add("humidity");
    }

    static char buffer[512];
    size_t n = serializeJson(doc, buffer);
    buffer[511] = '\0';
    String s = String(buffer);

    MQTT::writeMessage(s_handshakeTopic, s.c_str());
    announced = true;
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
    doc["status"] = "OK"; //OK/WARNING/ERROR/CRITICAL/UNKNOWN

    static char buffer[512];
    size_t n = serializeJson(doc, buffer);
    buffer[511] = '\0'; // Ensure null-termination in case of overflow
    String s = String(buffer);

    MQTT::writeMessage(s_heartbeatTopic, s.c_str());
}
} // namespace Core2Client