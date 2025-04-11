#include "measuringState.h"
#include "context.h"
#include "utils/logging.h"
#include "MQTTTopic.h"
#include "MQTT.h"
#include "dataStorage.h"

namespace Core2Client {
void MeasuringState::enter(Context& ctx) {}

void MeasuringState::loop(Context& ctx) {
    String data = "{\"test\":5}";
    DataStorage::storeData(data);
}

void MeasuringState::exit(Context& ctx) {}
void MeasuringState::draw(Interface& ctx) {}
void MeasuringState::onMQTTMessage(Context& ctx, const MQTTTopic& topic, const String& message) {
    if(topic.doesStrippedTopicMatch("stop")) {
        LOGLN("[State] Stop command received");
        ctx.changeState(StateType::IDLE);
    }
}
} // namespace Core2Client