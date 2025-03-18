#include "awaitHelloAckState.h"
#include "context.h"

namespace Core2Client {
void AwaitHelloAckState::onEnter(Context& ctx) {}

void AwaitHelloAckState::onUpdate(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void AwaitHelloAckState::onExit(Context& ctx) {}
} // namespace Core2Client