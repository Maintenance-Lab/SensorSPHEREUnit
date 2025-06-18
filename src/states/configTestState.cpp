#include "configTestState.h"
#include "core/context.h"

namespace Core2Client {
void ConfigTestState::enter(Context& ctx) {}

void ConfigTestState::loop(Context& ctx) {
    ctx.m_configValidated = true;
    ctx.changeState(StateType::IDLE);
}

void ConfigTestState::exit(Context& ctx) {}
void ConfigTestState::draw(Interface& ctx) {}
} // namespace Core2Client