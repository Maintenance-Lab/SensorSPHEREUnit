#include "client.h"
#include "ClosedCube_TCA9548A.h"
#include "sensors.h"
#include "ui.h"
#include <M5Core2.h>
#include <vector>

namespace core2client {
#define UART_BAUD 9600

ClosedCube::Wired::TCA9548A multiplexer;
bool isUsingMultiplexer = false;
std::vector<std::unique_ptr<Sensor>> connectedSensors;

std::vector<std::string>
getSensorNames(const std::vector<std::unique_ptr<Sensor>> &sensors) {
  std::vector<std::string> names;
  Serial.print(sensors.size());
  for (const auto &sensor : sensors) {
    Serial.print(sensor->getName().c_str());
    if (sensor->getChannel() == 0) {
      names.push_back(sensor->getName());
    } else {
      names.push_back(sensor->getName() + std::string(":") +
                      std::to_string(sensor->getChannel()));
    }
  }
  return names;
}

void printConnectedSensors() {
  if (connectedSensors.size() == 0) {
    Serial.println("No sensors detected");
  }

  for (const auto &sensor : connectedSensors) {
    Serial.print("Sensor address: 0x");
    Serial.print(sensor->m_address, HEX);
    Serial.print(" Sensor channel: ");
    Serial.print(sensor->m_channel);
    Serial.print(" Sensor name: ");
    Serial.println(sensor->getName().c_str());
  }
}

void scanI2CAddressesForSensors(uint8_t channel) {
  uint8_t returnCode = 0;
  uint8_t address;

  for (address = 0x01; address < 0x7F; address++) {
    Wire.beginTransmission(address);
    returnCode = Wire.endTransmission();

    if (returnCode == 0) {
      Serial.print("Detected sensor at address 0x");
      Serial.println(address, HEX);
      auto sensor = SensorRegistry::createDevice(address, channel);
      if (sensor != nullptr) {
        connectedSensors.push_back(std::move(sensor));
      }
    }
  }
}

void discoverAndRegisterSensors() {
  connectedSensors.clear();

  PaHUB tca(0x70);
  isUsingMultiplexer = tca.testConnection();
  Serial.print("IsUsingMultiplexer: ");
  Serial.println(isUsingMultiplexer);
  if (isUsingMultiplexer) {
    uint8_t returnCode = 0;
    for (uint8_t channel = 0; channel < TCA9548A_MAX_CHANNELS; channel++) {
      returnCode = multiplexer.selectChannel(channel);
      if (returnCode == 0) {
        scanI2CAddressesForSensors(channel);
      }
    }
  } else {
    scanI2CAddressesForSensors(0);
  }
  printConnectedSensors();
}

void setup() {
  SensorRegistry::initialize();
  M5.begin(true, true, true, true);
  Serial.begin(UART_BAUD);
  multiplexer.address(TCA9548A_I2C_ADDRESS);
  setupUserInterface();
  discoverAndRegisterSensors();
  setupSensorScreen(getSensorNames(connectedSensors), isUsingMultiplexer);
}

void loop() {
  M5.update();
  updateUserInterface();
  delay(5);
}
} // namespace core2client