#pragma once

#include "sensor.h"

namespace Core2Client {

class QMP6988 : public Sensor {
  public:
    QMP6988() : Sensor() {}

    String getName() const override {
        return "QMP6988";
    }

    uint8_t getAddress() const override {
        return 0x70;
    }
    // static inline String NAME = "QMP6988";
    // static constexpr uint8_t ADDRESS = 0x70;

    // // Implementing virtual functions
    // const String& getName() const override {
    //     return NAME;
    // }

    // uint8_t getAddress() const override {
    //     return ADDRESS;
    // }


    // static const String NAME;
    // static constexpr uint8_t ADDRESS = 0x70;

    // QMP6988() : Sensor(NAME, ADDRESS) {}

    // ~QMP6988() override = default;
  
    // ------------ OLD CODE ------------
  // private:
  //   static constexpr uint8_t QMP6988_CHIP_ID_REG = 0xD1;
  //   static constexpr uint8_t QMP6988_CHIP_ID_VALUE = 0x5C;

  // public:
  //   static constexpr uint8_t SENSOR_ADDRESS = 0x70;

  //   QMP6988(uint8_t address, uint8_t channel) : Sensor(address, channel) {
  //       // device.begin(&Wire, address, (uint8_t)32,
  //       //             (uint8_t)33); // We currently cant use this library because it reinitializes Wire which causes us
  //       //                           // to connect to internal sensors instead of the external connection
  //   }
  //   QMP6988(uint8_t address) : Sensor(address) {}
  //   ~QMP6988() override;

  //   String getName() const override;
  //   bool testConnection() override;
  //   uint8_t getAddress() const override { return SENSOR_ADDRESS; }
  //   void gatherDataLoop() override {}
};

// const String QMP6988::NAME = "QMP6988";
} // namespace Core2Client