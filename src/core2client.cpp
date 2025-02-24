#include "core2client.h"
#include "MQTT.h"
#include "config.h"
#include "dataStorage.h"
#include "interface/interface.h"
#include "sensorManager.h"
#include "sensorRegistry.h"
#include "utils/executionTimer.h"
#include "utils/logging.h"
#include <M5Core2.h>

namespace Core2Client {
SensorSPHEREConfig s_config;
Interface s_interface;

void Client::setup() {
    M5.begin(true, true, true, true, kMBusModeOutput, false);
    INITLOG();

    DataStorage::Initialize(10, 1000, DataStorageType::MQTT_STORAGE);

    s_interface.setup();
    s_interface.setLayer(InterfaceType::CONFIG);

    // SensorManager sensorManager;
    // sensorManager.discoverActiveAddresses();
}

void Client::updateScreenState() {
    /*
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
    */
}

void Client::loop() {
    M5.update();

    s_interface.loop();

    updateScreenState();
}

SensorSPHEREConfig& Client::getConfig() { return s_config; }

} // namespace Core2Client