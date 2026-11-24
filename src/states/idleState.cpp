#include "idleState.h"
#include "communication/MQTT.h"
#include "communication/MQTTTopic.h"
#include "communication/communication.h"
#include "communication/messages.h"
#include "core/context.h"
#include "sensors/sensorRegistry.h"
#include "utils/logging.h"
#include <ArduinoJson.h>

namespace Core2Client {
IdleState::IdleState() : m_heartbeatExecutor(30000, [this] { heartbeat(); }) {
    m_validateConfigTopic = MQTTTopic::create(MQTTCategories::OPERATION, MQTTTopics::VALIDATECONFIGURATION);
    m_startTopic = MQTTTopic::create(MQTTCategories::OPERATION, MQTTTopics::START);
}

void IdleState::enter(Context& ctx) {
    MQTT::subscribe(m_validateConfigTopic);
    MQTT::subscribe(m_startTopic);
}

void IdleState::loop(Context& ctx) {
    m_heartbeatExecutor.update();

    if (M5.BtnC.wasPressed()) ctx.changeState(StateType::MODE_SELECT);

    // ctx.changeState(StateType::AWAIT_HELLO_ACK);
}

void IdleState::exit(Context& ctx) {
    MQTT::unsubscribe(m_validateConfigTopic);
    MQTT::unsubscribe(m_startTopic);
}

void IdleState::draw(Interface& ctx) {
    M5.Lcd.fillRoundRect(12, 92, 296, 91, 8, M5.Lcd.color565(16, 38, 54));
    M5.Lcd.setTextColor(TFT_GREEN);
    M5.Lcd.setTextSize(2);
    M5.Lcd.drawCentreString("ONLINE + READY", 160, 108, 2);
    M5.Lcd.setTextColor(TFT_LIGHTGREY);
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawCentreString("Waiting for a Portal measurement", 160, 143, 2);
    M5.Lcd.fillRoundRect(216, 207, 96, 29, 6, M5.Lcd.color565(49, 55, 72));
    M5.Lcd.setTextColor(TFT_WHITE, M5.Lcd.color565(49, 55, 72));
    M5.Lcd.drawCentreString("C  MENU", 264, 216, 2);
}

void ConfigureUnits(Messages::DeviceConfiguration& config) {
    for (auto& unit : SensorRegistry::getConnectedUnits()) {

        // Get the config for this unit
        auto unitConfigIt =
            std::find_if(config.configurationSettings.begin(), config.configurationSettings.end(),
                         [&](const Messages::UnitConfiguration& uc) {
                             return uc.moduleName == unit->getModel() && uc.manufacturer == unit->getManufacturer();
                         });

        if (unitConfigIt == config.configurationSettings.end()) {
            continue; // No matching config — skip this unit
        }

        auto& unitConfiguration = *unitConfigIt;
        Messages::Sensor& sensor =
            unitConfiguration.sensors[0]; // For now we only have one sensor per unit called "main"

        // Iterate over the unit's properties
        for (auto& property : unit->getConfiguration()) {
            Messages::Measurement* measurement = findMeasurementByType(sensor, property.type);

            if (measurement) {
                // Any other properties that we want to configure should be added here
                property.isActive = measurement->active;
            }
        }
    }
}

void IdleState::onMQTTMessage(Context& ctx, const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json) {
    if (topic.doesStrippedTopicMatch(MQTTTopics::VALIDATECONFIGURATION)) {
        LOGLN("[State] Validate configuration command received");
        Messages::DeviceConfiguration config = Messages::parseDeviceConfiguration(json);
        ConfigureUnits(config);
        ctx.persistOnlineConfiguration();

        ctx.changeState(StateType::CONFIG_TEST);
    } else if (topic.doesStrippedTopicMatch(MQTTTopics::START)) {
        if (START_WITHOUT_VALIDATION || ctx.m_configValidated) {
            uint32_t sampleRate = json["sampleRate"] | 10;
            if (sampleRate < 1) sampleRate = 1;
            if (sampleRate > 100) sampleRate = 100;
            ctx.m_sampleRateHz = sampleRate;
            ctx.persistOnlineConfiguration();
            ctx.setOnlineMeasurementActive(true);
            LOGLN("[State] Start command received");
            ctx.changeState(StateType::MEASURING);
        } else {
            LOGLN("[State] Start command received but configuration not validated");
        }
    }
}

void IdleState::heartbeat() { Communication::heartbeat(); }
} // namespace Core2Client
