#pragma once
#include "state.h"

namespace Core2Client {
class DataStopState : public State {
  public:
    DataStopState() {}
    virtual ~DataStopState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    
    DEFINE_STATE_NAME(DataStopState);
};
} // namespace Core2Client