#include "configTestDoneState.h"
#include "context.h"

namespace Core2Client {
void ConfigTestDoneState::onEnter(Context& ctx) {}

void ConfigTestDoneState::onUpdate(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void ConfigTestDoneState::onExit(Context& ctx) {}
} // namespace Core2Client