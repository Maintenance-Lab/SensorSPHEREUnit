#pragma once
#include "state.h"

namespace Core2Client {
class ConfigWifiState : public State {
  public:
  ConfigWifiState() {}
    virtual ~ConfigWifiState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    
    DEFINE_STATE_NAME(ConfigWifiState);
};
} // namespace Core2Client