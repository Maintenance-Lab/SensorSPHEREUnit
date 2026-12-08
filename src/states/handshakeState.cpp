#include "states/handshakeState.h"
#include "communication/MQTT.h"
#include "communication/MQTTTopic.h"
#include "communication/communication.h"
#include "communication/mqttCredentials.h"
#include "core/context.h"
#include "sensors/sensorRegistry.h"
#include "utils/logging.h"
#include "utils/constants.h"

namespace Core2Client {
HandshakeState::HandshakeState() : m_timeoutGuard(handshakeTimeout) {
    m_handshakeAckTopic = MQTTTopic::create(MQTTCategories::OPERATION, MQTTTopics::HANDSHAKEACK);
}

void HandshakeState::enter(Context& ctx) {
    MQTT::subscribe(m_handshakeAckTopic);

    SensorRegistry::gatherConnectedSensors();
    m_resumePending = ctx.shouldResumeOnlineMeasurement();
    if (m_resumePending) ctx.restoreOnlineConfiguration();
    m_timeoutGuard.start();

    Communication::initialize();
    Communication::handshake();
}

void HandshakeState::loop(Context& ctx) {
    if (M5.BtnC.wasPressed()) {
        ctx.setOnlineMeasurementActive(false);
        ctx.changeState(StateType::MODE_SELECT);
        return;
    }

    // Broker refused our MQTT credentials (wrong or revoked): tell the user and
    // let them re-enter them via the setup portal with button A.
    bool rejected = MQTT::areCredentialsRejected();
    if (rejected != m_credentialsRejected) {
        m_credentialsRejected = rejected;
        ctx.getInterface().redraw();
    }
    if (rejected && M5.BtnA.wasPressed()) {
        MqttCredentials::clear();
        ctx.changeState(StateType::CONFIG_WIFI);
        return;
    }
    if (m_resumePending && MQTT::getConnectionStatus() == ConnectionStatus::MQTTCONNECTED) {
        Communication::handshake();
        ctx.changeState(StateType::MEASURING);
        return;
    }
    if (m_timeoutGuard.hasTimedOut()) {
        LOGLN("[State] Handshake timeout retrying...");
        Communication::handshake();
        MQTT::subscribe(m_handshakeAckTopic);

        m_timeoutGuard.reset();
    }
}
void HandshakeState::exit(Context& ctx) { MQTT::unsubscribe(m_handshakeAckTopic); }

void HandshakeState::draw(Interface& ctx) {
    M5.Lcd.fillRoundRect(12, 92, 296, 91, 8, M5.Lcd.color565(16, 38, 54));
    if (m_credentialsRejected) {
        M5.Lcd.setTextColor(TFT_RED);
        M5.Lcd.setTextSize(2);
        M5.Lcd.drawCentreString("LOGIN REJECTED", 160, 108, 2);
        M5.Lcd.setTextColor(TFT_LIGHTGREY);
        M5.Lcd.setTextSize(1);
        M5.Lcd.drawCentreString("Gateway refused MQTT credentials", 160, 143, 2);
        M5.Lcd.fillRoundRect(8, 207, 120, 29, 6, M5.Lcd.color565(49, 55, 72));
        M5.Lcd.setTextColor(TFT_WHITE, M5.Lcd.color565(49, 55, 72));
        M5.Lcd.drawCentreString("A  RE-ENTER", 68, 216, 2);
    } else {
        M5.Lcd.setTextColor(TFT_CYAN);
        M5.Lcd.setTextSize(2);
        M5.Lcd.drawCentreString("CONNECTING", 160, 108, 2);
        M5.Lcd.setTextColor(TFT_LIGHTGREY);
        M5.Lcd.setTextSize(1);
        M5.Lcd.drawCentreString("Waiting for SensorSPHERE Gateway", 160, 143, 2);
    }
    M5.Lcd.fillRoundRect(216, 207, 96, 29, 6, M5.Lcd.color565(49, 55, 72));
    M5.Lcd.setTextColor(TFT_WHITE, M5.Lcd.color565(49, 55, 72));
    M5.Lcd.drawCentreString("C  MENU", 264, 216, 2);
}
void HandshakeState::onMQTTMessage(Context& ctx, const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json) {
    if (topic.doesStrippedTopicMatch(MQTTTopics::HANDSHAKEACK) && json.containsKey("status")) {
        const char* status = json["status"];
        LOGLN("[State] Handshake ACK received with status: " + String(status));
        if (strcmp(status, "idle") == 0) {
            ctx.changeState(ctx.shouldResumeOnlineMeasurement() ? StateType::MEASURING : StateType::IDLE);
        } else if (strcmp(status, "measuring") == 0) {
            ctx.setOnlineMeasurementActive(true);
            ctx.changeState(StateType::MEASURING);
        }
    }
}
} // namespace Core2Client
