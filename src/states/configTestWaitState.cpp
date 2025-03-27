#include "configTestWaitState.h"
#include "context.h"

namespace Core2Client {
void ConfigTestWaitState::enter(Context& ctx) {}

void ConfigTestWaitState::loop(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void ConfigTestWaitState::exit(Context& ctx) {}
void ConfigTestWaitState::draw(Interface& ctx) {}
} // namespace Core2Client