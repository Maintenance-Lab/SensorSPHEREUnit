#pragma once
#include "state.h"

namespace Core2Client {
class ConfigTestDoneState : public State {
  public:
    ConfigTestDoneState() {}
    virtual ~ConfigTestDoneState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;

    DEFINE_STATE_NAME(ConfigTestDoneState);
};
} // namespace Core2Client