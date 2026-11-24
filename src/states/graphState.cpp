#include "states/graphState.h"
#include "core/context.h"
#include "utils/logging.h"
#include <I2C_MPU6886.h>

namespace Core2Client {

GraphState::GraphState() {
    for (int i = 0; i < GRAPH_BUFFER_SIZE; i++) {
        m_buffer[i][0] = 0.0f;
        m_buffer[i][1] = 0.0f;
        m_buffer[i][2] = 0.0f;
    }
}

void GraphState::enter(Context& ctx) {
    (void)ctx;
    LOG("[GraphState] Entering graph state");
    m_bufferIndex = 0;
    m_lastUpdate = millis();
}

void GraphState::loop(Context& ctx) {
    (void)ctx;

    // Read IMU data from internal (Wire1) and external (Wire) buses
    float accX = 0, accY = 0, accZ = 0;
    bool hasData = false;

    // Try internal IMU first (Wire1)
    I2C_MPU6886 imuInt(I2C_MPU6886_DEFAULT_ADDRESS, Wire1);
    if (imuInt.begin() != -1) {
        imuInt.getAccel(&accX, &accY, &accZ);
        hasData = true;
    } else {
        // Try external IMU (Wire)
        I2C_MPU6886 imuExt(I2C_MPU6886_DEFAULT_ADDRESS, Wire);
        if (imuExt.begin() != -1) {
            imuExt.getAccel(&accX, &accY, &accZ);
            hasData = true;
        }
    }

    if (hasData) {
        m_buffer[m_bufferIndex][0] = accX;
        m_buffer[m_bufferIndex][1] = accY;
        m_buffer[m_bufferIndex][2] = accZ;
        m_bufferIndex = (m_bufferIndex + 1) % GRAPH_BUFFER_SIZE;
    }

    // Handle button presses
    if (M5.BtnA.wasPressed()) {
        m_currentAxis = static_cast<GraphAxis>((static_cast<int>(m_currentAxis) - 1 + 3) % 3);
        LOG("[GraphState] Previous axis");
        m_lastUpdate = millis();
    }

    if (M5.BtnC.wasPressed()) {
        m_currentAxis = static_cast<GraphAxis>((static_cast<int>(m_currentAxis) + 1) % 3);
        LOG("[GraphState] Next axis");
        m_lastUpdate = millis();
    }

    if (M5.BtnB.wasPressed()) {
        m_graphEnabled = !m_graphEnabled;
        LOG("[GraphState] Graph toggled ");
        LOGLN(m_graphEnabled ? "on" : "off");
        m_lastUpdate = millis();
    }
}

void GraphState::exit(Context& ctx) {
    (void)ctx;
    LOG("[GraphState] Exiting graph state");
}

void GraphState::draw(Interface& interface) {
    (void)interface;

    if (!m_graphEnabled) {
        return;
    }

    M5.Lcd.fillScreen(BLACK);

    // Draw graph axes
    M5.Lcd.setTextColor(WHITE);
    M5.Lcd.drawLine(
        GRAPH_MARGIN_LEFT, GRAPH_MARGIN_TOP,
        GRAPH_MARGIN_LEFT, GRAPH_MARGIN_TOP + GRAPH_HEIGHT,
        TFT_DARKGREY
    );
    M5.Lcd.drawLine(
        GRAPH_MARGIN_LEFT, GRAPH_MARGIN_TOP + GRAPH_HEIGHT,
        GRAPH_MARGIN_LEFT + GRAPH_WIDTH, GRAPH_MARGIN_TOP + GRAPH_HEIGHT,
        TFT_DARKGREY
    );

    // Draw grid lines
    for (int i = 1; i <= 5; i++) {
        int y = GRAPH_MARGIN_TOP + (i * GRAPH_HEIGHT / 6);
        M5.Lcd.drawLine(GRAPH_MARGIN_LEFT, y, GRAPH_MARGIN_LEFT + GRAPH_WIDTH, y, TFT_DARKGREY);
    }

    // Find min/max for auto-scaling
    float minVal = 0.0f, maxVal = 0.0f;
    bool hasData = false;

    for (int i = 0; i < GRAPH_BUFFER_SIZE; i++) {
        float xVal = m_buffer[i][0];
        float yVal = m_buffer[i][1];
        float zVal = m_buffer[i][2];

        if (i == 0) {
            minVal = maxVal = xVal;
            hasData = true;
        } else {
            if (xVal < minVal) minVal = xVal;
            if (xVal > maxVal) maxVal = xVal;
            if (yVal < minVal) minVal = yVal;
            if (yVal > maxVal) maxVal = yVal;
            if (zVal < minVal) minVal = zVal;
            if (zVal > maxVal) maxVal = zVal;
        }
    }

    if (!hasData) {
        M5.Lcd.setCursor(0, 0);
        M5.Lcd.setTextColor(TFT_WHITE);
        M5.Lcd.print("No data");
        return;
    }

    // Add padding
    float range = maxVal - minVal;
    if (range == 0) range = 1.0f;
    minVal -= range * 0.1f;
    maxVal += range * 0.1f;

    // Scale factor
    float scaleY = GRAPH_HEIGHT / (maxVal - minVal);

    // Draw X axis (red)
    M5.Lcd.setTextColor(TFT_RED);
    for (int i = 1; i < GRAPH_BUFFER_SIZE; i++) {
        int x1 = GRAPH_MARGIN_LEFT + ((i - 1) * GRAPH_WIDTH / GRAPH_BUFFER_SIZE);
        int y1 = GRAPH_MARGIN_TOP + GRAPH_HEIGHT - (int)((m_buffer[i-1][0] - minVal) * scaleY);
        int x2 = GRAPH_MARGIN_LEFT + (i * GRAPH_WIDTH / GRAPH_BUFFER_SIZE);
        int y2 = GRAPH_MARGIN_TOP + GRAPH_HEIGHT - (int)((m_buffer[i][0] - minVal) * scaleY);

        if (y1 < GRAPH_MARGIN_TOP) y1 = GRAPH_MARGIN_TOP;
        if (y2 < GRAPH_MARGIN_TOP) y2 = GRAPH_MARGIN_TOP;
        if (y1 > GRAPH_MARGIN_TOP + GRAPH_HEIGHT) y1 = GRAPH_MARGIN_TOP + GRAPH_HEIGHT;
        if (y2 > GRAPH_MARGIN_TOP + GRAPH_HEIGHT) y2 = GRAPH_MARGIN_TOP + GRAPH_HEIGHT;

        M5.Lcd.drawLine(x1, y1, x2, y2, TFT_RED);
    }

    // Draw Y axis (green)
    M5.Lcd.setTextColor(TFT_GREEN);
    for (int i = 1; i < GRAPH_BUFFER_SIZE; i++) {
        int x1 = GRAPH_MARGIN_LEFT + ((i - 1) * GRAPH_WIDTH / GRAPH_BUFFER_SIZE);
        int y1 = GRAPH_MARGIN_TOP + GRAPH_HEIGHT - (int)((m_buffer[i-1][1] - minVal) * scaleY);
        int x2 = GRAPH_MARGIN_LEFT + (i * GRAPH_WIDTH / GRAPH_BUFFER_SIZE);
        int y2 = GRAPH_MARGIN_TOP + GRAPH_HEIGHT - (int)((m_buffer[i][1] - minVal) * scaleY);

        if (y1 < GRAPH_MARGIN_TOP) y1 = GRAPH_MARGIN_TOP;
        if (y2 < GRAPH_MARGIN_TOP) y2 = GRAPH_MARGIN_TOP;
        if (y1 > GRAPH_MARGIN_TOP + GRAPH_HEIGHT) y1 = GRAPH_MARGIN_TOP + GRAPH_HEIGHT;
        if (y2 > GRAPH_MARGIN_TOP + GRAPH_HEIGHT) y2 = GRAPH_MARGIN_TOP + GRAPH_HEIGHT;

        M5.Lcd.drawLine(x1, y1, x2, y2, TFT_GREEN);
    }

    // Draw Z axis (blue)
    M5.Lcd.setTextColor(TFT_BLUE);
    for (int i = 1; i < GRAPH_BUFFER_SIZE; i++) {
        int x1 = GRAPH_MARGIN_LEFT + ((i - 1) * GRAPH_WIDTH / GRAPH_BUFFER_SIZE);
        int y1 = GRAPH_MARGIN_TOP + GRAPH_HEIGHT - (int)((m_buffer[i-1][2] - minVal) * scaleY);
        int x2 = GRAPH_MARGIN_LEFT + (i * GRAPH_WIDTH / GRAPH_BUFFER_SIZE);
        int y2 = GRAPH_MARGIN_TOP + GRAPH_HEIGHT - (int)((m_buffer[i][2] - minVal) * scaleY);

        if (y1 < GRAPH_MARGIN_TOP) y1 = GRAPH_MARGIN_TOP;
        if (y2 < GRAPH_MARGIN_TOP) y2 = GRAPH_MARGIN_TOP;
        if (y1 > GRAPH_MARGIN_TOP + GRAPH_HEIGHT) y1 = GRAPH_MARGIN_TOP + GRAPH_HEIGHT;
        if (y2 > GRAPH_MARGIN_TOP + GRAPH_HEIGHT) y2 = GRAPH_MARGIN_TOP + GRAPH_HEIGHT;

        M5.Lcd.drawLine(x1, y1, x2, y2, TFT_BLUE);
    }

    // Draw axis indicator
    M5.Lcd.setCursor(GRAPH_MARGIN_LEFT + 5, GRAPH_MARGIN_TOP + GRAPH_HEIGHT + 25);
    if (m_currentAxis == GraphAxis::X) {
        M5.Lcd.setTextColor(TFT_RED);
        M5.Lcd.print("Axis: X");
    } else if (m_currentAxis == GraphAxis::Y) {
        M5.Lcd.setTextColor(TFT_GREEN);
        M5.Lcd.print("Axis: Y");
    } else {
        M5.Lcd.setTextColor(TFT_BLUE);
        M5.Lcd.print("Axis: Z");
    }

    // Draw sample count
    int samples = 0;
    for (int i = 0; i < GRAPH_BUFFER_SIZE; i++) {
        if (m_buffer[i][0] != 0.0f || m_buffer[i][1] != 0.0f || m_buffer[i][2] != 0.0f) {
            samples++;
        }
    }
    M5.Lcd.setCursor(0, 0);
    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.printf("Samples: %d/%d  ", samples, GRAPH_BUFFER_SIZE);

    // Instructions
    M5.Lcd.setCursor(0, 220);
    M5.Lcd.setTextColor(TFT_WHITE);
    M5.Lcd.print("A:Prev  B:Toggle  C:Next");
}

void GraphState::onMQTTMessage(Context& ctx, const MQTTTopic& topic, StaticJsonDocument<MAX_JSON_SIZE>& json) {
    (void)ctx;
    (void)topic;
    (void)json;
}

} // namespace Core2Client
