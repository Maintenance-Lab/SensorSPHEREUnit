#include "core2client.h"
#include "MQTT.h"
#include "sensorManager.h"
#include "ui.h"
#include "utils/executionTimer.h"
#include "utils/logging.h"
#include <AudioFileSourceSD.h>
#include <AudioGeneratorMP3.h>
#include <AudioOutputI2S.h>
#include <M5Core2.h>
#include <TinyGPS++.h>

namespace Core2Client {
#define UI_TASK_STACK_SIZE 4096 // Adjust stack size as needed
#define UI_TASK_PRIORITY 5 // Adjust task priority as needed
TinyGPSPlus gps;

void uiTask(void* pvParameter) {
    setupUserInterface((Client*)pvParameter, DataStorage::getFileName());

    while (1) {
        updateUserInterface();
        vTaskDelay(pdMS_TO_TICKS(30));
    }
}

AudioGeneratorMP3* mp3;
AudioFileSourceSD* file;
AudioOutputI2S* out;
#define OUTPUT_GAIN 25

void Client::setup() {
    M5.begin(true, true, true, true, kMBusModeOutput, false);
    INITLOG();

    DataStorage::Initialize();
    xTaskCreatePinnedToCore(uiTask, "UITask", UI_TASK_STACK_SIZE, this, UI_TASK_PRIORITY, NULL, 1);

    m_sensorManager.discoverAndRegisterSensors();
    populateSensorScreen(this);
    MQTT::initialize();
    M5.Axp.SetSpkEnable(true);
    file = new AudioFileSourceSD("/windows.mp3");
    out = new AudioOutputI2S(0, 0);
    out->SetPinout(12, 0, 2);
    out->SetOutputModeMono(true);
    out->SetGain((float)OUTPUT_GAIN / 100.0);
    mp3 = new AudioGeneratorMP3();
    mp3->begin(file, out);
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
    if (mp3 != nullptr && mp3->isRunning()) {
        mp3->loop();
    } else {
        mp3->stop();
        delete mp3;
        mp3 = nullptr;
        delete file;
        delete out;
    }
    // LOGLN(gps.location.isValid());
    M5.update();
    MQTT::loop();
    m_sensorManager.gatherDataLoop();
    updateScreenState();
    // delay(5);
}

} // namespace Core2Client