#include "configWifiState.h"
#include "context.h"

namespace Core2Client {
void ConfigWifiState::onEnter(Context& ctx) {}

void ConfigWifiState::onUpdate(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void ConfigWifiState::onExit(Context& ctx) {}
} // namespace Core2Client