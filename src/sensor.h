#pragma once
#include <string>

namespace Core2Client {

class Sensor {
  public:
    uint8_t m_address;
    uint8_t m_channel;
    std::string m_alias;

    Sensor() : m_address(-1), m_channel(-1) {}
    Sensor(uint8_t address, uint8_t channel) : m_address(address), m_channel(channel) {}
    Sensor(uint8_t address) : m_address(address), m_channel(0) {}

    virtual ~Sensor() = default;

    virtual bool testConnection() = 0;
    virtual std::string getName() const = 0;

    uint8_t getAddress() const { return m_address; }
    uint8_t getChannel() const { return m_channel; }
};
} // namespace Core2Client