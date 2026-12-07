#include "states/fieldLoggingState.h"
#include "core/context.h"
#include "sensors/sensorRegistry.h"
#include "storage/battery.h"
#include "storage/dataStorage.h"
#include "storage/fileStorage.h"
#include <M5Core2.h>
#include <esp32-hal-cpu.h>

namespace Core2Client {
namespace {
constexpr uint32_t SAMPLE_RATES[] = {1, 5, 10, 20, 50, 100};
constexpr uint32_t FULL_REFRESH_INTERVAL_MS = 60000;
constexpr uint32_t CPU_FREQ_FULL_MHZ = 240;
constexpr uint32_t CPU_FREQ_LOW_MHZ = 80;

// Underclocking the CPU saves power during logging. It is unsafe for the
// microphone (I2S at 44.1 kHz needs full speed), so only slow down for other
// sensors. SD (SPI) and IMU/TOF (I2C) tolerate 80 MHz fine.
void applyCpuFrequencyForSensor(const String& sensorModel) {
    bool microphone = sensorModel == "Microphone";
    setCpuFrequencyMhz(microphone ? CPU_FREQ_FULL_MHZ : CPU_FREQ_LOW_MHZ);
}

void restoreCpuFrequency() { setCpuFrequencyMhz(CPU_FREQ_FULL_MHZ); }

void drawButton(int x, int width, uint16_t color, const char* text) {
    M5.Lcd.fillRoundRect(x, 199, width, 29, 6, color);
    M5.Lcd.setTextColor(TFT_WHITE, color);
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawCentreString(text, x + width / 2, 208, 2);
}

String elapsedText(uint32_t milliseconds) {
    uint32_t seconds = milliseconds / 1000;
    char value[12];
    snprintf(value, sizeof(value), "%02lu:%02lu:%02lu", seconds / 3600, (seconds / 60) % 60, seconds % 60);
    return String(value);
}
}

void FieldLoggingState::enter(Context& ctx) {
    if (!SensorRegistry::sensorsDiscovered()) SensorRegistry::gatherConnectedSensors();
    m_sensorIndex = 0;
    constrainRateToSensor();
    m_phase = FileStorage::storageAvailable() ? Phase::READY : Phase::ERROR;
    m_lastFullRefresh = millis();
    ctx.getInterface().redraw();
}

void FieldLoggingState::loop(Context& ctx) {
    uint32_t now = millis();
    // While recording the screen is already redrawn every 500 ms (see below), so
    // skip the periodic full refresh there; it could land on a sample slot.
    if (m_phase != Phase::RECORDING && now - m_lastFullRefresh >= FULL_REFRESH_INTERVAL_MS) {
        m_lastFullRefresh = now;
        ctx.getInterface().redraw();
    }

    Event& event = M5.Buttons.event;
    bool tap = event & E_RELEASE;
    bool bottomTap = tap && event.to.y >= 198;
    
    if (m_phase == Phase::READY) {
        // Sensor selection: tap the sensor block (y=52-101)
        if (tap && event.to.y >= 52 && event.to.y < 101) {
            const auto& units = SensorRegistry::getConnectedUnits();
            if (!units.empty()) {
                m_sensorIndex = (m_sensorIndex + 1) % units.size();
                constrainRateToSensor();
                ctx.getInterface().redraw();
            }
        }
        // Sample rate selection: tap the rate block (y=108-190)
        else if (tap && event.to.y >= 108 && event.to.y < 190) {
            selectNextRate();
            ctx.getInterface().redraw();
        }
        // START button
        else if (bottomTap && event.to.x >= 106 && event.to.x < 213) {
            if (!FileStorage::storageAvailable()) {
                m_phase = Phase::ERROR;
            } else {
                const auto& units = SensorRegistry::getConnectedUnits();
                String sensorName = units.empty() ? "none" : units[m_sensorIndex]->getModel();
                m_usingEnvLog = sensorName == "ENV3";
                bool started = false;
                if (!units.empty()) {
                    started = m_usingEnvLog ? m_envLog.begin(SAMPLE_RATES[m_rateIndex])
                                            : DataStorage::beginLocalSession(units[m_sensorIndex]->getProperties());
                }
                if (!started) {
                    m_phase = Phase::ERROR;
                    ctx.getInterface().redraw();
                    return;
                }
                units[m_sensorIndex]->setSamplingRate(SAMPLE_RATES[m_rateIndex]);
                m_phase = Phase::RECORDING;
                m_startedAt = m_lastSample = millis();
                m_lastDisplayUpdate = 0;
                applyCpuFrequencyForSensor(sensorName);
            }
            ctx.getInterface().redraw();
        }
        // MENU button
        else if (bottomTap && event.to.x >= 213) {
            ctx.changeState(StateType::MODE_SELECT);
            return;
        }
        return;
    }

    if (m_phase == Phase::RECORDING) {
        uint32_t interval = 1000 / SAMPLE_RATES[m_rateIndex];
        bool sampled = false;
        if (now - m_lastSample >= interval) {
            m_lastSample += interval;
            const auto& units = SensorRegistry::getConnectedUnits();
            if (!units.empty() && m_usingEnvLog) {
                // Grid slot of this sample (1 = first after START); a failed read leaves a gap.
                uint32_t slot = (m_lastSample - m_startedAt) / interval;
                LiveMeasurement live;
                if (units[m_sensorIndex]->readLiveMeasurement(live))
                    m_envLog.addSample(slot, live.values[0], live.values[1], live.values[2]);
            } else if (!units.empty()) {
                units[m_sensorIndex]->gatherData();
            }
            sampled = true;
        }
        if (bottomTap && event.to.x < 106) {
            if (m_usingEnvLog) m_envLog.addMarker();
            else DataStorage::addMarker();
        }
        if (bottomTap && event.to.x >= 106 && event.to.x < 213) {
            m_finishedElapsed = now - m_startedAt;
            m_finishedFile = sessionFileName(); // before Initialize() renames it to "MQTT"
            if (m_usingEnvLog) {
                m_envLog.end(); // writes the final (partial) rows, so count after it
            } else {
                DataStorage::endLocalSession();
                DataStorage::Initialize(1000, DataStorageType::MQTT_STORAGE);
            }
            m_finishedRecords = sessionRecordCount();
            restoreCpuFrequency();
            for (auto* unit : SensorRegistry::getConnectedUnits()) unit->setSamplingRate(0);
            m_phase = Phase::COMPLETE;
            ctx.getInterface().redraw();
            return;
        }
        // A full redraw takes ~50 ms at the reduced CPU clock. Do it straight
        // after a sample (the interface draws later in this same loop pass) so
        // it uses the gap before the next sample instead of delaying one.
        if (sampled && now - m_lastDisplayUpdate >= 500) {
            m_lastDisplayUpdate = now;
            ctx.getInterface().redraw();
        }
        return;
    }

    if (bottomTap && event.to.x >= 213) {
        ctx.changeState(StateType::MODE_SELECT);
        return;
    }
    if (bottomTap && event.to.x >= 106 && event.to.x < 213) {
        m_phase = FileStorage::storageAvailable() ? Phase::READY : Phase::ERROR;
        ctx.getInterface().redraw();
    }
}

void FieldLoggingState::exit(Context& ctx) {
    (void)ctx;
    if (m_envLog.isActive()) m_envLog.end();
    if (DataStorage::isLocalSessionActive()) {
        DataStorage::endLocalSession();
        DataStorage::Initialize(1000, DataStorageType::MQTT_STORAGE);
    }
    restoreCpuFrequency(); // Always return to full speed when leaving Field mode
    for (auto* unit : SensorRegistry::getConnectedUnits()) unit->setSamplingRate(0);
}

void FieldLoggingState::draw(Interface& interface) {
    uint16_t green = M5.Lcd.color565(17, 132, 101);
    uint16_t panel = M5.Lcd.color565(17, 31, 35);
    M5.Lcd.fillScreen(TFT_BLACK);
    interface.drawHeader(green, "Field Logger");
    interface.drawFooter();

    // Status is now shown in the header as "LOGGING" only during recording
    if (m_phase == Phase::RECORDING) {
        String statusText = "LOGGING";
        M5.Lcd.setTextColor(M5.Lcd.color565(153, 246, 228), green);
        M5.Lcd.drawRightString(statusText, 220, 12, 2);
    }

    M5.Lcd.fillRoundRect(10, 42, 300, 153, 8, panel);
    M5.Lcd.setTextColor(TFT_WHITE, panel);
    if (m_phase == Phase::READY) {
        drawReadySensor();
        drawReadyRate();
        drawButton(112, 96, green, "START");
        drawButton(216, 96, M5.Lcd.color565(49, 55, 72), "MENU");
    } else if (m_phase == Phase::RECORDING) {
        // Timer & RECORDING hoger zetten
        M5.Lcd.fillCircle(27, 58, 7, TFT_RED);
        M5.Lcd.setTextColor(TFT_RED, panel);
        M5.Lcd.setTextSize(2);
        M5.Lcd.setCursor(42, 51);
        M5.Lcd.print("RECORDING");

        // Timer
        M5.Lcd.setTextColor(TFT_WHITE, panel);
        M5.Lcd.setTextSize(3);
        M5.Lcd.drawCentreString(elapsedText(millis() - m_startedAt), 160, 78, 2);

        // File
        M5.Lcd.setTextColor(TFT_WHITE, panel);
        M5.Lcd.setTextSize(1);
        M5.Lcd.setCursor(20, 118);
        M5.Lcd.print("File: ");
        M5.Lcd.print(sessionFileName());
        if (m_usingEnvLog) M5.Lcd.print(" + _min");

        // Sensor
        M5.Lcd.setCursor(20, 136);
        M5.Lcd.print("Sensor: ");
        M5.Lcd.print(SensorRegistry::getConnectedUnits()[m_sensorIndex]->getDisplayName());

        // Hz - groter en niet overlappend
        M5.Lcd.setTextColor(M5.Lcd.color565(153, 246, 228), panel);
        M5.Lcd.setTextSize(2);
        M5.Lcd.drawRightString(String(SAMPLE_RATES[m_rateIndex]) + " Hz", 300, 130, 2);

        // Records - groter & verder naar beneden
        M5.Lcd.setTextColor(TFT_WHITE, panel);
        M5.Lcd.setTextSize(2);
        M5.Lcd.setCursor(20, 168);
        M5.Lcd.print("Records: ");
        M5.Lcd.print(sessionRecordCount());

        // MARK & STOP knoppen (LOGGING is nu status rechtsboven, geen knop)
        drawButton(8, 96, M5.Lcd.color565(49, 55, 72), "MARK");
        drawButton(112, 96, TFT_RED, "STOP");
    } else if (m_phase == Phase::COMPLETE) {
        M5.Lcd.setTextColor(M5.Lcd.color565(94, 234, 212), panel);
        M5.Lcd.setTextSize(2);
        M5.Lcd.drawCentreString("SESSION SAVED", 160, 73, 2);
        M5.Lcd.setTextColor(TFT_WHITE, panel);
        M5.Lcd.setTextSize(1);
        M5.Lcd.setCursor(30, 117); M5.Lcd.print("File: "); M5.Lcd.print(m_finishedFile);
        M5.Lcd.setCursor(30, 140); M5.Lcd.print("Duration: "); M5.Lcd.print(elapsedText(m_finishedElapsed));
        M5.Lcd.setCursor(30, 163); M5.Lcd.print("Records: "); M5.Lcd.print(m_finishedRecords);
        drawButton(112, 96, green, "NEW");
        drawButton(216, 96, M5.Lcd.color565(49, 55, 72), "MENU");
    } else {
        M5.Lcd.setTextColor(TFT_ORANGE, panel);
        M5.Lcd.setTextSize(2);
        M5.Lcd.drawCentreString("CANNOT RECORD", 160, 80, 2);
        M5.Lcd.setTextColor(TFT_LIGHTGREY, panel);
        M5.Lcd.setTextSize(1);
        M5.Lcd.drawCentreString("Insert a FAT32 microSD card", 160, 127, 2);
        M5.Lcd.drawCentreString("then select Retry", 160, 149, 2);
        drawButton(112, 96, green, "RETRY");
        drawButton(216, 96, M5.Lcd.color565(49, 55, 72), "MENU");
    }
}

const String& FieldLoggingState::sessionFileName() const {
    return m_usingEnvLog ? m_envLog.getFileName() : DataStorage::getFileName();
}

// ENV III: 1-second rows written; other sensors: samples recorded.
uint32_t FieldLoggingState::sessionRecordCount() const {
    return m_usingEnvLog ? m_envLog.getRowCount() : DataStorage::getRecordCount();
}

void FieldLoggingState::drawReadySensor() {
    const auto& units = SensorRegistry::getConnectedUnits();
    uint16_t selector = M5.Lcd.color565(28, 72, 69);
    M5.Lcd.fillRoundRect(20, 52, 280, 49, 8, selector);
    M5.Lcd.setTextColor(M5.Lcd.color565(94, 234, 212), selector);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(32, 59);
    M5.Lcd.print("SENSOR");
    M5.Lcd.drawRightString("tap to change >", 286, 59, 2);
    M5.Lcd.setTextColor(TFT_WHITE, selector);
    M5.Lcd.drawCentreString(units.empty() ? "No sensor found" : units[m_sensorIndex]->getDisplayName(), 160, 79, 2);
}

void FieldLoggingState::drawReadyRate() {
    const auto& units = SensorRegistry::getConnectedUnits();
    uint16_t ratePanel = M5.Lcd.color565(20, 88, 77);
    M5.Lcd.fillRoundRect(20, 108, 280, 82, 8, ratePanel);
    M5.Lcd.setTextColor(M5.Lcd.color565(153, 246, 228), ratePanel);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setCursor(32, 115);
    M5.Lcd.print("SAMPLE RATE");
    if (!units.empty()) M5.Lcd.drawRightString("max " + String(units[m_sensorIndex]->getMaxSampleRateHz()) + " Hz", 286, 115, 2);
    M5.Lcd.setTextColor(TFT_WHITE, ratePanel);
    M5.Lcd.setTextSize(3);
    M5.Lcd.drawCentreString(String(SAMPLE_RATES[m_rateIndex]) + " Hz", 160, 140, 2);
}

void FieldLoggingState::constrainRateToSensor() {
    const auto& units = SensorRegistry::getConnectedUnits();
    if (units.empty()) return;
    uint32_t maximum = units[m_sensorIndex]->getMaxSampleRateHz();
    while (m_rateIndex > 0 && SAMPLE_RATES[m_rateIndex] > maximum) --m_rateIndex;
}

void FieldLoggingState::selectNextRate() {
    const auto& units = SensorRegistry::getConnectedUnits();
    uint32_t maximum = units.empty() ? SAMPLE_RATES[0] : units[m_sensorIndex]->getMaxSampleRateHz();
    size_t count = sizeof(SAMPLE_RATES) / sizeof(SAMPLE_RATES[0]);
    for (size_t offset = 1; offset <= count; ++offset) {
        size_t candidate = (m_rateIndex + offset) % count;
        if (SAMPLE_RATES[candidate] <= maximum) {
            m_rateIndex = candidate;
            return;
        }
    }
}
} // namespace Core2Client
