#include "handshakeState.h"
#include "MQTTTopic.h"
#include "communication.h"
#include "context.h"
#include "utils/logging.h"
#include "MQTT.h"
#include "sensorRegistry.h"

namespace Core2Client {
void HandshakeState::enter(Context& ctx) {
    MQTT::subscribe(MQTTTopic::create("op", "handshake/ack"));

    SensorRegistry::gatherConnectedSensors();

    m_timeoutGuard.start();

    Communication::initialize();
    Communication::handshake();
}

void HandshakeState::loop(Context& ctx) {
    if (m_timeoutGuard.hasTimedOut()) {
        LOGLN("[State] Handshake timeout retrying...");
        Communication::handshake();
        m_timeoutGuard.reset();
    }
}
void HandshakeState::exit(Context& ctx) {
    MQTT::unsubscribe(MQTTTopic::create("op", "handshake/ack"));
}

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