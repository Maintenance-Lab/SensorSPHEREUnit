#include "interface.h"
#include "communication/MQTT.h"
#include "states/state.h"
#include "storage/battery.h"
#include <M5Core2.h>

namespace Core2Client {

// X position of the "i" info icon in the header (left edge of the circle).
// Placed just to the left of the battery widget which starts around x=255.
constexpr int INFO_ICON_X = 232;
constexpr int INFO_ICON_Y = 13;
constexpr int INFO_ICON_R = 9;

void Interface::initialize() {
    M5.Lcd.setTextSize(2);
    M5.Lcd.fillScreen(BLACK);
    M5.Lcd.setTextColor(WHITE);
    M5.Lcd.setBrightness(84);
}

void Interface::drawHeader(uint16_t accentColor, const char* mode) {
    uint16_t background = M5.Lcd.color565(13, 31, 43);
    M5.Lcd.fillRect(0, 0, 320, 27, background);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(accentColor, background);
    String title = "SensorSPHERE";
    if (mode) title += " | " + String(mode);
    M5.Lcd.drawString(title, 10, 7, 2);

    // Info icon: small circle with "i"
    uint16_t iconBg = M5.Lcd.color565(40, 80, 100);
    M5.Lcd.fillCircle(INFO_ICON_X, INFO_ICON_Y, INFO_ICON_R, iconBg);
    M5.Lcd.setTextColor(TFT_WHITE, iconBg);
    M5.Lcd.drawCentreString("i", INFO_ICON_X, INFO_ICON_Y - 6, 2);

    displayBattery(308, 9, background);
}

void Interface::drawFooter() {
    M5.Lcd.fillRect(0, 230, 320, 10, TFT_BLACK);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(M5.Lcd.color565(85, 90, 100), TFT_BLACK);
    M5.Lcd.drawString("MAINTENANCE LAB (JMH04E01)", 6, 231, 1);
    M5.Lcd.drawRightString(MQTT::getMACAddress(), 314, 231, 1);
}

void Interface::drawLoadingScreen(uint16_t accentColor, const char* message) {
    uint16_t panel = M5.Lcd.color565(17, 31, 35);
    M5.Lcd.fillScreen(TFT_BLACK);
    drawHeader(accentColor, "Loading");
    drawFooter();

    M5.Lcd.fillRoundRect(10, 42, 300, 151, 8, panel);

    // Spinner-like accent bar + message, centred.
    M5.Lcd.fillRoundRect(110, 95, 100, 6, 3, M5.Lcd.color565(45, 55, 60));
    M5.Lcd.fillRoundRect(110, 95, 40, 6, 3, accentColor);

    M5.Lcd.setTextColor(accentColor, panel);
    M5.Lcd.setTextSize(2);
    M5.Lcd.drawCentreString("PLEASE WAIT", 160, 115, 2);

    M5.Lcd.setTextColor(TFT_LIGHTGREY, panel);
    M5.Lcd.setTextSize(1);
    M5.Lcd.drawCentreString(message, 160, 150, 2);
}

void Interface::loop(State* currentState) {
    m_batteryRefresh.update();

    // Detect tap on the info icon in the header (y < 27, x near INFO_ICON_X).
    // Guard: do not trigger if the callback would re-enter InfoState from itself.
    Event& event = M5.Buttons.event;
    if ((event & E_RELEASE) && event.to.y < 27) {
        int dx = event.to.x - INFO_ICON_X;
        int dy = event.to.y - INFO_ICON_Y;
        if ((dx * dx + dy * dy) <= (INFO_ICON_R + 6) * (INFO_ICON_R + 6)) {
            if (m_infoCallback) {
                // Consume the event so the active state does not also act on it.
                event = Event();
                m_infoCallback();
                return;
            }
        }
    }

    if (m_batteryRedraw && currentState && currentState->isFullScreen() && !m_redraw) {
        displayBattery(308, 9, M5.Lcd.color565(13, 31, 43));
        m_batteryRedraw = false;
    }

    if (m_redraw) {
        if (currentState && currentState->isFullScreen()) {
            currentState->draw(*this);
            m_redraw = false;
            m_batteryRedraw = false;
            return;
        }

        M5.Lcd.fillRect(0, 0, 320, 240, BLACK);

        drawHeader(M5.Lcd.color565(86, 220, 190));
        drawFooter();

        M5.Lcd.setTextSize(1);
        switch (MQTT::getConnectionStatus()) {
        case DISCONNECTED:
            M5.Lcd.setTextColor(TFT_RED);
            M5.Lcd.drawRightString("Disconnected", 308, 47, 2);
            break;
        case WIFICONNECTED:
            M5.Lcd.setTextColor(TFT_YELLOW);
            M5.Lcd.drawRightString("WiFi", 308, 47, 2);
            break;
        case MQTTCONNECTED:
            M5.Lcd.setTextColor(TFT_GREEN);
            M5.Lcd.drawRightString("WiFi+MQTT", 308, 47, 2);
            break;
        }

        M5.Lcd.setTextColor(TFT_WHITE);

        if (currentState) {
            M5.Lcd.setCursor(10, 47);
            M5.Lcd.print(currentState->getName());
            currentState->draw(*this);
        }

        m_redraw = false;
        m_batteryRedraw = false;
    }
}
} // namespace Core2Client
