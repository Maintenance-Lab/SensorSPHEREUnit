#include "interface.h"
#include "battery.h"
#include "state.h"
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