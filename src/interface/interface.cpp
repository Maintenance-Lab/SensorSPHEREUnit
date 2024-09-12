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

int getBatteryPercentage() {
    float batVoltage = M5.Axp.GetBatVoltage();
    return (batVoltage < 3.2) ? 0 : (batVoltage - 3.2) * 100;
}

void displayBattery() {
    int batteryLevel = getBatteryPercentage();
    M5.Lcd.setTextSize(1);
    if (batteryLevel > 75) {
        M5.Lcd.setTextColor(TFT_GREEN);
        M5.Lcd.drawRightString("[|||||] ", 318, 1, 1); // Full Battery
    } else if (batteryLevel > 50) {
        M5.Lcd.setTextColor(TFT_YELLOW);
        M5.Lcd.drawRightString("[|||| ] ", 318, 1, 1); // 75% Battery
    } else if (batteryLevel > 25) {
        M5.Lcd.setTextColor(TFT_ORANGE);
        M5.Lcd.drawRightString("[|||  ] ", 318, 1, 1); // 50% Battery
    } else if (batteryLevel > 10) {
        M5.Lcd.setTextColor(TFT_RED);
        M5.Lcd.drawRightString("[||   ] ", 318, 1, 1); // 25% Battery
    } else {
        M5.Lcd.setTextColor(TFT_RED);
        M5.Lcd.drawRightString("[|    ] ", 318, 1, 1); // Low Battery
    }
    M5.Lcd.setTextSize(2);
    M5.Lcd.setTextColor(TFT_WHITE);
}

void Interface::loop() {
    m_batteryRefresh.update();
    
    if (m_currentInterfaceType != InterfaceType::NONE) {
        m_interfaceLayers[m_currentInterfaceType]->onLoop();
    }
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
}

} // namespace Core2Client