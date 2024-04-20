#include "core2client.h"
#include "MQTT.h"
#include "logging.h"
#include "sensorManager.h"
#include "ui.h"
#include <M5Core2.h>
#include <TinyGPS++.h>

namespace Core2Client {
#define UI_TASK_STACK_SIZE 4096 // Adjust stack size as needed
#define UI_TASK_PRIORITY 5 // Adjust task priority as needed
TinyGPSPlus gps;

void uiTask(void* pvParameter) {
    setupUserInterface((Client*)pvParameter);

    while (1) {
        updateUserInterface();
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void Client::setup() {
    M5.begin(true, true, true, true);
    INITLOG();

    xTaskCreatePinnedToCore(uiTask, "UITask", UI_TASK_STACK_SIZE, this, UI_TASK_PRIORITY, NULL, 1);

    m_sensorManager.discoverAndRegisterSensors();
    populateSensorScreen(this);
    //MQTT::initialize();
}

void Client::loop() {
    LOGLN(gps.location.isValid());
    M5.update();
    //MQTT::loop();
    m_sensorManager.gatherDataLoop();
    //appendToConsole(nullptr, "Test");
    delay(5);
}

} // namespace Core2Client