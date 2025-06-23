#pragma once
#include "state.h"

namespace Core2Client {
class ConfigTestState : public State {
  public:
    ConfigTestState() {}
    virtual ~ConfigTestState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;

    DEFINE_STATE_NAME(ConfigTestState);

  private:
    unsigned long m_startTime = 0;
    unsigned long m_iterations = 0;
};
} // namespace Core2Client