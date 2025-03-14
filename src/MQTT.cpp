#include "MQTT.h"
#include "core2client.h"
#include "interface/mainInterfaceLayer.h"
#include "sensorRegistry.h"
#include "utils/logging.h"
#include "utils/periodicExecutor.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <WiFi.h>

namespace Core2Client {
namespace MQTT {
static String mqtt_server_ip;
static const int mqtt_port = 1883;
static const char* mqtt_username = "admin";
static const char* mqtt_password = "coolrobot";
static String s_MAC;
static String s_handshakeTopic = "data/config/msg";
static WiFiClient s_wifiClient;
PubSubClient s_pubSubClient(s_wifiClient);
static String s_baseTopic = "";
static ConnectionStatus s_connectionStatus;

ConnectionStatus getConnectionStatus() { return s_connectionStatus; }

const String& getMACAddress() { return s_MAC; }

void updateConnection();
PeriodicExecutor updateConnectionExecutor(1000, updateConnection);

void onWifiConnected(WiFiEvent_t event, WiFiEventInfo_t info) {
    mqtt_server_ip = WiFi.gatewayIP().toString();

    s_pubSubClient.setServer(mqtt_server_ip.c_str(), mqtt_port);
    s_baseTopic += "data/" + s_MAC + "/msg";
}

void initialize() {
    WiFi.mode(WIFI_STA);
    vTaskDelay(1000 / portTICK_RATE_MS);
    SensorSPHEREConfig& config = Client::getConfig();

    s_MAC = WiFi.macAddress();

    WiFi.begin(config.m_networkSSID.c_str(), config.m_networkPassword.c_str());
    WiFi.onEvent(onWifiConnected, WiFiEvent_t::ARDUINO_EVENT_WIFI_STA_GOT_IP);
}

void callback(char* topic, byte* payload, unsigned int length) {
    LOG("Message arrived [");
    LOG(topic);
    LOG("] ");
    for (int i = 0; i < length; i++) {
        LOG((char)payload[i]);
    }
    LOGLN();
}

void updateConnection() {
    // handshake();
    auto wifiStatus = WiFi.status();

    // LOGLN(wifiStatus);
    if (wifiStatus != WL_CONNECTED) {
        // WiFi.reconnect(); Optional, but it will try to reconnect to WiFi
        s_connectionStatus = ConnectionStatus::DISCONNECTED;
    } else if (s_connectionStatus == ConnectionStatus::DISCONNECTED) {
        s_connectionStatus = ConnectionStatus::WIFICONNECTED;
    }


    if (s_connectionStatus != ConnectionStatus::DISCONNECTED && !s_pubSubClient.connected()) {
        if (s_pubSubClient.connect(s_MAC.c_str(), mqtt_username, mqtt_password)) {
            s_connectionStatus = ConnectionStatus::MQTTCONNECTED;
            s_pubSubClient.setCallback(callback);

            // client.subscribe("intopic");
        }
    }

    if(s_connectionStatus == ConnectionStatus::MQTTCONNECTED && !s_pubSubClient.connected()) {
        s_connectionStatus = ConnectionStatus::WIFICONNECTED;
    }
}

void loop() {
    updateConnectionExecutor.update();
    s_pubSubClient.loop();
}

void writeMessage(const String& message) {
    s_pubSubClient.publish(s_baseTopic.c_str(), message.c_str());
}

void writeMessageOnTopic(const String& topic, const String& message) {
    s_pubSubClient.publish(topic.c_str(), message.c_str());
}

void handshake() {
    StaticJsonDocument<512> doc;
    doc["mac"] = getMACAddress();

    JsonArray sensors = doc.createNestedArray("sensors");

    // Add sensor details
    for (auto& unit : SensorRegistry::getConnectedUnits()) {
        JsonObject sensor = sensors.createNestedObject();
        sensor["manufacturer"] = unit->getManufacturer().c_str();
        sensor["model"] = unit->getModel().c_str();
    }

    static char buffer[512];
    size_t n = serializeJson(doc, buffer);
    buffer[511] = '\0';
    String s = "AAA " + String(buffer);
    // s_pubSubClient.publish(s_handshakeTopic.c_str(), buffer, n);
    // s_pubSubClient.publish(s_baseTopic.c_str(), s.c_str());
    s_pubSubClient.publish(s_baseTopic.c_str(), "{\"test\": \"test\"}");
    // LOGLN("Handshake topic: ");
    // LOGLN(s_baseTopic.c_str());
    // LOGLN("Handshake sent: ");
    // LOGLN(buffer);
}
} // namespace MQTT
} // namespace Core2Client
