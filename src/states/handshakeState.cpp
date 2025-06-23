#include "states/handshakeState.h"
#include "communication/MQTT.h"
#include "communication/MQTTTopic.h"
#include "communication/communication.h"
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
    m_timeoutGuard.start();

    Communication::initialize();
    Communication::handshake();
}

void HandshakeState::loop(Context& ctx) {
    if (m_timeoutGuard.hasTimedOut()) {
        LOGLN("[State] Handshake timeout retrying...");
        Communication::handshake();
        MQTT::subscribe(m_handshakeAckTopic);

        m_timeoutGuard.reset();
    }
}
void HandshakeState::exit(Context& ctx) { MQTT::unsubscribe(m_handshakeAckTopic); }

void HandshakeState::draw(Interface& ctx) {}
void HandshakeState::onMQTTMessage(Context& ctx, const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json) {
    if (topic.doesStrippedTopicMatch(MQTTTopics::HANDSHAKEACK)) {
        LOGLN("[State] Handshake ACK received");
        ctx.changeState(StateType::IDLE);
    }
}
} // namespace Core2Client