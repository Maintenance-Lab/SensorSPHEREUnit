#include "MPU6886_int.h"
#include <ArduinoJson.h>
#include <dataStorage.h>

namespace Core2Client {

bool MPU6886_int::testConnection() {
    Wire1.begin(21, 22);
    m_imu.begin();
    Wire1.beginTransmission(getAddress());
    Wire1.write(WHO_AM_I_REG); // Request the WHO_AM_I register
    if (Wire.endTransmission(false) == 0 && Wire1.requestFrom(getAddress(), (uint8_t)1) == 1) {
        uint8_t whoAmI = Wire1.read();
        return whoAmI == WHO_AM_I_VALUE; // Check if the read value matches the expected value
    }
    return false; // Communication failure or wrong device
}

void MPU6886_int::gatherData() {
    struct Data {
        float accX, accY, accZ;
        float gyroX, gyroY, gyroZ;
        float temp;
    };
    Data data;
    m_imu.getAccel(&data.accX, &data.accY, &data.accZ);
    m_imu.getGyro(&data.gyroX, &data.gyroY, &data.gyroZ);
    m_imu.getTemp(&data.temp);

    JsonDocument doc;
    doc["sensor"] = getName();
    doc["d"]["t"] = millis();
    doc["d"]["aX"] = data.accX;
    doc["d"]["aY"] = data.accY;
    doc["d"]["aZ"] = data.accZ;
    doc["d"]["gX"] = data.gyroX;
    doc["d"]["gY"] = data.gyroY;
    doc["d"]["gZ"] = data.gyroZ;
    doc["d"]["tmp"] = data.temp;

    String output;
    serializeJson(doc, output);
    DataStorage::StoreData(output + "\n");
}
} // namespace Core2Client