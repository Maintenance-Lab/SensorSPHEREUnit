#pragma once
#include "state.h"

namespace Core2Client {
class IdleState : public State {
  public:
    IdleState() {}
    virtual ~IdleState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    
    DEFINE_STATE_NAME(IdleState);
};
} // namespace Core2Client