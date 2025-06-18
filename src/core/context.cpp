#include "context.h"
#include "communication/MQTT.h"
#include "states/configTestState.h"
#include "states/configWifiState.h"
#include "states/handshakeState.h"
#include "states/idleState.h"
#include "states/measuringState.h"
#include "storage/dataStorage.h"
#include "utils/logging.h"


namespace Core2Client {
Context::Context() : m_currentState(nullptr), m_configValidated(false), m_measurementActive(false) {}

Context::~Context() {
    for (auto& state : m_states) {
        delete state.second;
    }
}

void Context::setup() {
    m_interface.initialize();

    MQTT::initialize();
    MQTT::registerCallback(std::bind(&Context::onMessageReceived, this, std::placeholders::_1, std::placeholders::_2));

    DataStorage::Initialize(10, 1000, DataStorageType::MQTT_STORAGE);

    m_states[StateType::CONFIG_WIFI] = new ConfigWifiState();
    m_states[StateType::HANDSHAKE] = new HandshakeState();
    m_states[StateType::IDLE] = new IdleState();
    m_states[StateType::CONFIG_TEST] = new ConfigTestState();
    m_states[StateType::MEASURING] = new MeasuringState();

    changeState(StateType::CONFIG_WIFI);
}

void Context::loop() {
    if (m_currentState) {
        m_currentState->loop(*this);
    }

    m_interface.loop(m_currentState);

    DataStorage::update();
    MQTT::loop();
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

    m_interface.redraw();
}

void Context::onMessageReceived(const MQTTTopic& topic, const StaticJsonDocument<MAX_JSON_SIZE>& json) {
    m_currentState->onMQTTMessage(*this, topic, json);
}
} // namespace Core2Client