#pragma once
#include "state.h"
#include "utils/periodicExecutor.h"

namespace Core2Client {
constexpr uint32_t heartbeatInterval = 10000; // 10 seconds

class IdleState : public State {
  public:
    IdleState();
    virtual ~IdleState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    void onMQTTMessage(Context& ctx, const MQTTTopic& topic, const StaticJsonDocument<MAX_JSON_SIZE>& json) override;

    void heartbeat();

    DEFINE_STATE_NAME(IdleState);

  private:
    PeriodicExecutor m_heartbeatExecutor;
};
} // namespace Core2Client