#pragma once
#include "state.h"
#include "utils/timeoutGuard.h"

namespace Core2Client {
constexpr uint32_t handshakeTimeout = 20000; // 20 seconds

class HandshakeState : public State {
  public:
    HandshakeState() : m_timeoutGuard(handshakeTimeout) {}
    virtual ~HandshakeState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    void onMQTTMessage(Context& ctx, const MQTTTopic& topic, const String& message) override;

    DEFINE_STATE_NAME(HandshakeState);

  private:
    TimeoutGuard m_timeoutGuard;
};
} // namespace Core2Client