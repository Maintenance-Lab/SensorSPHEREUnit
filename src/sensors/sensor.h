#pragma once

#include <Arduino.h>

namespace Core2Client {

  class Sensor {
    // public:
    //   virtual const String& getName() const = 0;
    //   virtual uint8_t getAddress() const = 0;

    //   virtual ~Sensor() = default;
      // Delete the constructor to prevent instantiation
      // Sensor() = delete;

      // Get methods
      // static const String getName();
      // static unint8_t getAddress();
    public:
    //   Sensor(const String& name, uint8_t address)
    //       : m_name(name), m_address(address) {}

      virtual Sensor() = default;
      virtual ~Sensor() = default;

      virtual String getName() const = 0;
      virtual uint8_t getAddress() const = 0;
      // String getName() const {
      //   return m_name;
      // }
      
      // uint8_t getAddress() const {
      //   return m_address; 
      // }

    //   virtual std::unique_ptr<Sensor> clone() const = 0;

    // private:
    //   const String m_name;
    //   const uint8_t m_address;
  };
} // namespace Core2Client