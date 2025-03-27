#pragma once
#include "state.h"

namespace Core2Client {
class ConfigTestStartState : public State {
  public:
    ConfigTestStartState() {}
    virtual ~ConfigTestStartState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    
    DEFINE_STATE_NAME(ConfigTestStartState);
};
} // namespace Core2Client