#pragma once
#include <Arduino.h>
#include <unordered_map>

namespace Core2Client {
class State;

enum class StateType {
    CONFIG_WIFI,
    STARTUP,
    AWAIT_HELLO_ACK,
    IDLE,
    CONFIG_TEST_START,
    CONFIG_TEST_WAIT,
    CONFIG_TEST_DONE,
    DATA_START,
    DATA_MEASURING,
    DATA_STOP
};

class Context {
  public:
    Context();
    ~Context();

    void setup();
    void loop();

    void changeState(StateType newState);

    bool m_configValidated;
    bool m_measurementActive;

  private:
    State* m_currentState;
    std::unordered_map<StateType, State*> m_states;
};
} // namespace Core2Client