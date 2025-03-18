#pragma once
#include "state.h"

namespace Core2Client {
class ConfigTestStartState : public State {
  public:
    ConfigTestStartState() {}
    virtual ~ConfigTestStartState() {}

    void onEnter(Context& ctx) override;
    void onUpdate(Context& ctx) override;
    void onExit(Context& ctx) override;

    DEFINE_STATE_NAME(ConfigTestStartState);
};
} // namespace Core2Client