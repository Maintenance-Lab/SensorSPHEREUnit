#include "core2client.h"
#include "I2CManager.h"
#include "MQTT.h"
#include "dataStorage.h"
#include "interface/interface.h"
#include "sensorManager.h"
#include "utils/executionTimer.h"
#include "utils/logging.h"
#include <M5Core2.h>
#include <SparkFun_BMI270_Arduino_Library.h>
#include <driver/i2c.h>
#include "config.h"

namespace Core2Client {
SensorSPHEREConfig Client::s_config;
// #define UI_TASK_STACK_SIZE 4096 // Adjust stack size as needed
// #define UI_TASK_PRIORITY 5 // Adjust task priority as needed

// void uiTask(void* pvParameter) {
//
//    while (1) {
//        vTaskDelay(pdMS_TO_TICKS(30));
//    }
//}

Interface interface;

void Client::setup() {
    M5.begin(true, true, true, true, kMBusModeOutput, false);
    INITLOG();

    DataStorage::Initialize();
    // setupUserInterface((Client*)pvParameter, DataStorage::getFileName());

    interface.setup();
    interface.setLayer(InterfaceType::CONFIG);
    // xTaskCreatePinnedToCore(uiTask, "UITask", UI_TASK_STACK_SIZE, this, UI_TASK_PRIORITY, NULL, 1);

    // I2CManager i2cManager;
    // i2cManager.discoverAllPeripherals();
    m_sensorManager.discoverAndRegisterSensors();
    // populateSensorScreen(this);
    // MQTT::initialize();
}

void Client::updateScreenState() {
    if (M5.BtnA.wasPressed()) {
        screenOn ^= true;
        if (screenOn) {
            M5.Axp.SetDCDC3(false);
            M5.Lcd.sleep();
        } else {
            M5.Axp.SetDCDC3(true);
            M5.Lcd.wakeup();
        }
    }
}

void Client::loop() {
    M5.update();

    interface.loop();
    MQTT::loop();
    m_sensorManager.gatherDataLoop();
    updateScreenState();
    // updateUserInterface();
}

} // namespace Core2Client