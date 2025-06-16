#pragma once
#include "state.h"

namespace Core2Client {
class MeasuringState : public State {
  public:
    MeasuringState();
    virtual ~MeasuringState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    void onMQTTMessage(Context& ctx, const MQTTTopic& topic, const StaticJsonDocument<MAX_JSON_SIZE>& json) override;
    
    DEFINE_STATE_NAME(MeasuringState);
};
} // namespace Core2Client