#pragma once
#include "state.h"

namespace Core2Client {
class ModeSelectState : public State {
  public:
    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    bool isFullScreen() const override { return true; }
    DEFINE_STATE_NAME(ModeSelectState);

};
} // namespace Core2Client
