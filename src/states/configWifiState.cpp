#include "configWifiState.h"
#include "context.h"

namespace Core2Client {
void ConfigWifiState::enter(Context& ctx) {}

void ConfigWifiState::loop(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void ConfigWifiState::exit(Context& ctx) {}
void ConfigWifiState::draw(Interface& ctx) {}
} // namespace Core2Client