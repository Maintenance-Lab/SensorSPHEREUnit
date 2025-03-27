#pragma once
#include "state.h"

namespace Core2Client {
class DataMeasuringState : public State {
  public:
    DataMeasuringState() {}
    virtual ~DataMeasuringState() {}

    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    
    DEFINE_STATE_NAME(DataMeasuringState);
};
} // namespace Core2Client