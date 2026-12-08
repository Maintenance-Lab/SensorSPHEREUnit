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
    using MQTTCallback = std::function<void(const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json)>;

    static void initializeMacAddress();
    static void initialize();
    static void loop();

    // Powers the WiFi radio on/off. The radio is only needed for the online
    // (SensorSPHERE) mode; Field and Demo modes keep it off to save battery.
    static void enableRadio();
    static void disableRadio();
    static bool isRadioEnabled() { return s_radioEnabled; }

    static bool writeMessage(const MQTTTopic& topic, const String& message);

    static void subscribe(const MQTTTopic& topic);
    static void unsubscribe(const MQTTTopic& topic);

    static void registerCallback(MQTTCallback cb);

    static ConnectionStatus getConnectionStatus() { return s_connectionStatus; }
    static const String& getMACAddress() { return s_macAddress; }

    // True when the broker refused the last connect because the credentials
    // are wrong or revoked (CONNACK 4/5).
    static bool areCredentialsRejected() { return s_credentialsRejected; }

  private:
    static void updateConnection();
    static void callback(char* topic, byte* payload, unsigned int length);

    static String s_macAddress;
    static ConnectionStatus s_connectionStatus;
    static bool s_radioEnabled;
    static bool s_credentialsRejected;
    static PeriodicExecutor s_updateConnectionExecutor;
};
} // namespace Core2Client