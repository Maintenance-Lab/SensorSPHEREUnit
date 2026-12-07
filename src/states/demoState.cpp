#include "states/demoState.h"
#include "core/context.h"
#include "sensors/sensorRegistry.h"
#include <M5Core2.h>
#include <math.h>

namespace Core2Client {
namespace {
void drawButton(int x, int width, uint16_t color, const char* text) {
    M5.Lcd.fillRoundRect(x, 199, width, 29, 6, color);
    M5.Lcd.setTextColor(TFT_WHITE, color);
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawCentreString(text, x + width / 2, 208, 2);
}

void drawTab(int x, int width, uint16_t color, const char* text, bool active) {
    uint16_t background = active ? color : M5.Lcd.color565(42, 45, 58);
    M5.Lcd.fillRoundRect(x, 59, width, 20, 4, background);
    M5.Lcd.setTextColor(active ? TFT_WHITE : TFT_LIGHTGREY, background);
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawCentreString(text, x + width / 2, 63, 2);
}

struct ProjectedPoint {
    int x;
    int y;
};

ProjectedPoint projectPoint(float x, float y, float z, float roll, float pitch) {
    float cr = cosf(roll), sr = sinf(roll);
    float cp = cosf(pitch), sp = sinf(pitch);
    float y1 = y * cr - z * sr;
    float z1 = y * sr + z * cr;
    float x2 = x * cp + z1 * sp;
    float z2 = -x * sp + z1 * cp;
    float scale = 110.0f / (3.5f + z2);
    return {144 + static_cast<int>(x2 * scale), 47 + static_cast<int>(y1 * scale)};
}
}

void DemoState::enter(Context& ctx) {
    if (!SensorRegistry::sensorsDiscovered()) SensorRegistry::gatherConnectedSensors();
    m_sensorIndex = 0;
    m_paused = false;
    m_lastSample = 0;
    m_layoutDrawn = false;
    m_view = View::VALUES;
    resetHistory();
    constrainViewToSensor();
    ctx.getInterface().redraw();
}

void DemoState::loop(Context& ctx) {
    const auto& units = SensorRegistry::getConnectedUnits();
    bool inputChanged = false;
    Event& event = M5.Buttons.event;
    // Sensor selector tap (y=27-57)
    if ((event & E_RELEASE) && event.to.y >= 27 && event.to.y < 58) {
        if (!units.empty()) {
            m_sensorIndex = (m_sensorIndex + 1) % units.size();
            m_measurement = LiveMeasurement();
            m_lastSample = 0;
            resetHistory();
            constrainViewToSensor();
            inputChanged = true;
        }
    // Tab row tap (y=58-80)
    } else if ((event & E_RELEASE) && event.to.y >= 58 && event.to.y < 81) {
        if (selectedSensorSupportsTilt()) {
            // Three tabs across the full width.
            if (event.to.x < 106) m_view = View::VALUES;
            else if (event.to.x < 213) m_view = View::GRAPH;
            else m_view = View::ORIENTATION;
        } else {
            // Two tabs, each half the width.
            if (event.to.x < 160) m_view = View::VALUES;
            else m_view = View::GRAPH;
        }
        inputChanged = true;
    } else if ((event & E_RELEASE) && event.to.y >= 198) {
        if (event.to.x < 213) {
            m_paused = !m_paused;
            inputChanged = true;
        } else {
            ctx.changeState(StateType::MODE_SELECT);
            return;
        }
    }

    uint32_t now = millis();
    if (!m_paused && !units.empty() && now - m_lastSample >= 200) {
        units[m_sensorIndex]->readLiveMeasurement(m_measurement);
        addHistorySample();
        m_lastSample = now;
        ctx.getInterface().redraw();
    } else if (inputChanged) {
        ctx.getInterface().redraw();
    }
}

void DemoState::resetHistory() {
    m_historyIndex = 0;
    m_historyCount = 0;
}

bool DemoState::selectedSensorSupportsTilt() const {
    const auto& units = SensorRegistry::getConnectedUnits();
    if (units.empty()) return false;
    // Only motion sensors (IMU) expose a usable 3-axis orientation.
    String model = units[m_sensorIndex]->getModel();
    return model.startsWith("IMU");
}

void DemoState::constrainViewToSensor() {
    // If the 3D tilt view is selected but the current sensor can't support it,
    // fall back to the VALUES view.
    if (m_view == View::ORIENTATION && !selectedSensorSupportsTilt()) {
        m_view = View::VALUES;
    }
}

void DemoState::addHistorySample() {
    if (!m_measurement.valid) return;
    for (size_t axis = 0; axis < 3; ++axis) {
        m_history[m_historyIndex][axis] = axis < m_measurement.valueCount ? m_measurement.values[axis] : 0.0f;
    }
    m_historyIndex = (m_historyIndex + 1) % HISTORY_SIZE;
    if (m_historyCount < HISTORY_SIZE) ++m_historyCount;
}

void DemoState::exit(Context& ctx) { (void)ctx; }

void DemoState::draw(Interface& interface) {
    const auto& units = SensorRegistry::getConnectedUnits();
    uint16_t purple  = M5.Lcd.color565(126, 65, 180);
    uint16_t panel   = M5.Lcd.color565(24, 27, 38);
    uint16_t selector = M5.Lcd.color565(60, 35, 100);  // darker purple for sensor block

    if (!m_layoutDrawn) {
        M5.Lcd.fillScreen(TFT_BLACK);
        interface.drawHeader(purple, "Demo");
        interface.drawFooter();
        m_layoutDrawn = true;
    }

    // --- Sensor selector block (y=28-56), like Field mode ---
    M5.Lcd.fillRoundRect(5, 28, 310, 28, 6, selector);
    M5.Lcd.setTextColor(M5.Lcd.color565(196, 181, 253), selector);
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawString("SENSOR", 12, 31, 1);
    M5.Lcd.drawRightString("tap to change >", 306, 31, 1);
    M5.Lcd.setTextColor(TFT_WHITE, selector);
    M5.Lcd.drawCentreString(
        units.empty() ? "No sensor found" : units[m_sensorIndex]->getDisplayName(),
        160, 41, 2);

    // --- Tabs (y=59-79) --- shown based on the selected sensor's capabilities ---
    // Clear the whole tab row first so stale tabs from a previous sensor (e.g.
    // the "3D TILT" tab when switching from an IMU to a microphone) are wiped.
    M5.Lcd.fillRect(0, 59, 320, 20, TFT_BLACK);
    if (selectedSensorSupportsTilt()) {
        drawTab(5,   102, purple, "VALUES",    m_view == View::VALUES);
        drawTab(109, 102, purple, "10s GRAPH", m_view == View::GRAPH);
        drawTab(213, 102, purple, "3D TILT",   m_view == View::ORIENTATION);
    } else {
        // Microphone / ultrasonic: no tilt view, so show two wider tabs.
        drawTab(5,   152, purple, "VALUES",    m_view == View::VALUES);
        drawTab(163, 152, purple, "10s GRAPH", m_view == View::GRAPH);
    }

    // --- Content sprite (y=79-196, height=117) ---
    static TFT_eSprite content(&M5.Lcd);
    static bool spriteReady = false;
    if (!spriteReady) {
        content.setColorDepth(16);
        spriteReady = content.createSprite(310, 117) != nullptr;
    }
    if (!spriteReady) return;
    content.fillSprite(panel);

    if (units.empty()) {
        content.setTextColor(TFT_ORANGE, panel);
        content.setTextSize(2);
        content.drawCentreString("No sensors found", 155, 30, 2);
        content.setTextColor(TFT_LIGHTGREY, panel);
        content.setTextSize(1);
        content.drawCentreString("Connect a sensor and reopen Demo", 155, 68, 2);
    } else if (!m_measurement.valid) {
        content.setTextColor(TFT_LIGHTGREY, panel);
        content.setTextSize(1);
        content.drawCentreString("Waiting for a reading...", 155, 50, 2);
    } else if (m_view == View::VALUES) {
        if (m_measurement.sensorType == "Microphone") {
            content.setTextColor(M5.Lcd.color565(196, 181, 253), panel);
            content.setTextSize(1);
            content.drawCentreString("SOUND LEVEL", 155, 10, 2);
            content.setTextColor(TFT_WHITE, panel);
            content.setTextSize(4);
            content.drawCentreString(String(m_measurement.values[0], 1) + " dB", 155, 35, 2);
            content.setTextColor(TFT_LIGHTGREY, panel);
            content.setTextSize(1);
            content.drawCentreString("peak " + String(m_measurement.values[1], 1) + " dB", 155, 92, 2);
        } else if (m_measurement.sensorType == "ENV3") {
            const char* labels[] = {"TEMP", "HUMIDITY", "PRESSURE"};
            const char* suffixes[] = {"C", "%RH", "hPa"};
            uint16_t colors[] = {TFT_RED, TFT_CYAN, TFT_GREEN};
            for (int i = 0; i < 3; ++i) {
                int x = i * 103;
                content.setTextColor(colors[i], panel);
                content.setTextSize(1);
                content.drawCentreString(labels[i], x + 51, 12, 2);
                content.setTextColor(TFT_WHITE, panel);
                content.setTextSize(i == 2 ? 1 : 2);
                content.drawCentreString(String(m_measurement.values[i], 1), x + 51, i == 2 ? 52 : 44, i == 2 ? 4 : 2);
                content.setTextColor(TFT_LIGHTGREY, panel);
                content.setTextSize(1);
                content.drawCentreString(suffixes[i], x + 51, 90, 2);
            }
        } else if (m_measurement.valueCount >= 3) {
            const char* labels[] = {"X", "Y", "Z"};
            uint16_t colors[] = {TFT_RED, TFT_GREEN, TFT_CYAN};
            for (int i = 0; i < 3; ++i) {
                int x = i * 103;
                content.setTextColor(colors[i], panel);
                content.setTextSize(2);
                content.drawCentreString(labels[i], x + 51, 8, 2);
                content.setTextColor(TFT_WHITE, panel);
                content.setTextSize(2);
                content.drawFloat(m_measurement.values[i], 2, x + 12, 48, 2);
                content.setTextColor(TFT_LIGHTGREY, panel);
                content.setTextSize(1);
                content.drawCentreString("g", x + 51, 90, 2);
            }
        } else {
            content.setTextColor(TFT_WHITE, panel);
            content.setTextSize(4);
            content.drawCentreString(String(m_measurement.values[0], 0), 155, 25, 2);
            content.setTextSize(1);
            content.setTextColor(TFT_LIGHTGREY, panel);
            content.drawCentreString("millimetres", 155, 88, 2);
        }
    } else if (m_view == View::GRAPH) {
        content.drawRect(18, 7, 274, 90, M5.Lcd.color565(75, 79, 92));
        content.drawFastHLine(18, 52, 274, M5.Lcd.color565(55, 59, 70));
        if (m_historyCount > 1) {
            bool environment = m_measurement.sensorType == "ENV3";
            uint16_t colors[] = {TFT_RED, static_cast<uint16_t>(environment ? TFT_CYAN : TFT_GREEN),
                                 static_cast<uint16_t>(environment ? TFT_GREEN : TFT_CYAN)};
            size_t first = (m_historyIndex + HISTORY_SIZE - m_historyCount) % HISTORY_SIZE;
            for (size_t axis = 0; axis < (m_measurement.valueCount >= 3 ? 3 : 1); ++axis) {
                // ENV3 series have different units and change slowly, so each
                // line is scaled to its own min/max over the visible window.
                float low = 0.0f, high = 0.0f;
                if (environment) {
                    low = high = m_history[first][axis];
                    for (size_t i = 1; i < m_historyCount; ++i) {
                        float v = m_history[(first + i) % HISTORY_SIZE][axis];
                        low = min(low, v);
                        high = max(high, v);
                    }
                    float centre = (low + high) / 2.0f;
                    float half = max((high - low) / 2.0f, 0.05f);
                    low = centre - half;
                    high = centre + half;
                }
                for (size_t i = 1; i < m_historyCount; ++i) {
                    float v1 = m_history[(first + i - 1) % HISTORY_SIZE][axis];
                    float v2 = m_history[(first + i) % HISTORY_SIZE][axis];
                    int x1 = 19 + ((i - 1) * 272) / (HISTORY_SIZE - 1);
                    int x2 = 19 + (i * 272) / (HISTORY_SIZE - 1);
                    bool microphone = m_measurement.sensorType == "Microphone";
                    float scale = m_measurement.valueCount >= 3 ? 2.0f : 2000.0f;
                    int y1, y2;
                    if (environment) {
                        y1 = 92 - static_cast<int>((v1 - low) / (high - low) * 80.0f);
                        y2 = 92 - static_cast<int>((v2 - low) / (high - low) * 80.0f);
                    } else {
                        y1 = microphone ? 95 - static_cast<int>((constrain(v1, 30.0f, 110.0f) - 30.0f) / 80.0f * 86.0f)
                                        : 52 - static_cast<int>((v1 / scale) * 42.0f);
                        y2 = microphone ? 95 - static_cast<int>((constrain(v2, 30.0f, 110.0f) - 30.0f) / 80.0f * 86.0f)
                                        : 52 - static_cast<int>((v2 / scale) * 42.0f);
                    }
                    y1 = constrain(y1, 8, 95);
                    y2 = constrain(y2, 8, 95);
                    content.drawLine(x1, y1, x2, y2, colors[axis]);
                }
            }
        }
        content.setTextColor(TFT_LIGHTGREY, panel);
        content.setTextSize(1);
        content.drawString("-10 s", 18, 100, 1);
        content.drawRightString("now", 292, 100, 1);
    } else if (m_measurement.valueCount >= 3) {
        float ax = m_measurement.values[0];
        float ay = m_measurement.values[1];
        float az = m_measurement.values[2];
        float roll  = atan2f(ay, az);
        float pitch = atan2f(-ax, sqrtf(ay * ay + az * az));
        const float vertices[8][3] = {
            {-1.4f, -0.8f, -0.35f}, {1.4f, -0.8f, -0.35f}, {1.4f, 0.8f, -0.35f}, {-1.4f, 0.8f, -0.35f},
            {-1.4f, -0.8f,  0.35f}, {1.4f, -0.8f,  0.35f}, {1.4f, 0.8f,  0.35f}, {-1.4f, 0.8f,  0.35f}};
        const uint8_t edges[12][2] = {{0,1},{1,2},{2,3},{3,0},{4,5},{5,6},{6,7},{7,4},{0,4},{1,5},{2,6},{3,7}};
        ProjectedPoint points[8];
        for (int i = 0; i < 8; ++i)
            points[i] = projectPoint(vertices[i][0], vertices[i][1], vertices[i][2], roll, pitch);
        for (int i = 0; i < 12; ++i) {
            ProjectedPoint a = points[edges[i][0]], b = points[edges[i][1]];
            content.drawLine(a.x, a.y, b.x, b.y, i < 4 ? TFT_CYAN : M5.Lcd.color565(196, 181, 253));
        }
        content.setTextColor(TFT_LIGHTGREY, panel);
        content.setTextSize(1);
        content.drawString("P " + String(pitch * 57.2958f, 0), 4, 100, 1);
        content.drawRightString("R " + String(roll * 57.2958f, 0), 306, 100, 1);
    } else {
        content.setTextColor(TFT_ORANGE, panel);
        content.setTextSize(1);
        content.drawCentreString("3D tilt needs an accelerometer", 155, 50, 2);
    }
    content.pushSprite(5, 79);

    // --- Knoppen (y=199) --- "SENSOR" is nu de selector block, niet meer hier
    drawButton(8,   202, purple, m_paused ? "RESUME" : "PAUSE");
    drawButton(216, 96,  M5.Lcd.color565(49, 55, 72), "MENU");
}
} // namespace Core2Client
