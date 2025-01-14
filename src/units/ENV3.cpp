/*
#include "ENV3.h"
#include "utils/constants.h"
#include "utils/logging.h"

namespace Core2Client {
void ENV3::gatherData() {
    qmp.update();

    // Instead of sht3x.update(), read from SHT3X manually in periodic mode
    float cTemp = 0.0f;
    float humidity = 0.0f;
    if (readSHT3xPeriodicData(cTemp, humidity)) {
        float combinedTemp = (qmp.cTemp + cTemp) / 2.0f;

        LOG("ENV3 gather data: ");
        LOG(qmp.altitude);
        LOG(" ");
        LOG(combinedTemp);
        LOG(" ");
        LOG(qmp.pressure);
        LOG(" ");
        LOG(humidity);
        LOGLN("");
    }
}

bool ENV3::testSensorConnection() {
    bool begin = qmp.begin(&Wire, QMP6988_SLAVE_ADDRESS_L, SDA_EXTERNAL, SCL_EXTERNAL, 400000U) &&
                 sht3x.begin(&Wire, SHT3X_I2C_ADDR, SDA_EXTERNAL, SCL_EXTERNAL, 400000U);

    if (!begin) {
        return false;
    }

    return setSHT3xPeriodicMode();
}
} // namespace Core2Client
*/