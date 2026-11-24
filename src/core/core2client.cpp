#include "core/core2client.h"
#include "communication/MQTT.h"
#include "context.h"
#include "hardware/bottom2Led.h"
#include "sensors/sensorManager.h"
#include "sensors/sensorRegistry.h"
#include "storage/dataStorage.h"
#include "utils/executionTimer.h"
#include "utils/logging.h"
#include <M5Core2.h>

namespace Core2Client {
Context s_ctx;

void Client::setup() {
    M5.begin(true, true, true, true, kMBusModeOutput, false);
    INITLOG();

    Bottom2Led::initialize();

    MQTT::initializeMacAddress();

    s_ctx.setup();
    // s_interface.setup();
    // s_interface.setLayer(InterfaceType::CONFIG);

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

    s_ctx.loop();

    updateScreenState();
}
} // namespace Core2Client
