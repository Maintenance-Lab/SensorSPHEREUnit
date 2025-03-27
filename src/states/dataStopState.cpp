#include "dataStopState.h"
#include "context.h"

namespace Core2Client {
void DataStopState::enter(Context& ctx) {}

void DataStopState::loop(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void DataStopState::exit(Context& ctx) {}
void DataStopState::draw(Interface& ctx) {}
} // namespace Core2Client