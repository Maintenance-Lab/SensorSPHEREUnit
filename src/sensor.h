#pragma once
#include <string>

class Sensor {
public:
  uint8_t m_address;
  uint8_t m_channel;
  std::string m_alias;

  Sensor(uint8_t address, uint8_t channel);
  Sensor(uint8_t address);
  virtual ~Sensor();

  virtual bool testConnection() = 0;
  virtual std::string getName() const = 0;

  uint8_t getAddress() const;
  uint8_t getChannel() const;
};