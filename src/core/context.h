#pragma once
#include "interface/interface.h"
#include <Arduino.h>
#include <unordered_map>
#include <ArduinoJson.h>
#include "utils/constants.h"

namespace Core2Client {
class MQTTTopic;
class State;

enum class StateType { MODE_SELECT, CONFIG_WIFI, HANDSHAKE, IDLE, CONFIG_TEST, MEASURING, DEMO, FIELD_LOGGING, GRAPH, INFO };

class Context {
  public:
    Context();
    ~Context();

    void setup();
    void loop();

    void changeState(StateType newState);
    void persistOnlineConfiguration();
    void restoreOnlineConfiguration();
    void setOnlineMeasurementActive(bool active);
    bool shouldResumeOnlineMeasurement() const { return m_resumeOnlineMeasurement; }

    bool m_configValidated = false;
    bool m_measurementActive = false;
    uint32_t m_sampleRateHz = 10;

    Interface& getInterface() { return m_interface; }

  private:
    void onMessageReceived(const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json);

    Interface m_interface;
    State* m_currentState;
    std::unordered_map<StateType, State*> m_states;
    bool m_resumeOnlineMeasurement = false;
};
} // namespace Core2Client
