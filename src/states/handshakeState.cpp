#include "states/handshakeState.h"
#include "communication/MQTT.h"
#include "communication/MQTTTopic.h"
#include "communication/communication.h"
#include "core/context.h"
#include "sensors/sensorRegistry.h"
#include "utils/logging.h"

namespace Core2Client {
HandshakeState::HandshakeState() : m_timeoutGuard(handshakeTimeout) {
    m_topic = MQTTTopic::create("op", "handshake/ack");
    MQTT::subscribe(m_topic);
}

void HandshakeState::enter(Context& ctx) {
    SensorRegistry::gatherConnectedSensors();
    m_timeoutGuard.start();

    Communication::initialize();
    Communication::handshake();
}

void HandshakeState::loop(Context& ctx) {
    if (m_timeoutGuard.hasTimedOut()) {
        LOGLN("[State] Handshake timeout retrying...");
        Communication::handshake();
        MQTT::subscribe(m_topic);

        m_timeoutGuard.reset();
    }
}
void HandshakeState::exit(Context& ctx) {}

void HandshakeState::draw(Interface& ctx) {}
void HandshakeState::onMQTTMessage(Context& ctx, const MQTTTopic& topic,
                                   const StaticJsonDocument<MAX_JSON_SIZE>& json) {
    LOG("[State] Handshake message received: ");
    LOGLN(topic.getTopic().c_str());
    if (topic.doesStrippedTopicMatch("handshake/ack")) {
        LOGLN("[State] Handshake ACK received");
        ctx.changeState(StateType::IDLE);
    }
}
} // namespace Core2Client