#include "client.h"
#include "sensorManager.h"
#include "logging.h"
#include "ui.h"
#include <M5Core2.h>

namespace Core2Client {

void setup() {
    INITLOG();
    
    SensorManager sensorManager;
    sensorManager.discoverAndRegisterSensors();

    M5.begin(true, true, true, true);
    setupUserInterface();
    setupSensorScreen(sensorManager.getSensorNames(), sensorManager.getIsUsingMultiplexer());
}

void loop() {
    M5.update();
    updateUserInterface();
    delay(5);
}

} // namespace Core2Client