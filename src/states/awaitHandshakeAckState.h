#pragma once
#include "state.h"

namespace Core2Client {
class AwaitHandshakeAckState : public State {
  public:
    AwaitHandshakeAckState() {}
    virtual ~AwaitHandshakeAckState() {}

    void onEnter(Context& ctx) override;
    void onUpdate(Context& ctx) override;
    void onExit(Context& ctx) override;

    DEFINE_STATE_NAME(AwaitHandshakeAckState);
};
} // namespace Core2Client