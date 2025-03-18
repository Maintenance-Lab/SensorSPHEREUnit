#include "dataStartState.h"
#include "context.h"

namespace Core2Client {
void DataStartState::onEnter(Context& ctx) {}

void DataStartState::onUpdate(Context& ctx) {
    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void DataStartState::onExit(Context& ctx) {}
} // namespace Core2Client