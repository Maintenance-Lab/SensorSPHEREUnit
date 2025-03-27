#include "handshakeState.h"
#include "communication.h"
#include "context.h"


namespace Core2Client {
void HandshakeState::enter(Context& ctx) {
    Communication::initialize();
    Communication::handshake();
    ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void HandshakeState::loop(Context& ctx) {}
void HandshakeState::exit(Context& ctx) {}
void HandshakeState::draw(Interface& ctx) {}
} // namespace Core2Client