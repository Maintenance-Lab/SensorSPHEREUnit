#include "Arduino_BMI270_BMM150.h"
#include "SparkFun_BMI270_Arduino_Library.h"
#include "sensor.h"

namespace Core2Client {
class BMI270_BMM150 : public Sensor {
  public:
    static constexpr uint8_t ADDRESS = 0x68;
    // static constexpr uint8_t BMM150_CHIP_ID = 0x32; Already defined in the library

    BMI270 imu;
    uint8_t i2cAddress = BMI2_I2C_PRIM_ADDR; // 0x68
    // BoschSensorClass bosch;

    BMI270_BMM150(Unit* unit) : Sensor(unit) {}

    const String getName() const override { return "BMI270 BMM150"; }
    uint8_t getAddress() const override {
       return ADDRESS; }

    bool testConnection() override;
    void gatherData() override;
};
} // namespace Core2Client