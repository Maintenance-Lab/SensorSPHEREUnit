#include "idleState.h"
#include "communication/MQTT.h"
#include "communication/MQTTTopic.h"
#include "communication/communication.h"
#include "core/context.h"
#include "utils/logging.h"
#include <ArduinoJson.h>

namespace Core2Client {
IdleState::IdleState() : m_heartbeatExecutor(30000, [this] { heartbeat(); }) {
    MQTT::subscribe(MQTTTopic::create("op", "validateConfiguration"));
    MQTT::subscribe(MQTTTopic::create("op", "start"));
}

void IdleState::enter(Context& ctx) {}

void IdleState::loop(Context& ctx) {
    m_heartbeatExecutor.update();

    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void IdleState::exit(Context& ctx) {}
void IdleState::draw(Interface& ctx) {}
void IdleState::onMQTTMessage(Context& ctx, const MQTTTopic& topic, const StaticJsonDocument<MAX_JSON_SIZE>& json) {
    if (topic.doesStrippedTopicMatch("validateConfiguration")) {
        LOGLN("[State] Validate configuration command received");

        ctx.changeState(StateType::CONFIG_TEST);
    } else if (topic.doesStrippedTopicMatch("start")) {
        if (ctx.m_configValidated) {
            LOGLN("[State] Start command received");
            ctx.changeState(StateType::MEASURING);
        } else {
            LOGLN("[State] Start command received but configuration not validated");
        }
    }
}

void IdleState::heartbeat() { Communication::heartbeat(); }
} // namespace Core2Client