#include "interface.h"
#include "communication/MQTT.h"
#include "states/state.h"
#include "storage/battery.h"
#include <M5Core2.h>

namespace Core2Client {
void Interface::initialize() {
    M5.Lcd.setTextSize(2);
    M5.Lcd.fillScreen(BLACK);
    M5.Lcd.setTextColor(WHITE);
    M5.Lcd.setBrightness(84);
}

void Interface::loop(State* currentState) {
    m_batteryRefresh.update();

    if (m_redraw) {
        M5.Lcd.fillRect(0, 0, 320, 240, BLACK);

        M5.Lcd.setCursor(0, 5);
        M5.Lcd.printf("Maintenance Lab");

        M5.Lcd.drawCentreString("SensorSPHERE", 0, 30, 2);
        M5.Lcd.drawLine(0, 60, 178, 60, TFT_LIGHTGREY);

        M5.Lcd.setTextSize(1);
        switch (MQTT::getConnectionStatus()) {
        case DISCONNECTED:
            M5.Lcd.setTextColor(TFT_RED);
            M5.Lcd.drawRightString("Disconnected", 308, 9, 2);
            break;
        case WIFICONNECTED:
            M5.Lcd.setTextColor(TFT_YELLOW);
            M5.Lcd.drawRightString("WiFi", 308, 9, 2);
            break;
        case MQTTCONNECTED:
            M5.Lcd.setTextColor(TFT_GREEN);
            M5.Lcd.drawRightString("WiFi+MQTT", 308, 9, 2);
            break;
        }

        M5.Lcd.setTextColor(TFT_WHITE);

        displayBattery();

        if (currentState) {
            M5.Lcd.setCursor(0, 65);
            M5.Lcd.printf(currentState->getName(), 0, 45);
            currentState->draw(*this);
        }

        m_redraw = false;
    }
}
} // namespace Core2Client