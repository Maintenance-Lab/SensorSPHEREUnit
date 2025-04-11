#include "MQTTTopic.h"
#include "MQTT.h"

namespace Core2Client {
MQTTTopic MQTTTopic::fromExisting(const String& topic) { return MQTTTopic(topic, MQTT::getMACAddress()); }

MQTTTopic MQTTTopic::create(const String& category, const String& topic) {
    String fullTopic = category + "/" + MQTT::getMACAddress() + "/" + topic;
    return MQTTTopic(fullTopic, MQTT::getMACAddress());
}
} // namespace Core2Client