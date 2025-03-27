#include "configTestDoneState.h"
#include "context.h"

namespace Core2Client {
void ConfigTestDoneState::enter(Context& ctx) {}

void ConfigTestDoneState::loop(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void ConfigTestDoneState::exit(Context& ctx) {}
void ConfigTestDoneState::draw(Interface& ctx) {}
} // namespace Core2Client