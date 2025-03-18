#include "dataStopState.h"
#include "context.h"

namespace Core2Client {
void DataStopState::onEnter(Context& ctx) {}

void DataStopState::onUpdate(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void DataStopState::onExit(Context& ctx) {}
} // namespace Core2Client