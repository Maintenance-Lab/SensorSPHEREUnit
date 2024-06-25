#include "MQTT.h"
#include "utils/periodicExecutor.h"

namespace Core2Client {
namespace MQTT {
const char* ssid = "hahahihi";
const char* password = "hahahihi";
const char* mqtt_server = "10.42.0.1";
const int mqtt_port = 1883;
const char* mqtt_username = "admin";
const char* mqtt_password = "coolrobot";
// String MAC = "";

WiFiClient espClient;
PubSubClient client(espClient);
String base_topic = "";

enum ConnectionStatus { DISCONNECTED, WIFICONNECTED, MQTTCONNECTED };

ConnectionStatus connectionStatus;

void updateConnection();
PeriodicExecutor updateConnectionExecutor(1000, updateConnection);

void setupWifi() {}

void initialize() {
    delay(10);
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);

    setupWifi();
    client.setServer(mqtt_server, mqtt_port);
    MAC = WiFi.macAddress();
    base_topic += "data/" + MAC + "/msg";
    LOGLN("MQTT Topic: " + base_topic);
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
        connectionStatus = ConnectionStatus::DISCONNECTED;
    else if (connectionStatus == ConnectionStatus::DISCONNECTED) {
        connectionStatus = ConnectionStatus::WIFICONNECTED;
    }

    if (connectionStatus != ConnectionStatus::DISCONNECTED && !client.connected()) {
        if (client.connect(MAC.c_str(), mqtt_username, mqtt_password)) { // Reconnected
            connectionStatus = ConnectionStatus::MQTTCONNECTED;
            client.setCallback(callback);
            // client.subscribe("intopic");
        }
    }
}

void loop() {
    LOG(connectionStatus);
    updateConnectionExecutor.update();
    client.loop();
}

void writeMessage(const String& message) { client.publish(base_topic.c_str(), message.c_str()); }
} // namespace MQTT
} // namespace Core2Client
