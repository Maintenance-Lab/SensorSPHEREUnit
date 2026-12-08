#include "MQTT.h"
#include "MQTTTopic.h"
#include "communication/mqttCredentials.h"
#include "core/core2client.h"
#include "sensors/sensorRegistry.h"
#include "utils/logging.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <WiFi.h>

namespace Core2Client {
static String mqtt_server_ip;
static const int mqtt_port = 1883;
// Credentials are per Unit and stored in NVS, see mqttCredentials.h.

static String s_dataTopic = "";
static String s_opTopic = "";

static WiFiClient s_wifiClient;
static PubSubClient s_pubSubClient(s_wifiClient);

static std::vector<String> s_subscribedTopics;
static std::vector<MQTT::MQTTCallback> s_callbacks;

String MQTT::s_macAddress;
ConnectionStatus MQTT::s_connectionStatus;
bool MQTT::s_radioEnabled = false;
bool MQTT::s_credentialsRejected = false;
PeriodicExecutor MQTT::s_updateConnectionExecutor(1000, MQTT::updateConnection);

void onWifiConnected(WiFiEvent_t event, WiFiEventInfo_t info) {
    mqtt_server_ip = WiFi.gatewayIP().toString();

    LOG("MQTT IP: ");
    LOGLN(mqtt_server_ip);

    s_pubSubClient.setServer(mqtt_server_ip.c_str(), mqtt_port);
    s_pubSubClient.setBufferSize(2048);

    s_dataTopic += "data/" + MQTT::getMACAddress();
    s_opTopic += "op/" + MQTT::getMACAddress();
}

void MQTT::initializeMacAddress() { s_macAddress = WiFi.macAddress().c_str(); }
void MQTT::initialize() {
    MqttCredentials::load();
    WiFi.onEvent(onWifiConnected, WiFiEvent_t::ARDUINO_EVENT_WIFI_STA_GOT_IP);
    // Note: the radio is NOT started here. It is only enabled when the online
    // (SensorSPHERE) mode needs it, so Field/Demo modes run with WiFi off.
}

void MQTT::enableRadio() {
    if (s_radioEnabled) return;
    s_radioEnabled = true;
    WiFi.mode(WIFI_STA);
    // Connection happens asynchronously via the WiFi.onEvent callback registered in initialize()
}

void MQTT::disableRadio() {
    if (!s_radioEnabled) return;
    s_radioEnabled = false;
    if (s_pubSubClient.connected()) s_pubSubClient.disconnect();
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
    s_connectionStatus = ConnectionStatus::DISCONNECTED;
}

void MQTT::callback(char* topic, byte* payload, unsigned int length) {
    LOG("Message arrived [");
    LOG(topic);
    LOG("] ");
    for (int i = 0; i < length; i++) {
        LOG((char)payload[i]);
    }
    LOGLN();

    String message;
    message.reserve(length);
    for (int i = 0; i < length; i++) {
        message += (char)payload[i];
    }

    MQTTTopic mqttTopic = MQTTTopic::fromExisting(topic);

    if (mqttTopic.isValid()) {
        StaticJsonDocument<MAX_JSON_SIZE> json;
        DeserializationError error = deserializeJson(json, message);

        if (error) {
            LOG(F("deserializeJson() failed: "));
            LOGLN(error.f_str());
            return;
        } else {
            for (auto& cb : s_callbacks) {
                cb(mqttTopic, json);
            }
        }
    } else {
        LOG("Received message on topic that does not match op/<MAC>/...: ");
        LOGLN(topic);
    }
}

void MQTT::updateConnection() {
    auto wifiStatus = WiFi.status();

    // LOGLN(wifiStatus);
    if (wifiStatus != WL_CONNECTED) {
        // WiFi.reconnect(); Optional, but it will try to reconnect to WiFi
        s_connectionStatus = ConnectionStatus::DISCONNECTED;
    } else if (s_connectionStatus == ConnectionStatus::DISCONNECTED) {
        s_connectionStatus = ConnectionStatus::WIFICONNECTED;
    }

    if (s_connectionStatus != ConnectionStatus::DISCONNECTED && !s_pubSubClient.connected()) {
        if (!MqttCredentials::isConfigured()) {
            // No credentials -> don't even try; the broker would reject us anyway.
            // The user has to enter them in the WiFi setup portal.
            static bool s_warned = false;
            if (!s_warned) {
                LOGLN("[MQTT] No credentials configured, open the WiFi setup portal to enter them");
                s_warned = true;
            }
        } else if (s_pubSubClient.connect(s_macAddress.c_str(), MqttCredentials::getUsername().c_str(),
                                          MqttCredentials::getPassword().c_str())) {
            s_connectionStatus = ConnectionStatus::MQTTCONNECTED;
            s_credentialsRejected = false;
            s_pubSubClient.setCallback(callback);

            for (auto& t : s_subscribedTopics) {
                s_pubSubClient.subscribe(t.c_str());
            }
        } else {
            int rc = s_pubSubClient.state();
            // MQTT CONNACK 4 = bad username/password, 5 = not authorized.
            bool rejected = rc == MQTT_CONNECT_BAD_CREDENTIALS || rc == MQTT_CONNECT_UNAUTHORIZED;
            if (rejected && !s_credentialsRejected) {
                LOGLN("[MQTT] Broker rejected credentials for user " + MqttCredentials::getUsername());
            }
            s_credentialsRejected = rejected;
        }
    }

    if (s_connectionStatus == ConnectionStatus::MQTTCONNECTED && !s_pubSubClient.connected()) {
        s_connectionStatus = ConnectionStatus::WIFICONNECTED;
    }
}

void MQTT::loop() {
    if (!s_radioEnabled) return;
    s_updateConnectionExecutor.update();
    s_pubSubClient.loop();
}

bool MQTT::writeMessage(const MQTTTopic& topic, const String& message) {
    LOG("Publishing message to topic: ");
    LOGLN(topic.getTopic().c_str());

    bool ok = s_pubSubClient.publish(topic.getTopic().c_str(), message.c_str());
    if (!ok) {
        int8_t rc = s_pubSubClient.state();
        LOG(F("publish() failed, state="));
        LOG(rc);
        LOG(F(", payloadlen="));
        LOG(strlen(message.c_str()));
        LOG(F(", bufferSize="));
        LOGLN(s_pubSubClient.getBufferSize());
    }
    return ok;
}

void MQTT::subscribe(const MQTTTopic& topic) {
    auto found = std::find(s_subscribedTopics.begin(), s_subscribedTopics.end(), topic.getTopic());
    if (found != s_subscribedTopics.end()) {
        return;
    }

    s_subscribedTopics.push_back(topic.getTopic().c_str());

    s_pubSubClient.subscribe(topic.getTopic().c_str());
}

void MQTT::unsubscribe(const MQTTTopic& topic) {
    auto found = std::find(s_subscribedTopics.begin(), s_subscribedTopics.end(), topic.getTopic());
    if (found == s_subscribedTopics.end()) {
        return;
    }

    s_subscribedTopics.erase(found);

    s_pubSubClient.unsubscribe(topic.getTopic().c_str());
}

void MQTT::registerCallback(MQTTCallback cb) { s_callbacks.push_back(cb); }

} // namespace Core2Client
