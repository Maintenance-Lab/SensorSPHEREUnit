#pragma once
#include "state.h"

namespace Core2Client {
class IdleState : public State {
  public:
    IdleState() {}
    virtual ~IdleState() {}

    void onEnter(Context& ctx) override;
    void onUpdate(Context& ctx) override;
    void onExit(Context& ctx) override;

    DEFINE_STATE_NAME(IdleState);
};
} // namespace Core2Client