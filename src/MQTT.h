#pragma once
#include "connectionStatus.h"
#include "utils/constants.h"
#include "utils/periodicExecutor.h"
#include <Arduino.h>
#include <vector>
#include <ArduinoJson.h>

namespace Core2Client {
class MQTTTopic;

class MQTT {
  public:
    using MQTTCallback = std::function<void(const MQTTTopic& topic, const StaticJsonDocument<MAX_JSON_SIZE>& json)>;

    static void initializeMacAddress();
    static void initialize();
    static void loop();

    static void writeMessage(const MQTTTopic& topic, const String& message);

    static void subscribe(const MQTTTopic& topic);
    static void unsubscribe(const MQTTTopic& topic);

    static void registerCallback(MQTTCallback cb);

    static ConnectionStatus getConnectionStatus() { return s_connectionStatus; }
    static const String& getMACAddress() { return s_macAddress; }

  private:
    static void updateConnection();
    static void callback(char* topic, byte* payload, unsigned int length);

    static String s_macAddress;
    static ConnectionStatus s_connectionStatus;
    static PeriodicExecutor s_updateConnectionExecutor;
};
} // namespace Core2Client