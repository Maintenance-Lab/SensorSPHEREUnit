#include "states/measuringState.h"
#include "communication/MQTT.h"
#include "communication/MQTTTopic.h"
#include "core/context.h"
#include "sensors/sensorRegistry.h"
#include "storage/dataStorage.h"
#include "utils/logging.h"

namespace Core2Client {
MeasuringState::MeasuringState() { m_stopTopic = MQTTTopic::create(MQTTCategories::OPERATION, MQTTTopics::STOP); }

void MeasuringState::enter(Context& ctx) {
    MQTT::subscribe(m_stopTopic);
    m_lastSample = m_startedAt = millis();
    m_sampleRateHz = ctx.m_sampleRateHz;
    for (auto* unit : SensorRegistry::getConnectedUnits()) unit->setSamplingRate(m_sampleRateHz);
}

void MeasuringState::exit(Context& ctx) {
    MQTT::unsubscribe(m_stopTopic);
    DataStorage::flush();
    for (auto* unit : SensorRegistry::getConnectedUnits()) unit->setSamplingRate(0);
}

void MeasuringState::loop(Context& ctx) {
    uint32_t now = millis();
    uint32_t interval = 1000 / m_sampleRateHz;
    if (now - m_lastSample >= interval) {
        m_lastSample += interval;
        SensorRegistry::gatherDataLoop();
    }
    static uint32_t lastRedraw = 0;
    if (now - lastRedraw >= 1000) {
        lastRedraw = now;
        ctx.getInterface().redraw();
    }
}

void MeasuringState::draw(Interface& interface) {
    (void)interface;
    uint32_t seconds = (millis() - m_startedAt) / 1000;
    char elapsed[12];
    snprintf(elapsed, sizeof(elapsed), "%02lu:%02lu:%02lu", seconds / 3600, (seconds / 60) % 60, seconds % 60);
    M5.Lcd.fillRoundRect(12, 92, 296, 91, 8, M5.Lcd.color565(15, 48, 48));
    M5.Lcd.fillCircle(31, 112, 7, TFT_RED);
    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(48, 103);
    M5.Lcd.print("MEASURING");
    M5.Lcd.setTextColor(M5.Lcd.color565(94, 234, 212));
    M5.Lcd.setTextSize(3);
    M5.Lcd.drawCentreString(elapsed, 160, 137, 2);
    M5.Lcd.setTextColor(TFT_LIGHTGREY);
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawRightString(String(m_sampleRateHz) + " Hz", 292, 109, 2);
    M5.Lcd.drawCentreString("Controlled by SensorSPHERE Portal", 160, 211, 2);
}
void MeasuringState::onMQTTMessage(Context& ctx, const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json) {
    if (topic.doesStrippedTopicMatch(MQTTTopics::STOP)) {
        LOGLN("[State] Stop command received");
        ctx.setOnlineMeasurementActive(false);
        ctx.changeState(StateType::IDLE);
    }
}
} // namespace Core2Client
