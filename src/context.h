#pragma once
#include <Arduino.h>
#include <unordered_map>
#include "interface/interface.h"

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

    void redraw();
    void setup();
    void loop();

    void changeState(StateType newState);

    bool m_configValidated;
    bool m_measurementActive;

    const Interface& getInterface() const { return m_interface; }

  private:
    Interface m_interface;
    State* m_currentState;
    std::unordered_map<StateType, State*> m_states;

};
} // namespace Core2Client