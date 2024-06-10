#pragma once

#include "sensor.h"

namespace Core2Client {

class MPU6886 : public Sensor {
  public:
    MPU6886() : Sensor() {}

    String getName() const override {
        return "MPU6886";
    }

    uint8_t getAddress() const override {
        return 0x68;
    }
    // std::unique_ptr<Sensor> clone() const override {
    //     return std::unique_ptr<Sensor>(new MPU6886());
    // }
    // ------------ OLD CODE ------------

    // static constexpr uint8_t ADDRESS = 0x68;
    // MPU6886() : Sensor("MPU6886", ADDRESS) {}
    
    // static constexpr uint8_t WHO_AM_I_REG = 0x75;
    // static constexpr uint8_t WHO_AM_I_VALUE = 0x19;
    // I2C_MPU6886 imu;

    // String getName() const override { return "MPU6886"; }
    // uint8_t getAddress() const override { return SENSOR_ADDRESS; }

    // bool testConnection() override;
    // void gatherDataLoop() override {
    //     struct Data {
    //         float accX, accY, accZ;
    //         float gyroX, gyroY, gyroZ;
    //     };
    //     Data data;
    //     imu.begin();
    //     imu.getAccel(&data.accX, &data.accY, &data.accZ);
    //     imu.getGyro(&data.gyroX, &data.gyroY, &data.gyroZ);

    //     JsonDocument doc;
    //     doc["sensor"] = getName();
    //     doc["channel"] = getChannel();
    //     doc["data"]["t"] = millis();
    //     doc["data"]["aX"] = data.accX;
    //     doc["data"]["aY"] = data.accY;
    //     doc["data"]["aZ"] = data.accZ;
    //     doc["data"]["gX"] = data.gyroX;
    //     doc["data"]["gY"] = data.gyroY;
    //     doc["data"]["gZ"] = data.gyroZ;
    //     String output;
    //     serializeJson(doc, output);
    //     appendToConsole(this, output);
    //     DataStorage::StoreData(output + "\n");
    // }
};

} // namespace Core2Client