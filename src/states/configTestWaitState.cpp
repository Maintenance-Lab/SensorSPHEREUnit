#include "configTestWaitState.h"
#include "context.h"

namespace Core2Client {
void ConfigTestWaitState::onEnter(Context& ctx) {}

void ConfigTestWaitState::onUpdate(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void ConfigTestWaitState::onExit(Context& ctx) {}
} // namespace Core2Client