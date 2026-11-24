#pragma once
#include "unit.h"

#define BIM270_SENSOR_ADDR 0x68
#define BMP280_SENSOR_ADDR 0x76

namespace Core2Client {

class IMUPRO : public Unit {
  public:
    //IMUPRO() : bmi(), bmp(&Wire) {}

    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU PRO"; }
    const String getDisplayName() const override { return "Pro motion sensor (IMU)"; }

    virtual void gatherData() override {}

    virtual bool testSensorConnection() override {
    }

  private:
    //BMI270::BMI270 bmi;
    //Adafruit_BMP280 bmp;
};
} // namespace Core2Client
