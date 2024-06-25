#include "MPU6886.h"
#include <ArduinoJson.h>
#include <dataStorage.h>
#include <ui.h>

namespace Core2Client {

bool MPU6886::testConnection() {
    Wire.beginTransmission(getAddress());
    Wire.write(WHO_AM_I_REG); // Request the WHO_AM_I register
    if (Wire.endTransmission(false) == 0 && Wire.requestFrom(getAddress(), (uint8_t)1) == 1) {
        uint8_t whoAmI = Wire.read();
        return whoAmI == WHO_AM_I_VALUE; // Check if the read value matches the expected value
    }
    return false; // Communication failure or wrong device
}

void MPU6886::gatherData() {
    struct Data {
        float accX, accY, accZ;
        float gyroX, gyroY, gyroZ;
    };
    Data data;
    imu.begin();
    imu.getAccel(&data.accX, &data.accY, &data.accZ);
    imu.getGyro(&data.gyroX, &data.gyroY, &data.gyroZ);

    JsonDocument doc;
    doc["sensor"] = getName();
    // doc["channel"] = getChannel();
    doc["data"]["t"] = millis();
    doc["data"]["aX"] = data.accX;
    doc["data"]["aY"] = data.accY;
    doc["data"]["aZ"] = data.accZ;
    doc["data"]["gX"] = data.gyroX;
    doc["data"]["gY"] = data.gyroY;
    doc["data"]["gZ"] = data.gyroZ;
    String output;
    serializeJson(doc, output);
    appendToConsole(getUnit(), output);
    DataStorage::StoreData(output + "\n");
}
} // namespace Core2Client