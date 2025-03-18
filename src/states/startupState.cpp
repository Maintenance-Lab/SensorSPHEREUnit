#include "startupState.h"
#include "context.h"

namespace Core2Client {
bool mockSendHello() {
    Serial.println("[Mock] Sending hello (StartupState)...");
    return true;
}

void StartupState::onEnter(Context& ctx) {
    Serial.println("Entering StartupState.");
    mockSendHello();
}

void StartupState::onUpdate(Context& ctx) {
    // If sendHello was successful, transition to awaiting ack
    // We'll just move immediately for demonstration:
    // (In real code, maybe you'd check for success, or wait for WiFi, etc.)
    ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void StartupState::onExit(Context& ctx) {}
} // namespace Core2Client