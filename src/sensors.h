#pragma once
#include "rowin.h"
#include <Wire.h>
#include <string>
#include <unordered_map>

namespace core2client {
#define VL53L0X_ADDRESS 0x29
#define BH1750FVI_ADDRESS 0x23
#define MLX90640_ADDRESS 0x33
#define SHT30_ADDRESS 0x44 // Same module as QMP6988
#define MPU6886_ADDRESS 0x68
#define QMP6988_ADDRESS 0x70 // Same module as SHT30
#define AXP192_ADDRESS 0x34
#define TCA9548A_I2C_ADDRESS 0x70
#define UNK2_ADDRESS 0x38
#define UNK3_ADDRESS 0x51

// Map of I2C device addresses to device names
const std::unordered_map<uint32_t, std::string> deviceAddresses = {
    {0x29, "VL53L0X"}, {0x23, "BH1750FVI"}, {0x33, "MLX90640"},
    {0x40, "SHT30"},                      // Same module as QMP6988
    {0x68, "MPU6886"}, {0x70, "QMP6988"}, // Same module as SHT30
    {0x34, "AXP192"},  {0x38, "UNK2"},      {0x51, "UNK3"}};

std::string getDeviceName(uint32_t address) {
  auto it = deviceAddresses.find(address);
  if (it != deviceAddresses.end()) {
    return it->second;
  } else {
    return "UNKNOWN";
  }
}

class Sensor {
public:
  uint8_t m_address;
  uint8_t m_channel;

  Sensor() : m_address(-1), m_channel(-1) {}
  Sensor(uint8_t address, uint8_t channel)
      : m_address(address), m_channel(channel) {}
  Sensor(uint8_t address) : m_address(address), m_channel(0) {}
  virtual ~Sensor() = default;

  virtual bool testConnection() = 0;
  virtual std::string getName() const = 0;

  uint8_t getAddress() const { return m_address; }
  uint8_t getChannel() const { return m_channel; }
};

// TCA9548A / PCA9548AP
class PaHUB : public Sensor {
public:
  PaHUB(uint8_t address, uint8_t channel) : Sensor(address, channel) {}
  PaHUB(uint8_t address) : Sensor(address) {}
  ~PaHUB() override {}

  std::string getName() const override { return "PaHUB"; }

  bool testConnection() override {
    Wire.beginTransmission(m_address);
    Wire.write(0x01); // Command to select channel 0
    if (Wire.endTransmission() == 0) {
      Wire.requestFrom((uint8_t)m_address, (uint8_t)1); // Request 1 byte from
                                                        // the control register
      if (Wire.available()) {
        if (Wire.read() == 0x01) {
          return true;
        }
      }
    }
    return false;
  }
};

class QMP6988 : public Sensor {
public:
#define QMP6988_CHIP_ID_REG 0xD1
#define QMP6988_CHIP_ID_VALUE 0x5C

  QMP6988(uint8_t address, uint8_t channel) : Sensor(address, channel) {}
  QMP6988(uint8_t address) : Sensor(address) {}
  ~QMP6988() override {}

  std::string getName() const override { return "QMP6988"; }

  bool testConnection() override {
    Wire.beginTransmission(m_address);
    Wire.write(QMP6988_CHIP_ID_REG);

    // Check if the device is ready for communication
    if (Wire.endTransmission(false) != 0) {
      return false;
    }

    // Request 1 byte from the device
    if (Wire.requestFrom((uint8_t)0x70, (uint8_t)1) != 1) {
      return false;
    }
    uint8_t chipId;
    // Read the chip ID
    try {
      chipId = Wire.read();
    } catch (...) {
      return false;
    }
    return chipId == QMP6988_CHIP_ID_VALUE;
  }
};

class SHT30 : public Sensor {
public:
  SHT30(uint8_t address, uint8_t channel = 0) : Sensor(address, channel) {}
  ~SHT30() override {}

  std::string getName() const override { return "SHT30"; }

  bool testConnection() override {
    Wire.beginTransmission(m_address);
    Wire.write(0x2C); // One of the commands for high repeatability measurement
    Wire.write(0x06); // without clock stretching as an example
    if (Wire.endTransmission() == 0) {
      // Assuming the sensor is ready if we can write to it successfully
      return true;
    }
    return false;
  }
};

class SensorFactory {
public:
  static std::unique_ptr<Sensor> createDevice(uint8_t addr, uint8_t chan) {
    switch (addr) {
    case 0x44: {
      std::unique_ptr<SHT30> s1(new SHT30(0x44));
      if (s1->testConnection()) {
        return std::move(s1);
      }
    } break;
    case 0x70: {
      std::unique_ptr<QMP6988> s1(new QMP6988(0x70));
      if (s1->testConnection()) {
        return std::move(s1);
      }

      // std::unique_ptr<PaHUB> s2(new PaHUB(0x70)); //This is not actually a
      // sensor if(s2->testConnection()) {
      //  return std::move(s2);
      //}

      break; // Break is needed to exit the switch statement
    }
    }
    return nullptr;
  }
};

} // namespace core2client