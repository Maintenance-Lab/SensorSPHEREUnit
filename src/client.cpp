#include "client.h"
#include "ClosedCube_TCA9548A.h"
#include "bottomWrapper.h"
#include "devices.h"
#include "ui.h"
#include <M5Core2.h>
#include <vector>

namespace core2client {
#define UART_BAUD 9600

BottomWrapper bottom;
ClosedCube::Wired::TCA9548A multiplexer;
bool isUsingMultiplexer = false;

void setup() {
  M5.begin(true, true, true, true);
  Serial.begin(UART_BAUD);
  multiplexer.address(TCA9548A_I2C_ADDRESS);
  intializeUI();
  bottom.startup_lights();
}

void printAddress(uint8_t address) {
  Serial.print("0x");
  if (address < 0x10) {
    Serial.print("0");
  }
  Serial.println(address, HEX);
}

std::vector<std::unique_ptr<Sensor>> connectedSensors;

void printConnectedDevices() {
  if (connectedSensors.size() == 0) {
    Serial.println("No sensors detected");
  }

  for (const auto &sensor : connectedSensors) {
    Serial.print("Sensor address: 0x");
    Serial.print(sensor->m_address, HEX);
    Serial.print(" Sensor channel: ");
    Serial.print(sensor->m_channel);
    Serial.print(" Sensor name: ");
    Serial.println(getDeviceName(sensor->m_address).c_str());
  }
  SensorFactory::createDevice(0x70, 0);
}

void checkAllAddressesForSensors() {
  uint8_t returnCode = 0;
  uint8_t address;

  for (address = 0x01; address < 0x7F; address++) {
    Wire.beginTransmission(address);
    returnCode = Wire.endTransmission();

    if (returnCode == 0) {
      // connectedSensors.emplace_back(address, channel);
    }
  }
}

void detectSensors(SensorType sensorType) {
  connectedSensors.clear();

  TCA9548A tca(0x70);
  isUsingMultiplexer = tca.testConnection();
  if (isUsingMultiplexer) {
    uint8_t returnCode = 0;
    for (uint8_t channel = 0; channel < TCA9548A_MAX_CHANNELS; channel++) {
      returnCode = multiplexer.selectChannel(channel);
      if (returnCode == 0) {
        checkAllAddressesForSensors();
      }
    }
  } else {
    checkAllAddressesForSensors();
  }
  printConnectedDevices();
}

void loop() {
  M5.update();
  updateUI();
  delay(5);
}
} // namespace core2client