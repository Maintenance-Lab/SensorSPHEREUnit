#pragma once
#include <Arduino.h>

namespace Core2Client {
class MQTTTopic {
  public:
    MQTTTopic() = default;

    // Create a topic object from an existing, fully-qualified topic like "op/<MAC>/foo/bar"
    static MQTTTopic fromExisting(const String& topic);

    // Create a topic object by building "<category>/<MAC>/<topic>"
    static MQTTTopic create(const String& category, const String& topic);

    // Check if the parsed topic is valid (i.e., starts with "op/<MAC>/").
    bool isValid() const { return m_valid; }

    const String& getTopic() const { return m_topic; }

    // Get the stripped topic (the topic without the "op/<MAC>/" prefix).
    const String& getStrippedTopic() const { return m_strippedTopic; }

    // Does the stripped topic match the given topic?
    bool doesStrippedTopicMatch(const String& topic) const { return m_strippedTopic == topic; }

  private:
    MQTTTopic(const String& topic, const String& macAddr) { parse(topic, macAddr); }
    void parse(const String& topic, const String& macAddr) {
        m_topic = topic;
        //TODO too ambiguous en slaat nergens op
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
    String m_topic;
    String m_strippedTopic;
};
} // namespace Core2Client