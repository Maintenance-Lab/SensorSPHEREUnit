#pragma once
#include "sensors/sensor.h"

namespace Core2Client {

class QMP6988 : public Sensor {
  private:
    static constexpr uint8_t QMP6988_CHIP_ID_REG = 0xD1;
    static constexpr uint8_t QMP6988_CHIP_ID_VALUE = 0x5C;

  public:
    static constexpr uint8_t ADDRESS = 0x70;


    const String getName() const override { return "QMP6988";}
    uint8_t getAddress() const override { return ADDRESS; }
    bool testConnection() override;
    void gatherDataLoop() override {}
};
} // namespace Core2Client