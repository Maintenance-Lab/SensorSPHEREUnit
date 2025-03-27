#pragma once
#include "connectionStatus.h"
#include "utils/periodicExecutor.h"
#include <Arduino.h>
#include <vector>

namespace Core2Client {
class MQTTTopic;

class MQTT {
  public:
    using MQTTCallback = std::function<void(const MQTTTopic& topic, const String& message)>;

    static void initialize();
    static void loop();

    static void writeMessage(const String& message);
    static void writeMessageOnTopic(const String& topic, const String& message);

    static void subscribe(const String& topic);
    static void unsubscribe(const String& topic);

    static void registerCallback(MQTTCallback cb);

    static ConnectionStatus getConnectionStatus() { return s_connectionStatus; }
    static const String& getMACAddress() { return s_MAC; }

  private:
    static void updateConnection();
    static void callback(char* topic, byte* payload, unsigned int length);

    static String s_MAC;
    static ConnectionStatus s_connectionStatus;
    static PeriodicExecutor s_updateConnectionExecutor;
};

class MQTTTopic {
  public:
    MQTTTopic(const String& topic, const String& macAddr) { parse(topic, macAddr); }

    // Check if the parsed topic is valid (i.e., starts with "op/<MAC>/").
    bool isValid() const { return m_valid; }

    // Get the stripped topic (the topic without the "op/<MAC>/" prefix).
    const String& getStrippedTopic() const { return m_strippedTopic; }

    // Does the stripped topic match the given topic?
    bool doesStrippedTopicMatch(const String& topic) const { return m_strippedTopic == topic; }

  private:
    void parse(const String& topic, const String& macAddr) {
        String prefix = "op/" + macAddr + "/";

        if (topic.startsWith(prefix)) {
            m_valid = true;
            m_strippedTopic = topic.substring(prefix.length());
        } else {
            m_valid = false;
            m_strippedTopic = "";
        }
    }

    bool m_valid = false;
    String m_strippedTopic;
};
} // namespace Core2Client