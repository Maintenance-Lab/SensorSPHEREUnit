#include "context.h"
#include "communication/MQTT.h"
#include "hardware/bottom2Led.h"
#include "hardware/powerManager.h"
#include "states/configTestState.h"
#include "states/configWifiState.h"
#include "states/demoState.h"
#include "states/fieldLoggingState.h"
#include "states/graphState.h"
#include "states/handshakeState.h"
#include "states/idleState.h"
#include "states/measuringState.h"
#include "states/infoState.h"
#include "states/modeSelectState.h"
#include "storage/dataStorage.h"
#include "storage/battery.h"
#include "sensors/sensorRegistry.h"
#include "utils/logging.h"
#include <Preferences.h>
#include <M5Core2.h>


namespace Core2Client {
Context::Context() : m_currentState(nullptr), m_configValidated(false), m_measurementActive(false) {}

Context::~Context() {
    for (auto& state : m_states) {
        delete state.second;
    }
}

void Context::setup() {
    m_interface.initialize();

    PowerManager::initialize(84); // Matches the active brightness set in Interface::initialize()

    loadBatteryPeakVoltage(); // Restore battery health tracking from previous sessions

    MQTT::initialize();
    MQTT::registerCallback(std::bind(&Context::onMessageReceived, this, std::placeholders::_1, std::placeholders::_2));

    DataStorage::Initialize(1000, DataStorageType::MQTT_STORAGE);

    m_states[StateType::MODE_SELECT] = new ModeSelectState();
    m_states[StateType::CONFIG_WIFI] = new ConfigWifiState();
    m_states[StateType::HANDSHAKE] = new HandshakeState();
    m_states[StateType::IDLE] = new IdleState();
    m_states[StateType::CONFIG_TEST] = new ConfigTestState();
    m_states[StateType::MEASURING] = new MeasuringState();
    m_states[StateType::DEMO] = new DemoState();
    m_states[StateType::FIELD_LOGGING] = new FieldLoggingState();
    m_states[StateType::GRAPH] = new GraphState();
    m_states[StateType::INFO]  = new InfoState();

    // Wire up the header "i" icon to open the Info screen from any state.
    // Must be registered AFTER states are allocated so the lambda can safely
    // dereference m_states[StateType::INFO].
    m_interface.setInfoCallback([this] {
        StateType previousType = StateType::MODE_SELECT;
        for (const auto& kv : m_states) {
            if (kv.second == m_currentState) { previousType = kv.first; break; }
        }
        static_cast<InfoState*>(m_states[StateType::INFO])->setPreviousStateType(previousType);
        changeState(StateType::INFO);
    });

    Preferences preferences;
    preferences.begin("sensorsphere", true);
    m_resumeOnlineMeasurement = preferences.getBool("measuring", false);
    m_sampleRateHz = preferences.getUInt("rate", 10);
    preferences.end();

    changeState(m_resumeOnlineMeasurement ? StateType::CONFIG_WIFI : StateType::MODE_SELECT);
}

void Context::persistOnlineConfiguration() {
    String encoded;
    for (auto* unit : SensorRegistry::getConnectedUnits()) {
        if (encoded.length()) encoded += ';';
        encoded += unit->getModel();
        encoded += ':';
        for (const auto& property : unit->getConfiguration()) encoded += property.isActive ? '1' : '0';
    }
    Preferences preferences;
    preferences.begin("sensorsphere", false);
    preferences.putString("config", encoded);
    preferences.end();
}

void Context::restoreOnlineConfiguration() {
    Preferences preferences;
    preferences.begin("sensorsphere", true);
    String encoded = preferences.getString("config", "");
    preferences.end();
    if (encoded.length() == 0) return;

    for (auto* unit : SensorRegistry::getConnectedUnits()) {
        String prefix = unit->getModel() + ':';
        int start = encoded.indexOf(prefix);
        if (start < 0) continue;
        start += prefix.length();
        auto& configuration = unit->getConfiguration();
        for (size_t i = 0; i < configuration.size() && start + static_cast<int>(i) < encoded.length(); ++i) {
            char value = encoded[start + i];
            if (value == ';') break;
            configuration[i].isActive = value == '1';
        }
    }
}

void Context::setOnlineMeasurementActive(bool active) {
    Preferences preferences;
    preferences.begin("sensorsphere", false);
    preferences.putBool("measuring", active);
    preferences.putUInt("rate", m_sampleRateHz);
    preferences.end();
    m_resumeOnlineMeasurement = active;
}

void Context::loop() {
    bool wokeFromTouch = PowerManager::update();

    // Periodic battery peak sampling (every 60 seconds) regardless of active state
    static uint32_t s_lastPeakSample = 0;
    uint32_t now = millis();
    if (now - s_lastPeakSample >= 60000) {
        s_lastPeakSample = now;
        updateBatteryPeakVoltage();
    }

    if (wokeFromTouch) {
        // The touch that woke the screen is consumed; don't let the state act on
        // it. Refresh the display, but keep background work (storage) running.
        m_interface.redraw();
    } else if (m_currentState) {
        m_currentState->loop(*this);
    }

    m_interface.loop(m_currentState);

    DataStorage::update();
    MQTT::loop();
}

void Context::changeState(StateType stateType) {
    auto nextState = m_states.find(stateType);
    if (nextState == m_states.end() || nextState->second == nullptr) {
        LOGLN("Context: requested state is not registered");
        return;
    }
    if (m_currentState) {
        LOG("Context: Exiting state ");
        LOGLN(m_currentState->getName());
        m_currentState->exit(*this);
    }
    m_currentState = nextState->second;
    switch (stateType) {
        case StateType::MODE_SELECT:
            MQTT::disableRadio();
            Bottom2Led::startModeSelection();
            break;
        case StateType::CONFIG_WIFI:
        case StateType::HANDSHAKE:
        case StateType::IDLE:
        case StateType::CONFIG_TEST:
        case StateType::MEASURING:
            MQTT::enableRadio();
            Bottom2Led::setColor(0, 72, 255);
            break;
        case StateType::DEMO:
        case StateType::GRAPH:
            MQTT::disableRadio();
            Bottom2Led::setColor(156, 0, 255);
            break;
        case StateType::FIELD_LOGGING:
            MQTT::disableRadio();
            Bottom2Led::setColor(0, 220, 72);
            break;
        case StateType::INFO:
            // Keep LEDs and radio in whatever state they were; INFO is an overlay.
            break;
    }
    if (m_currentState) {
        LOG("Context: Entering state ");
        LOGLN(m_currentState->getName());

        // Slow states block in enter() (WiFi autoConnect, I2C sensor probing).
        // Draw an immediate loading screen first so the tap feels responsive
        // and users don't keep pressing thinking nothing happened.
        switch (stateType) {
            case StateType::CONFIG_WIFI:
                m_interface.drawLoadingScreen(M5.Lcd.color565(23, 104, 172), "Starting Wi-Fi...");
                break;
            case StateType::DEMO:
                m_interface.drawLoadingScreen(M5.Lcd.color565(126, 65, 180), "Detecting sensors...");
                break;
            case StateType::FIELD_LOGGING:
                m_interface.drawLoadingScreen(M5.Lcd.color565(17, 132, 101), "Detecting sensors...");
                break;
            default:
                break;
        }

        m_currentState->enter(*this);
    }

    m_interface.redraw();
}

void Context::onMessageReceived(const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json) {
    if (m_currentState) m_currentState->onMQTTMessage(*this, topic, json);
}
} // namespace Core2Client
