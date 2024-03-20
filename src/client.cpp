#include "client.h"
#include "logging.h"
#include "sensorManager.h"
#include "ui.h"
#include <M5Core2.h>

namespace Core2Client {

void Client::setup() {
    M5.begin(true, true, true, true);
    INITLOG();

    m_sensorManager.discoverAndRegisterSensors();

    setupUserInterface(this);
    populateSensorScreen(this);
}

void Client::loop() {
    M5.update();
    updateUserInterface();
    delay(5);
}

} // namespace Core2Client