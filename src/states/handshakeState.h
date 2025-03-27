#pragma once
#include "state.h"

namespace Core2Client {
class HandshakeState : public State {
  public:
  HandshakeState() {}
    virtual ~HandshakeState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    
    DEFINE_STATE_NAME(HandshakeState);
};
} // namespace Core2Client