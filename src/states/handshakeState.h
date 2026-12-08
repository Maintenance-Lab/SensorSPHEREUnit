#pragma once
#include "state.h"
#include "utils/timeoutGuard.h"
#include "communication/MQTTTopic.h"

namespace Core2Client {
constexpr uint32_t handshakeTimeout = 20000; // 20 seconds

class HandshakeState : public State {
  public:
    HandshakeState();
    virtual ~HandshakeState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    void onMQTTMessage(Context& ctx, const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json) override;

    DEFINE_STATE_NAME(HandshakeState);

  private:
    TimeoutGuard m_timeoutGuard;
    MQTTTopic m_handshakeAckTopic;
    bool m_resumePending = false;
    bool m_credentialsRejected = false; // last value drawn on screen
};
} // namespace Core2Client
