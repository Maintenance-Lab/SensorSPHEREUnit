#include "dataMeasuringState.h"
#include "context.h"

namespace Core2Client {
void DataMeasuringState::enter(Context& ctx) {}

void DataMeasuringState::loop(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void DataMeasuringState::exit(Context& ctx) {}
void DataMeasuringState::draw(Interface& ctx) {}
} // namespace Core2Client