#include "MQTT.h"

namespace Core2Client {
namespace MQTT {
const char* ssid = "Datalab_WIFI";
const char* password = "SAM_ADMIN";
const char* mqtt_server = "192.168.0.161";
const int mqtt_port = 1883;
//String MAC = "";

WiFiClient espClient;
PubSubClient client(espClient);
String base_topic = "";

void setupWifi() {
    delay(10);
    LOGLN("Connecting WIFI");
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        LOGLN("Connecting...");
        delay(500);
    }
    LOGLN("WIFI connected!");
}

void initialize() {
    setupWifi();
    client.setServer(mqtt_server, mqtt_port);
    // client.setCallback(callback);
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

void reConnect() {
    while (!client.connected()) {
        LOGLN("Attempting MQTT connection...");
        if (client.connect(MAC.c_str(), "m5stack", "coolm5stack")) {
            LOGLN("Success");
            //client.subscribe("intopic");
        } else {
            LOG("failed, rc=");
            LOGLN(client.state());
            LOGLN("try again in 5 seconds");
            delay(5000);
        }
    }
}

void loop() {
    if (!client.connected()) {
        reConnect();
    }
    client.loop();
}

void writeMessage(const std::string& message) { client.publish(base_topic.c_str(), message.c_str()); }
} // namespace MQTT
} // namespace Core2Client
