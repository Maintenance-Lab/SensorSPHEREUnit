#include "handshakeState.h"
#include "MQTT.h"
#include "MQTTTopic.h"
#include "communication.h"
#include "context.h"
#include "sensorRegistry.h"
#include "utils/logging.h"

namespace Core2Client {
HandshakeState::HandshakeState() : m_timeoutGuard(handshakeTimeout) {
    MQTT::subscribe(MQTTTopic::create("op", "handshake/ack"));
    LOGLN(MQTTTopic::create("op", "handshake/ack").getTopic().c_str());
}

void HandshakeState::enter(Context& ctx) {
    SensorRegistry::gatherConnectedSensors();
    MQTT::subscribe(MQTTTopic::create("op", "handshake/ack"));
    m_timeoutGuard.start();

    Communication::initialize();
    Communication::handshake();
}

void HandshakeState::loop(Context& ctx) {
    if (m_timeoutGuard.hasTimedOut()) {
        LOGLN("[State] Handshake timeout retrying...");
        Communication::handshake();
    MQTT::subscribe(MQTTTopic::create("op", "handshake/ack"));

        m_timeoutGuard.reset();
    }
}
void HandshakeState::exit(Context& ctx) {}

void HandshakeState::draw(Interface& ctx) {}
void HandshakeState::onMQTTMessage(Context& ctx, const MQTTTopic& topic, const String& message) {
    LOG("[State] Handshake message received: ");
    LOGLN(topic.getTopic().c_str());
    if (topic.doesStrippedTopicMatch("handshake/ack")) {
        LOGLN("[State] Handshake ACK received");
        ctx.changeState(StateType::IDLE);
    }
}
} // namespace Core2Client