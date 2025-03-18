#pragma once
#include "state.h"

namespace Core2Client {
class StartupState : public State {
  public:
    StartupState() {}
    virtual ~StartupState() {}

    void onEnter(Context& ctx) override;
    void onUpdate(Context& ctx) override;
    void onExit(Context& ctx) override;

    DEFINE_STATE_NAME(StartupState);
};
} // namespace Core2Client