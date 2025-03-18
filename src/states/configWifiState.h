#pragma once
#include "state.h"

namespace Core2Client {
class ConfigWifiState : public State {
  public:
  ConfigWifiState() {}
    virtual ~ConfigWifiState() {}

    void onEnter(Context& ctx) override;
    void onUpdate(Context& ctx) override;
    void onExit(Context& ctx) override;

    DEFINE_STATE_NAME(ConfigWifiState);
};
} // namespace Core2Client