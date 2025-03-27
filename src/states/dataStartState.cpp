#include "dataStartState.h"
#include "context.h"

namespace Core2Client {
void DataStartState::enter(Context& ctx) {}

void DataStartState::loop(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void DataStartState::exit(Context& ctx) {}
void DataStartState::draw(Interface& ctx) {}
} // namespace Core2Client