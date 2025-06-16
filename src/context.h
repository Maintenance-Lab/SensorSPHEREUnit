#pragma once
#include "interface/interface.h"
#include <Arduino.h>
#include <unordered_map>
#include <ArduinoJson.h>
#include "utils/constants.h"

namespace Core2Client {
class MQTTTopic;
class State;

enum class StateType { CONFIG_WIFI, HANDSHAKE, IDLE, CONFIG_TEST, MEASURING };

class Context {
  public:
    Context();
    ~Context();

    void setup();
    void loop();

    void changeState(StateType newState);

    bool m_configValidated = false;
    bool m_measurementActive = false;

    Interface& getInterface() { return m_interface; }

  private:
    void onMessageReceived(const MQTTTopic& topic, const StaticJsonDocument<MAX_JSON_SIZE>& json);

    Interface m_interface;
    State* m_currentState;
    std::unordered_map<StateType, State*> m_states;
};
} // namespace Core2Client