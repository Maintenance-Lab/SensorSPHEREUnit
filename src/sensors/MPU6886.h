#pragma once
#include "I2C_MPU6886.h"
#include "MQTT.h"
#include "logging.h"
#include "sensor.h"
#include <ArduinoJson.h>
#include <ui.h>

namespace Core2Client {
class MPU6886 : public Sensor {
  private:
    static constexpr uint8_t WHO_AM_I_REG = 0x75;
    static constexpr uint8_t WHO_AM_I_VALUE = 0x19;
    I2C_MPU6886 imu;

  public:
    MPU6886() : imu(I2C_MPU6886_DEFAULT_ADDRESS, Wire1) {}
    static constexpr uint8_t SENSOR_ADDRESS = 0x68;

    MPU6886(uint8_t address, uint8_t channel);
    MPU6886(uint8_t address);
    ~MPU6886() override;

    std::string getName() const override;
    bool testConnection() override;
    uint8_t getAddress() const override { return SENSOR_ADDRESS; }
    void gatherDataLoop() override {
        struct Data {
            float accX, accY, accZ;
            float gyroX, gyroY, gyroZ;
        };
        Data data;
        imu.begin();
        imu.getAccel(&data.accX, &data.accY, &data.accZ);
        imu.getGyro(&data.gyroX, &data.gyroY, &data.gyroZ);

        // Ensure accumulatedData is a String object and formatted data is concatenated
        // String accumulatedData = String(accX, 2) + "," + String(accY, 2) + "," + String(accZ, 2) + "," +
        //                         String(gyroX, 2) + "," + String(gyroY, 2) + "," + String(gyroZ, 2) + "\n";

        JsonDocument doc;
        //doc["sensor"] = getName();
        //doc["channel"] = getChannel();
        doc["data"]["aX"] = data.accX;
        doc["data"]["aY"] = data.accY;
        doc["data"]["aZ"] = data.accZ;
        doc["data"]["gX"] = data.gyroX;
        doc["data"]["gY"] = data.gyroY;
        doc["data"]["gZ"] = data.gyroZ;
        std::string output;
        serializeJson(doc, output);
        //LOGLN(output.c_str());
        appendToConsole(this, output);
        MQTT::writeMessage(output);
    }
};
} // namespace Core2Client