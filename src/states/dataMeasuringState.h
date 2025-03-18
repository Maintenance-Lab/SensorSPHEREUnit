#pragma once
#include "state.h"

namespace Core2Client {
class DataMeasuringState : public State {
  public:
    DataMeasuringState() {}
    virtual ~DataMeasuringState() {}

    void onEnter(Context& ctx) override;
    void onUpdate(Context& ctx) override;
    void onExit(Context& ctx) override;

    DEFINE_STATE_NAME(DataMeasuringState);
};
} // namespace Core2Client