#include "states/fieldLoggingState.h"
#include "core/context.h"
#include "hardware/powerManager.h"
#include "sensors/sensorRegistry.h"
#include "utils/logging.h"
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
constexpr uint32_t MARK_FLASH_MS = 600;
const uint16_t MARK_FLASH_COLOR = 0xFD20; // amber (TFT_ORANGE)
const uint16_t MARKER_TEXT_COLOR = 0xFEA0; // gold
constexpr int16_t TIMER_Y = 78;

// Underclocking the CPU saves power during logging. The microphone (I2S at
// 44.1 kHz) needs full speed, and the IMUs (up to 100 Hz) run at full speed so
// SD writes and screen updates take a third of the time and never delay a
// sample. The slow sensors (ENV III, TOF) log fine at 80 MHz.
void applyCpuFrequencyForSensor(const String& sensorModel) {
    bool fullSpeed = sensorModel == "Microphone" || sensorModel == "IMU_int" || sensorModel == "IMU_ext" ||
                     sensorModel == "BMI270";
    setCpuFrequencyMhz(fullSpeed ? CPU_FREQ_FULL_MHZ : CPU_FREQ_LOW_MHZ);
    PowerManager::setHoldFullSpeed(fullSpeed); // a screen timeout must not drop it to 80 MHz
}

void restoreCpuFrequency() {
    PowerManager::setHoldFullSpeed(false);
    setCpuFrequencyMhz(CPU_FREQ_FULL_MHZ);
}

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
                    Unit* unit = units[m_sensorIndex];
                    started = m_usingEnvLog ? m_envLog.begin(SAMPLE_RATES[m_rateIndex])
                                            : DataStorage::beginLocalSession(unit->getProperties(), unit->getFieldTag(),
                                                                             SAMPLE_RATES[m_rateIndex]);
                }
                if (!started) {
                    m_phase = Phase::ERROR;
                    ctx.getInterface().redraw();
                    return;
                }
                units[m_sensorIndex]->setSamplingRate(SAMPLE_RATES[m_rateIndex]);
                m_phase = Phase::RECORDING;
                // The RECORDING screen is painted at the end of this pass (~110 ms);
                // the sampling grid starts on the next pass, after that paint.
                m_waitingForFirstPaint = true;
                m_missedSlots = 0;
                m_maxLateMs = 0;
                m_markerCount = 0;
                m_markFlashUntil = 0;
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
        if (m_waitingForFirstPaint) {
            m_waitingForFirstPaint = false;
            m_startedAt = m_lastSample = now;
            if (!m_usingEnvLog) DataStorage::setSessionStart(now); // card syncs at +2, +4, +6 ... s
            // Screen update speed: a ~10 ms status update costs no sample when the
            // sensor buffers its samples (MPU6886 FIFO) or when samples are at
            // least 20 ms apart; only direct reads at 100 Hz update once per second.
            // Updates fall at +0.25 s (+0.5 s) offsets, never on the whole even
            // seconds of the card syncs, so the two never add up.
            const auto& sessionUnits = SensorRegistry::getConnectedUnits();
            bool buffered = !sessionUnits.empty() && sessionUnits[m_sensorIndex]->isBufferedSampling();
            bool roomy = 1000 / SAMPLE_RATES[m_rateIndex] >= 20;
            m_statusIntervalMs = (buffered || roomy) ? 500 : 1000;
            m_nextStatusDraw = now + m_statusIntervalMs / 2;
            return;
        }
        uint32_t interval = 1000 / SAMPLE_RATES[m_rateIndex];
        bool sampled = false;
        if (now - m_lastSample >= interval) {
            // Sample once, on the latest slot that has started. If the loop was
            // late by whole slots, skip them (counted in m_missedSlots) instead of
            // reading back-to-back: those reads would return the same sensor value
            // with made-up timestamps.
            uint32_t elapsedSlots = (now - m_lastSample) / interval;
            uint32_t late = now - m_lastSample - interval; // against the first due slot
            if (late > m_maxLateMs) m_maxLateMs = late;
            m_missedSlots += elapsedSlots - 1;
            m_lastSample += elapsedSlots * interval;
            const auto& units = SensorRegistry::getConnectedUnits();
            if (!units.empty() && m_usingEnvLog) {
                // Grid slot of this sample (1 = first after START); skipped or failed reads leave a gap.
                uint32_t slot = (m_lastSample - m_startedAt) / interval;
                LiveMeasurement live;
                if (units[m_sensorIndex]->readLiveMeasurement(live))
                    m_envLog.addSample(slot, live.values[0], live.values[1], live.values[2]);
            } else if (!units.empty()) {
                units[m_sensorIndex]->gatherData();
                DataStorage::serviceLocalSession(); // periodic card sync, in the gap after this sample
            }
            sampled = true;
        }
        if (bottomTap && event.to.x < 106) {
            if (m_usingEnvLog) m_envLog.addMarker();
            else DataStorage::addMarker();
            // Instant feedback: highlight the button with the marker number and
            // show it next to the record count (a ~3 ms redraw).
            m_markerCount++;
            m_markFlashUntil = now + MARK_FLASH_MS;
            if (m_markFlashUntil == 0) m_markFlashUntil = 1;
            drawButton(8, 96, MARK_FLASH_COLOR, ("MARK " + String(m_markerCount)).c_str());
            drawMarkerInfo();
        }
        if (bottomTap && event.to.x >= 106 && event.to.x < 213) {
            // Instant feedback while the last rows are written and the file closed.
            drawButton(112, 96, M5.Lcd.color565(110, 40, 40), "SAVING...");
            m_finishedElapsed = now - m_startedAt;
            m_finishedFile = sessionFileName(); // before Initialize() renames it to "MQTT"
            if (m_usingEnvLog) {
                m_envLog.end(); // writes the final (partial) rows, so count after it
            } else {
                DataStorage::endLocalSession();
                DataStorage::Initialize(1000, DataStorageType::MQTT_STORAGE);
            }
            m_finishedRecords = sessionRecordCount();
            m_finishedMissed = m_missedSlots;
            m_finishedMaxLate = m_maxLateMs;
            // Read before setSamplingRate(0) below resets the unit's counters.
            const auto& units = SensorRegistry::getConnectedUnits();
            m_finishedBuffered = !units.empty() && units[m_sensorIndex]->isBufferedSampling();
            m_finishedLost = units.empty() ? 0 : units[m_sensorIndex]->getLostSamples();
            LOG("[Field] records=");
            LOG(m_finishedRecords);
            LOG(" missedSlots=");
            LOG(m_finishedMissed);
            LOG(" lostSamples=");
            LOG(m_finishedLost);
            LOG(" maxLateMs=");
            LOGLN(m_finishedMaxLate);
            restoreCpuFrequency();
            for (auto* unit : SensorRegistry::getConnectedUnits()) unit->setSamplingRate(0);
            m_phase = Phase::COMPLETE;
            ctx.getInterface().redraw();
            return;
        }
        // A full redraw blocks for ~110 ms, so while recording only what changed
        // is repainted (timer digits, record count), straight after a sample and
        // not at all while the screen is off. See m_statusIntervalMs above.
        if (sampled && m_markFlashUntil && static_cast<int32_t>(now - m_markFlashUntil) >= 0) {
            m_markFlashUntil = 0;
            if (PowerManager::isScreenOn()) drawButton(8, 96, M5.Lcd.color565(49, 55, 72), "MARK");
        }
        if (sampled && static_cast<int32_t>(now - m_nextStatusDraw) >= 0) {
            m_nextStatusDraw += m_statusIntervalMs;
            if (PowerManager::isScreenOn()) drawRecordingStatus();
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
        drawTimer(true);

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
        m_shownRecords = UINT32_MAX;
        drawRecords();
        drawMarkerInfo();

        // MARK & STOP knoppen (LOGGING is nu status rechtsboven, geen knop)
        if (m_markFlashUntil) drawButton(8, 96, MARK_FLASH_COLOR, ("MARK " + String(m_markerCount)).c_str());
        else drawButton(8, 96, M5.Lcd.color565(49, 55, 72), "MARK");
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
        // Timing check. Buffered sensors (MPU6886 FIFO) only lose data on a buffer
        // overflow; otherwise a slot is lost whenever the loop was late.
        uint32_t lost = m_finishedBuffered ? m_finishedLost : m_finishedMissed;
        M5.Lcd.setTextColor(lost ? TFT_ORANGE : TFT_LIGHTGREY, panel);
        M5.Lcd.setCursor(30, 184);
        M5.Lcd.print(m_finishedBuffered ? "Lost samples: " : "Missed slots: ");
        M5.Lcd.print(lost);
        M5.Lcd.print("   max late: "); M5.Lcd.print(m_finishedMaxLate); M5.Lcd.print(" ms");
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

// Repaints only what changed on the RECORDING screen: the timer digits from the
// first changed one, and the record count. Usually a few ms; nothing at all when
// neither changed.
void FieldLoggingState::drawRecordingStatus() {
    drawTimer(false);
    drawRecords();
}

// The timer is drawn left-aligned from a fixed x (centred for "00:00:00"), so an
// update can redraw just the tail that changed, e.g. only the seconds.
void FieldLoggingState::drawTimer(bool full) {
    uint16_t panel = M5.Lcd.color565(17, 31, 35);
    String text = elapsedText(m_waitingForFirstPaint ? 0 : millis() - m_startedAt);
    M5.Lcd.setTextSize(3);
    M5.Lcd.setTextColor(TFT_WHITE, panel);
    M5.Lcd.setTextDatum(TL_DATUM);
    int16_t fullWidth = M5.Lcd.textWidth("00:00:00", 2);
    int16_t left = 160 - fullWidth / 2;
    int16_t right = left + fullWidth + 24; // room for wider digits; cleared by the padding

    size_t from = 0;
    if (!full && m_shownTimer.length() == text.length()) {
        while (from < text.length() && text[from] == m_shownTimer[from]) ++from;
        if (from == text.length()) return; // nothing changed
    }
    int16_t x = left + (from ? M5.Lcd.textWidth(text.substring(0, from), 2) : 0);
    M5.Lcd.setTextPadding(right - x); // clears what is left of the old digits
    M5.Lcd.drawString(text.substring(from), x, TIMER_Y, 2);
    M5.Lcd.setTextPadding(0);
    m_shownTimer = text;

    // The 48 px tall timer cells reach into the File line (y 118); repaint it
    // when the redrawn part could cover it (from the minutes leftwards).
    if (!full && x < 200) {
        M5.Lcd.setTextSize(1);
        M5.Lcd.setCursor(20, 118);
        M5.Lcd.print("File: ");
        M5.Lcd.print(sessionFileName());
        if (m_usingEnvLog) M5.Lcd.print(" + _min");
    }
}

void FieldLoggingState::drawRecords() {
    uint32_t records = sessionRecordCount();
    if (records == m_shownRecords) return;
    m_shownRecords = records;
    M5.Lcd.setTextColor(TFT_WHITE, M5.Lcd.color565(17, 31, 35));
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(20, 168);
    M5.Lcd.print("Records: ");
    M5.Lcd.print(records); // only grows, so it always covers the old number
}

// "Mark 3" right of the record count: the last marker number, persistent.
void FieldLoggingState::drawMarkerInfo() {
    if (m_markerCount == 0) return;
    M5.Lcd.setTextColor(MARKER_TEXT_COLOR, M5.Lcd.color565(17, 31, 35));
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextPadding(70);
    M5.Lcd.drawRightString("Mark " + String(m_markerCount), 300, 171, 2);
    M5.Lcd.setTextPadding(0);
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
