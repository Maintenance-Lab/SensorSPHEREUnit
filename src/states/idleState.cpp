#include "idleState.h"
#include "context.h"

namespace Core2Client {
void IdleState::onEnter(Context& ctx) {}

void IdleState::onUpdate(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void IdleState::onExit(Context& ctx) {}
} // namespace Core2Client