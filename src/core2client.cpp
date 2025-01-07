#include "core2client.h"
#include "MQTT.h"
#include "config.h"
#include "dataStorage.h"
#include "interface/interface.h"
#include "sensorManager.h"
#include "units/ENV3.h"
#include "units/TOF.h"
#include "units/IMUPRO.h"
#include "units/IMU_ext.h"
#include "units/IMU_int.h"
#include "utils/executionTimer.h"
#include "utils/logging.h"
#include <M5Core2.h>

namespace Core2Client {
SensorSPHEREConfig s_config;
Interface s_interface;

// #define UI_TASK_STACK_SIZE 4096 // Adjust stack size as needed
// #define UI_TASK_PRIORITY 5 // Adjust task priority as needed

// void uiTask(void* pvParameter) {
//
//    while (1) {
//        vTaskDelay(pdMS_TO_TICKS(30));
//    }
//}
IMU_int* imu_int;
IMU_ext* imu_ext;
ENV3* env3;
TOF* tof;
IMUPRO* imu_pro;

void Client::setup() {
    M5.begin(true, true, true, true, kMBusModeOutput, false);
    INITLOG();

    imu_int = new IMU_int();
    imu_ext = new IMU_ext();
    env3 = new ENV3();
    tof = new TOF();
    imu_pro = new IMUPRO();

    LOG("IMU_int test connection: ");
    LOGLN(imu_int->testSensorConnection());

    LOG("IMU_ext test connection: ");
    LOGLN(imu_ext->testSensorConnection());

    LOG("ENV3 test connection: ");
    LOGLN(env3->testSensorConnection());

    LOG("TOF test connection: ");
    LOGLN(tof->testSensorConnection());

    LOG("IMU PRO test connection: ");
    LOGLN(imu_pro->testSensorConnection());

    DataStorage::Initialize();
    // setupUserInterface((Client*)pvParameter, DataStorage::getFileName());

    s_interface.setup();
    s_interface.setLayer(InterfaceType::CONFIG);
    // xTaskCreatePinnedToCore(uiTask, "UITask", UI_TASK_STACK_SIZE, this, UI_TASK_PRIORITY, NULL, 1);

    // I2CManager i2cManager;
    // i2cManager.discoverAllPeripherals();
    // populateSensorScreen(this);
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

    imu_pro->gatherData();
    s_interface.loop();

    updateScreenState();
    // updateUserInterface();
}

SensorSPHEREConfig& Client::getConfig() { return s_config; }

} // namespace Core2Client