#include "MQTT.h"
#include "core2client.h"
#include "utils/periodicExecutor.h"
#include <PubSubClient.h>
#include <WiFi.h>

namespace Core2Client {
namespace MQTT {
// const char* ssid = "sensorspheregateway";
// const char* password = "hahahihi";
static const char* mqtt_server = "10.42.0.1";
static const int mqtt_port = 1883;
static const char* mqtt_username = "admin";
static const char* mqtt_password = "coolrobot";
static String s_MAC;
static WiFiClient s_wifiClient;
static PubSubClient s_pubSubClient(s_wifiClient);
static String s_baseTopic = "";
static ConnectionStatus s_connectionStatus;

ConnectionStatus getConnectionStatus() { return s_connectionStatus; }

const String& getMACAddress() { return s_MAC; }

void updateConnection();
PeriodicExecutor updateConnectionExecutor(1000, updateConnection);

void setupWifi() {}

void initialize() {
    delay(10);
    WiFi.mode(WIFI_STA);

    SensorSPHEREConfig& config = Client::getConfig();
    WiFi.begin(config.m_networkSSID, config.m_networkPassword);

    setupWifi();
    s_pubSubClient.setServer(mqtt_server, mqtt_port);
    s_MAC = WiFi.macAddress();
    s_baseTopic += "data/" + s_MAC + "/msg";
    LOGLN("MQTT Topic: " + s_baseTopic);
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
    auto wifiStatus = WiFi.status();
    if (wifiStatus != WL_CONNECTED)
        s_connectionStatus = ConnectionStatus::DISCONNECTED;
    else if (s_connectionStatus == ConnectionStatus::DISCONNECTED) {
        s_connectionStatus = ConnectionStatus::WIFICONNECTED;
    }

    if (s_connectionStatus != ConnectionStatus::DISCONNECTED && !s_pubSubClient.connected()) {
        if (s_pubSubClient.connect(s_MAC.c_str(), mqtt_username, mqtt_password)) {
            s_connectionStatus = ConnectionStatus::MQTTCONNECTED;
            s_pubSubClient.setCallback(callback);
            // client.subscribe("intopic");
        }
    }
}

void loop() {
    updateConnectionExecutor.update();
    s_pubSubClient.loop();
}

void writeMessage(const String& message) { s_pubSubClient.publish(s_baseTopic.c_str(), message.c_str()); }
} // namespace MQTT
} // namespace Core2Client
