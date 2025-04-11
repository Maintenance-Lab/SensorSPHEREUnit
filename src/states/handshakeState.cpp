#include "handshakeState.h"
#include "communication.h"
#include "context.h"
#include "utils/logging.h"
#include "MQTTTopic.h"

namespace Core2Client {
void HandshakeState::enter(Context& ctx) {
    m_timeoutGuard.start();
    
    Communication::initialize();
    Communication::handshake();
}

void HandshakeState::loop(Context& ctx) {
    if(m_timeoutGuard.hasTimedOut()) {
        LOGLN("[State] Handshake timeout retrying...");
        Communication::handshake();
        m_timeoutGuard.reset();
    }
}
void HandshakeState::exit(Context& ctx) {}
void HandshakeState::draw(Interface& ctx) {}
void HandshakeState::onMQTTMessage(Context& ctx, const MQTTTopic& topic, const String& message) {
    if(topic.doesStrippedTopicMatch("handshake/ack")) {
        LOGLN("[State] Handshake ACK received");
        ctx.changeState(StateType::IDLE);
    }
}
} // namespace Core2Client