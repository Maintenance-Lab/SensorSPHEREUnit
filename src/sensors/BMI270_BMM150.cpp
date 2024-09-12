#include "BMI270_BMM150.h"
#include <ArduinoJson.h>
#include <dataStorage.h>
#include <utils/logging.h>

#define __MBED__
namespace Core2Client {
bool BMI270_BMM150::testConnection() {
    /*
    unsigned success = bmi270.init(I2C_NUM_0, BIM270_SENSOR_ADDR);
    unsigned status = bmp.begin(BMP280_SENSOR_ADDR);
    LOGLN("BMI270_BMM150::testConnection():");
    LOGLN(success);
    LOGLN(status);
    return success && status;
*/
    Wire.begin();
    auto a = imu.beginI2C(i2cAddress, Wire);
    bool success = a == BMI2_OK;
    LOG("BMI270_BMM150::testConnection(): ");
    LOG(a);
    LOG(" ");
    LOGLN(success ? "Success" : "Failed");

    return success;
}

void BMI270_BMM150::gatherData() {

    struct Data {
        float accX, accY, accZ;
        float gyroX, gyroY, gyroZ;
        float magX, magY, magZ;
    };
    Data data;
    imu.getSensorData();

    // bosch.readGyroscope(data.gyroX, data.gyroY, data.gyroZ);
    // bosch.readMagneticField(data.magX, data.magY, data.magZ);
    // bosch.readAcceleration(data.accX, data.accY, data.accZ);

    JsonDocument doc;
    doc["sensor"] = getName();
    // doc["channel"] = getChannel();
    doc["data"]["t"] = millis();
    doc["data"]["aX"] = imu.data.accelX;
    doc["data"]["aY"] = imu.data.accelY;
    doc["data"]["aZ"] = imu.data.accelZ;
    // doc["data"]["gX"] = data.gyroX;
    // doc["data"]["gY"] = data.gyroY;
    // doc["data"]["gZ"] = data.gyroZ;
    // doc["data"]["mX"] = data.magX;
    // doc["data"]["mY"] = data.magY;
    // doc["data"]["mZ"] = data.magZ;
    String output;
    serializeJson(doc, output);
    LOGLN(output.c_str());
    //appendToConsole(getUnit(), output);
    DataStorage::StoreData(output + "\n");
}
} // namespace Core2Client