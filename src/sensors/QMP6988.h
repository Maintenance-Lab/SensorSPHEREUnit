#pragma once

#include "sensor.h"

class QMP6988 : public Sensor {
public:
    static constexpr uint8_t QMP6988_CHIP_ID_REG = 0xD1;
    static constexpr uint8_t QMP6988_CHIP_ID_VALUE = 0x5C;
    
    QMP6988(uint8_t address, uint8_t channel) : Sensor(address, channel) {}
    QMP6988(uint8_t address) : Sensor(address) {}
    ~QMP6988() override;

    std::string getName() const override;
    bool testConnection() override;
};

