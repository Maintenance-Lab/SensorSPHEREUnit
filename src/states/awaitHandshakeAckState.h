#pragma once
#include "state.h"

namespace Core2Client {
class AwaitHandshakeAckState : public State {
  public:
    AwaitHandshakeAckState() {}
    virtual ~AwaitHandshakeAckState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;

    DEFINE_STATE_NAME(AwaitHandshakeAckState);
};
} // namespace Core2Client