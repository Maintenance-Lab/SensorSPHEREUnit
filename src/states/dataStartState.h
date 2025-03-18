#pragma once
#include "state.h"

namespace Core2Client {
class DataStartState : public State {
  public:
    DataStartState() {}
    virtual ~DataStartState() {}

    void onEnter(Context& ctx) override;
    void onUpdate(Context& ctx) override;
    void onExit(Context& ctx) override;

    DEFINE_STATE_NAME(DataStartState);
};
} // namespace Core2Client