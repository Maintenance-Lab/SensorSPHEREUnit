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
        float temp;
    };
    Data data;
    imu.getAccel(&data.accX, &data.accY, &data.accZ);
    imu.getGyro(&data.gyroX, &data.gyroY, &data.gyroZ);
    imu.getTemp(&data.temp);
    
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
    //appendToConsole(getUnit(), output);
    DataStorage::StoreData(output + "\n");
}
} // namespace Core2Client