namespace Core2Client {
//static ConnectionStatus s_previousConnectionStatus = ConnectionStatus::DISCONNECTED;
//static int32_t s_selectedSensorIndex = 0;
//
//// MQTT::Communication Communication;
//
//void heartbeat() {
//    MQTT::Communication::heartbeat();
//    LOGLN("Heartbeat sent");
//}
//PeriodicExecutor updateHeartbeatExecutor(30000, heartbeat);
//
//void MainInterfaceLayer::onOpen() {
//    SensorRegistry::gatherConnectedSensors();
//    MQTT::initialize();
//
//    MQTT::Communication::initialize();
//    }
//
//void displaySensors() {
//    int32_t yPosition = 110;
//    int32_t index = 0;
//
//    for (const auto* unit : SensorRegistry::getConnectedUnits()) {
//        M5.Lcd.setCursor(10, yPosition);
//
//        if (s_selectedSensorIndex == index) {
//            M5.Lcd.printf(">  %s", unit->getModel().c_str());
//        } else {
//            M5.Lcd.printf("%d. %s", index + 1, unit->getModel().c_str());
//        }
//        index++;
//        yPosition += 20;
//    }
//
//    M5.Lcd.setCursor(10, 90);
//    if (index == 0) {
//        M5.Lcd.printf("No sensors connected");
//    } else {
//        M5.Lcd.printf("Connected Sensors");
//    }
//}
//
//void MainInterfaceLayer::onDraw() {
//    M5.Lcd.setTextSize(1);
//    switch (MQTT::getConnectionStatus()) {
//    case DISCONNECTED:
//        M5.Lcd.setTextColor(TFT_RED);
//        M5.Lcd.drawRightString("Disconnected", 308, 9, 2);
//        break;
//    case WIFICONNECTED:
//        M5.Lcd.setTextColor(TFT_YELLOW);
//        M5.Lcd.drawRightString("WiFi", 308, 9, 2);
//        break;
//    case MQTTCONNECTED:
//        M5.Lcd.setTextColor(TFT_GREEN);
//        M5.Lcd.drawRightString("WiFi+MQTT", 308, 9, 2);
//        break;
//    }
//
//    M5.Lcd.setTextColor(TFT_WHITE);
//    M5.Lcd.setTextSize(2);
//
//    if (SensorRegistry::getConnectedUnits().size() == 0)
//        M5.Lcd.setTextColor(TFT_DARKGREY);
//
//    M5.Lcd.setCursor(20, 220);
//    M5.Lcd.printf("Select");
//
//    if (SensorRegistry::getConnectedUnits().size() < 2)
//        M5.Lcd.setTextColor(TFT_DARKGREY);
//
//    M5.Lcd.setCursor(132, 220);
//    M5.Lcd.printf("Prev");
//
//    M5.Lcd.setCursor(235, 220);
//    M5.Lcd.printf("Next");
//
//    M5.Lcd.setTextColor(TFT_WHITE);
//
//    displaySensors();
//}
//
//void MainInterfaceLayer::onLoop() {
//    //Timer timer;
//    MQTT::loop();
//    //timer.print("MQTT loop");
//
//    //Timer timer2;
//    SensorRegistry::gatherDataLoop();
//    //timer2.print("Gather data loop");
//
//    updateHeartbeatExecutor.update();
//
//
//    ConnectionStatus currentConnectionStatus = MQTT::getConnectionStatus();
//    if (s_previousConnectionStatus != currentConnectionStatus) {
//        s_previousConnectionStatus = currentConnectionStatus;
//        redraw();
//    } else if (currentConnectionStatus == ConnectionStatus::MQTTCONNECTED) {
//        MQTT::Communication::handshake();
//    }
//
//
//    int32_t unitCount = (int32_t)SensorRegistry::getConnectedUnits().size();
//    if (M5.BtnA.isPressed()) {
//
//    } else if (M5.BtnB.isPressed()) {
//        s_selectedSensorIndex--;
//        if (s_selectedSensorIndex < 0) {
//            s_selectedSensorIndex = unitCount - 1;
//        }
//        redraw();
//    } else if (M5.BtnC.isPressed()) {
//        s_selectedSensorIndex++;
//
//        if (s_selectedSensorIndex > unitCount - 1) {
//            s_selectedSensorIndex = 0;
//        }
//        redraw();
//    }
//}
//
//void MainInterfaceLayer::onClose() {}

} // namespace Core2Client