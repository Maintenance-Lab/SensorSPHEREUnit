#include "configTestState.h"
#include "communication/communication.h"
#include "core/context.h"
#include "sensors/sensorRegistry.h"
#include "storage/dataStorage.h"
#include "utils/constants.h"
#include "utils/logging.h"

namespace Core2Client {
void ConfigTestState::enter(Context& ctx) {
    DataStorage::enableDryRun(true);
    ctx.m_configValidated = false;
    m_startTime = millis();
    m_iterations = 0;
    LOG("[ConfigTestState] Gathering data for 5");
    LOG(CONFIGURATION_VALIDATION_DURATION);
    LOGLN("ms (dry-run)...");
}

void ConfigTestState::loop(Context& ctx) {
    unsigned long now = millis();

    SensorRegistry::gatherDataLoop();
    m_iterations++;

    if (!ctx.m_configValidated && now - m_startTime >= CONFIGURATION_VALIDATION_DURATION) {
        Communication::validateConfigurationResult((float)m_iterations / CONFIGURATION_VALIDATION_DURATION / 1000);

        ctx.m_configValidated = true;
        ctx.changeState(StateType::IDLE);
    }
}

void ConfigTestState::exit(Context& ctx) {
    DataStorage::enableDryRun(false);
    Serial.println("[ConfigTestState] Test finished. Dry-run disabled.");
}
void ConfigTestState::draw(Interface& ctx) {}
} // namespace Core2Client