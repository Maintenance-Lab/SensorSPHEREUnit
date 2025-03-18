#include "handshakeState.h"
#include "context.h"
#include "communication.h"

namespace Core2Client {
void HandshakeState::onEnter(Context& ctx) {
    Communication::sendHello();
}

void HandshakeState::onUpdate(Context& ctx) {
    // If sendHello was successful, transition to awaiting ack
    // We'll just move immediately for demonstration:
    // (In real code, maybe you'd check for success, or wait for WiFi, etc.)
    ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void HandshakeState::onExit(Context& ctx) {}
} // namespace Core2Client