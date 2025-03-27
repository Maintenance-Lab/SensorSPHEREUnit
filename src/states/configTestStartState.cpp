#include "configTestStartState.h"
#include "context.h"

namespace Core2Client {
void ConfigTestStartState::enter(Context& ctx) {}

void ConfigTestStartState::loop(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void ConfigTestStartState::exit(Context& ctx) {}
void ConfigTestStartState::draw(Interface& ctx) {}
} // namespace Core2Client