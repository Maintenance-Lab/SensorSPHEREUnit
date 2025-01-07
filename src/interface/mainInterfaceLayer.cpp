#include "mainInterfaceLayer.h"
#include "MQTT.h"
#include "core2client.h"
#include <M5Core2.h>

namespace Core2Client {
static ConnectionStatus s_previousConnectionStatus = ConnectionStatus::DISCONNECTED;
// static SensorManager s_sensorManager;
static uint32_t s_selectedSensorIndex = 0;

void MainInterfaceLayer::onOpen() {
    // s_sensorManager.discoverAndRegisterSensors();
    MQTT::initialize();
}

void displaySensors() {
    int yPosition = 110;
    int index = 0;

    /*
    for (const auto& unit : s_sensorManager.getConnectedUnits()) {
        M5.Lcd.setCursor(10, yPosition);

        if (s_selectedSensorIndex == index) {
            M5.Lcd.printf(">  %s", unit->getModel().c_str());
        } else {
            M5.Lcd.printf("%d. %s", index + 1, unit->getModel().c_str());
        }
        index++;
        yPosition += 20;
    }
    */

    M5.Lcd.setCursor(10, 90);
    if (index == 0) {
        M5.Lcd.printf("No sensors connected");
    } else {
        M5.Lcd.printf("Connected Sensors");
    }
}

void MainInterfaceLayer::onDraw() {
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
    M5.Lcd.setTextSize(2);

    /*
        if (s_sensorManager.getConnectedUnits().size() == 0)
            M5.Lcd.setTextColor(TFT_DARKGREY);

        M5.Lcd.setCursor(20, 220);
        M5.Lcd.printf("Select");

        if (s_sensorManager.getConnectedUnits().size() < 2)
            M5.Lcd.setTextColor(TFT_DARKGREY);
    */
    M5.Lcd.setCursor(132, 220);
    M5.Lcd.printf("Prev");

    M5.Lcd.setCursor(235, 220);
    M5.Lcd.printf("Next");

    M5.Lcd.setTextColor(TFT_WHITE);

    displaySensors();
}

void MainInterfaceLayer::onLoop() {
    MQTT::loop();
    // s_sensorManager.gatherDataLoop();
    ConnectionStatus currentConnectionStatus = MQTT::getConnectionStatus();
    if (s_previousConnectionStatus != currentConnectionStatus) {
        s_previousConnectionStatus = currentConnectionStatus;
        redraw();
    }

    uint32_t unitCount = 0;
    // uint32_t unitCount = (uint32_t)s_sensorManager.getConnectedUnits().size();
    if (M5.BtnA.isPressed()) {

    } else if (M5.BtnB.isPressed()) {
        s_selectedSensorIndex--;
        if (s_selectedSensorIndex < 0) {
            s_selectedSensorIndex = unitCount - 1;
        }
    } else if (M5.BtnC.isPressed()) {
        s_selectedSensorIndex++;

        if (s_selectedSensorIndex > unitCount) {
            s_selectedSensorIndex = 0;
        }
    }
}

void MainInterfaceLayer::onClose() {}

//const std::vector<std::unique_ptr<Unit>>& MainInterfaceLayer::getConnectedUnits() {
//    return s_sensorManager.getConnectedUnits();
//}

} // namespace Core2Client