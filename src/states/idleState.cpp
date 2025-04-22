#include "idleState.h"
#include "communication.h"
#include "context.h"
#include "utils/logging.h"
#include "MQTTTopic.h"

namespace Core2Client {
void IdleState::enter(Context& ctx) {
}

void IdleState::loop(Context& ctx) {
    m_heartbeatExecutor.update();

    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void IdleState::exit(Context& ctx) {}
void IdleState::draw(Interface& ctx) {}
void IdleState::onMQTTMessage(Context& ctx, const MQTTTopic& topic, const String& message) {
    if (topic.doesStrippedTopicMatch("validateConfiguration")) {
        LOGLN("[State] ");
        ctx.changeState(StateType::CONFIG_TEST);
    } else if (topic.doesStrippedTopicMatch("start") && ctx.m_configValidated) {
        LOGLN("[State] Start command received");
        ctx.changeState(StateType::MEASURING);
    }
}

void IdleState::heartbeat() { Communication::heartbeat(); }
} // namespace Core2Client