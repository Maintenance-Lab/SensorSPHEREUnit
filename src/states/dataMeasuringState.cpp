#include "dataMeasuringState.h"
#include "context.h"

namespace Core2Client {
void DataMeasuringState::onEnter(Context& ctx) {}

void DataMeasuringState::onUpdate(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void DataMeasuringState::onExit(Context& ctx) {}
} // namespace Core2Client