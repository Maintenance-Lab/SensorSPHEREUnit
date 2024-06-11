#pragma once

#include "sensor.h"

namespace Core2Client {

class QMP6988 : public Sensor {
  public:
    static constexpr uint8_t ADDRESS = 0x70;
    QMP6988() : Sensor() {}

    const String getName() const override { return "QMP6988"; }
    uint8_t getAddress() const override { return ADDRESS; }

    bool testConnection() override { return true; }
    void gatherDataLoop() override {}
};
} // namespace Core2Client