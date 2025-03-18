#pragma once
#include "state.h"

namespace Core2Client {
class ConfigTestWaitState : public State {
  public:
    ConfigTestWaitState() {}
    virtual ~ConfigTestWaitState() {}

    void onEnter(Context& ctx) override;
    void onUpdate(Context& ctx) override;
    void onExit(Context& ctx) override;

    DEFINE_STATE_NAME(ConfigTestWaitState);
};
} // namespace Core2Client