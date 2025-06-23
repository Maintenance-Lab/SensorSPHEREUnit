#include "states/measuringState.h"
#include "communication/MQTT.h"
#include "communication/MQTTTopic.h"
#include "core/context.h"
#include "sensors/sensorRegistry.h"
#include "storage/dataStorage.h"
#include "utils/logging.h"

namespace Core2Client {
MeasuringState::MeasuringState() { m_stopTopic = MQTTTopic::create(MQTTCategories::OPERATION, MQTTTopics::STOP); }

void MeasuringState::enter(Context& ctx) { MQTT::subscribe(m_stopTopic); }

void MeasuringState::loop(Context& ctx) { SensorRegistry::gatherDataLoop(); }

void MeasuringState::exit(Context& ctx) { MQTT::unsubscribe(m_stopTopic); }

void MeasuringState::draw(Interface& ctx) {}
void MeasuringState::onMQTTMessage(Context& ctx, const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json) {
    if (topic.doesStrippedTopicMatch(MQTTTopics::STOP)) {
        LOGLN("[State] Stop command received");
        ctx.changeState(StateType::IDLE);
    }
}
} // namespace Core2Client