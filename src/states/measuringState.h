#pragma once
#include "state.h"
#include "communication/MQTTTopic.h"

namespace Core2Client {
class MeasuringState : public State {
  public:
    MeasuringState();
    virtual ~MeasuringState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    void onMQTTMessage(Context& ctx, const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json) override;

    DEFINE_STATE_NAME(MeasuringState);

  private:
    MQTTTopic m_stopTopic;
    uint32_t m_lastSample = 0;
    uint32_t m_startedAt = 0;
    uint32_t m_sampleRateHz = 10;
};
} // namespace Core2Client
