#pragma once
#include "state.h"

namespace Core2Client {
class HandshakeState : public State {
  public:
  HandshakeState() {}
    virtual ~HandshakeState() {}

    void onEnter(Context& ctx) override;
    void onUpdate(Context& ctx) override;
    void onExit(Context& ctx) override;

    DEFINE_STATE_NAME(HandshakeState);
};
} // namespace Core2Client