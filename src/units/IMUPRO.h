#pragma once

#include "UnitDefinition.h"
//#include "sensors/BMP280.h"
#include "sensors/BMI270_BMM150.h"
//#include "sensors/BMM150.h"
#include "unit.h"


namespace Core2Client {

class IMUPRO : public Unit {
  public:
    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU PRO"; }
};

class IMUPRODefinition : public UnitDefinition<IMUPRO> {
  public:
    IMUPRODefinition() : UnitDefinition() {
        //registerSensor<BMP280>(BMP280::ADDRESS);
        registerSensor<BMI270_BMM150>(BMI270_BMM150::ADDRESS);
        //registerSensor<BMM150>(BMM150::ADDRESS);
    }

    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "IMU PRO"; }
};
} // namespace Core2Client