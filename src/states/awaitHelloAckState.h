#pragma once
#include "state.h"

namespace Core2Client {
class AwaitHelloAckState : public State {
  public:
    AwaitHelloAckState() {}
    virtual ~AwaitHelloAckState() {}

    void onEnter(Context& ctx) override;
    void onUpdate(Context& ctx) override;
    void onExit(Context& ctx) override;

    DEFINE_STATE_NAME(AwaitHelloAckState);
};
} // namespace Core2Client