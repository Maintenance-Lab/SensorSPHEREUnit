#include "configTestStartState.h"
#include "context.h"

namespace Core2Client {
void ConfigTestStartState::onEnter(Context& ctx) {}

void ConfigTestStartState::onUpdate(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void ConfigTestStartState::onExit(Context& ctx) {}
} // namespace Core2Client