#pragma once
#include "state.h"

namespace Core2Client {
class ConfigTestDoneState : public State {
  public:
    ConfigTestDoneState() {}
    virtual ~ConfigTestDoneState() {}

    void onEnter(Context& ctx) override;
    void onUpdate(Context& ctx) override;
    void onExit(Context& ctx) override;

    DEFINE_STATE_NAME(ConfigTestDoneState);
};
} // namespace Core2Client