#include "interface.h"
#include "configInterfaceLayer.h"
#include "mainInterfaceLayer.h"
#include <M5Core2.h>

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
    if (m_currentInterfaceType != InterfaceType::NONE) {
        m_interfaceLayers[m_currentInterfaceType]->onLoop();
    }
    if (m_redraw) {
        M5.Lcd.fillRect(0, 0, 320, 240, BLACK);

        M5.Lcd.setCursor(70, 5);
        M5.Lcd.printf("Maintenance Lab");

        M5.Lcd.drawCentreString("SensorSPHERE", 160, 30, 2);

        if (m_currentInterfaceType != InterfaceType::NONE) {
            m_interfaceLayers[m_currentInterfaceType]->onDraw();
        }
        m_redraw = false;
    }
}

} // namespace Core2Client