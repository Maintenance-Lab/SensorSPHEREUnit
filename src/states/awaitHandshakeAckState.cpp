#include "awaitHandshakeAckState.h"
#include "context.h"

namespace Core2Client {
void AwaitHandshakeAckState::enter(Context& ctx) {}

void AwaitHandshakeAckState::loop(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void AwaitHandshakeAckState::exit(Context& ctx) {}
void AwaitHandshakeAckState::draw(Interface& ctx) {}
} // namespace Core2Client