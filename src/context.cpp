#include "Context.h"
#include "states/awaitHandshakeAckState.h"
#include "states/configTestDoneState.h"
#include "states/configTestStartState.h"
#include "states/configTestWaitState.h"
#include "states/configWifiState.h"
#include "states/dataMeasuringState.h"
#include "states/dataStartState.h"
#include "states/dataStopState.h"
#include "states/handshakeState.h"
#include "states/idleState.h"
#include "utils/logging.h"
#include "MQTT.h"

namespace Core2Client {
Context::Context() : m_currentState(nullptr), m_configValidated(false), m_measurementActive(false) {}

Context::~Context() {
    for (auto& state : m_states) {
        delete state.second;
    }
}

void Context::setup() {
    m_states[StateType::CONFIG_WIFI] = new ConfigWifiState();
    m_states[StateType::STARTUP] = new HandshakeState();
    m_states[StateType::AWAIT_HELLO_ACK] = new AwaitHandshakeAckState();
    m_states[StateType::IDLE] = new IdleState();
    m_states[StateType::CONFIG_TEST_START] = new ConfigTestStartState();
    m_states[StateType::CONFIG_TEST_WAIT] = new ConfigTestWaitState();
    m_states[StateType::CONFIG_TEST_DONE] = new ConfigTestDoneState();
    m_states[StateType::DATA_START] = new DataStartState();
    m_states[StateType::DATA_MEASURING] = new DataMeasuringState();
    m_states[StateType::DATA_STOP] = new DataStopState();

    m_currentState = m_states[StateType::CONFIG_WIFI];

    m_interface.initialize();

    //MQTT::registerCallback([this](const MQTTTopic& topic, const String& message) {
    //    onMessageReceived(topic, message);
    //});

    MQTT::registerCallback(std::bind(&Context::onMessageReceived, this, std::placeholders::_1, std::placeholders::_2));
}

void Context::loop() {
    if (m_currentState) {
        m_currentState->loop(*this);
    }

    m_interface.loop(m_currentState);
}

void Context::changeState(StateType stateType) {
    if (m_currentState) {
        LOG("Context: Exiting state ");
        LOGLN(m_currentState->getName());
        m_currentState->exit(*this);
    }
    m_currentState = m_states[stateType];
    if (m_currentState) {
        LOG("Context: Entering state ");
        LOGLN(m_currentState->getName());
        m_currentState->enter(*this);
    }
}

void Context::onMessageReceived(const MQTTTopic& topic, const String& message){

}
} // namespace Core2Client