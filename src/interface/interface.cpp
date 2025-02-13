#include "interface.h"
#include "configInterfaceLayer.h"
#include "mainInterfaceLayer.h"
#include <M5Core2.h>
#include "battery.h"

namespace Core2Client {
void Interface::setup() {
    M5.Lcd.setTextSize(2);
    M5.Lcd.fillScreen(BLACK);
    M5.Lcd.setTextColor(WHITE);
    M5.Lcd.setBrightness(84);

    m_interfaceLayers[InterfaceType::CONFIG] = new ConfigInterfaceLayer(this);
    m_interfaceLayers[InterfaceType::MAIN] = new MainInterfaceLayer(this);
}

void Interface::setLayer(InterfaceType type) {
    if (m_currentInterfaceType != InterfaceType::NONE) {
        m_interfaceLayers[m_currentInterfaceType]->onClose();
    }
    m_currentInterfaceType = type;
    if (m_currentInterfaceType != InterfaceType::NONE) {
        m_interfaceLayers[m_currentInterfaceType]->onOpen();
    }
    m_redraw = true;
}

void Interface::loop() {
    m_batteryRefresh.update();

    if (m_redraw) {
        M5.Lcd.fillRect(0, 0, 320, 240, BLACK);

        M5.Lcd.setCursor(0, 5);
        M5.Lcd.printf("Maintenance Lab");

        M5.Lcd.drawCentreString("SensorSPHERE", 0, 30, 2);
        M5.Lcd.drawLine(0, 60, 178, 60, TFT_LIGHTGREY);

        displayBattery();

        if (m_currentInterfaceType != InterfaceType::NONE) {
            m_interfaceLayers[m_currentInterfaceType]->onDraw();
        }

        m_redraw = false;
    }

    if (m_currentInterfaceType != InterfaceType::NONE) {
        m_interfaceLayers[m_currentInterfaceType]->onLoop();
    }
}

} // namespace Core2Client