#include "idleState.h"
#include "context.h"

namespace Core2Client {
void IdleState::enter(Context& ctx) {}

void IdleState::loop(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void IdleState::exit(Context& ctx) {}
void IdleState::draw(Interface& ctx) {}
} // namespace Core2Client