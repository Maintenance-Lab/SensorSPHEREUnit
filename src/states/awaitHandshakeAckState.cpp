#include "awaitHandshakeAckState.h"
#include "context.h"

namespace Core2Client {
void AwaitHandshakeAckState::onEnter(Context& ctx) {}

void AwaitHandshakeAckState::onUpdate(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void AwaitHandshakeAckState::onExit(Context& ctx) {}
} // namespace Core2Client