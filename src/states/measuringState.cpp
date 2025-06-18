#include "states/measuringState.h"
#include "communication/MQTT.h"
#include "communication/MQTTTopic.h"
#include "core/context.h"
#include "sensors/sensorRegistry.h"
#include "storage/dataStorage.h"
#include "utils/logging.h"


namespace Core2Client {
MeasuringState::MeasuringState() {}

void MeasuringState::enter(Context& ctx) { MQTT::subscribe(MQTTTopic::create("op", "stop")); }

void MeasuringState::loop(Context& ctx) { SensorRegistry::gatherDataLoop(); }

void MeasuringState::exit(Context& ctx) { MQTT::unsubscribe(MQTTTopic::create("op", "stop")); }

void MeasuringState::draw(Interface& ctx) {}
void MeasuringState::onMQTTMessage(Context& ctx, const MQTTTopic& topic,
                                   const StaticJsonDocument<MAX_JSON_SIZE>& json) {
    if (topic.doesStrippedTopicMatch("stop")) {
        LOGLN("[State] Stop command received");
        ctx.changeState(StateType::IDLE);
    }
}
} // namespace Core2Client