#include "displayWrapper.h"

namespace core2client {
uint8_t currentTextSize = 1; // Default text size

void DisplayWrapper::initialize(bool LCDEnable, bool SDEnable, bool SerialEnable, bool I2CEnable, mbus_mode_t mode, bool SpeakerEnable) {
  // Initialize M5Stack
  M5.begin(LCDEnable, SDEnable, SerialEnable, I2CEnable, mode, SpeakerEnable);

  M5.Lcd.fillScreen(BLACK);   // Clear screen
  M5.Lcd.setCursor(0, 0);     // Reset cursor position
  M5.Lcd.setTextColor(WHITE); // Set text color
  changeTextSize(2);

  renderTopBar();
}

void DisplayWrapper::writeText(String text, int x, int y) {
  M5.Lcd.setCursor(x, y);
  M5.Lcd.print(text);
}

void DisplayWrapper::changeTextSize(uint8_t textSize) {
  currentTextSize = textSize;
  M5.Lcd.setTextSize(textSize);
}

uint8_t DisplayWrapper::getTextSize() const { return currentTextSize; }

void DisplayWrapper::renderTopBar() {
  uint16_t barColor = 0x007acc; // Blue
  int tempFontSize = getTextSize();

  changeTextSize(2);

  // Bar
  M5.Lcd.fillRect(0, 0, 320, getTextSize() * 12, barColor);

  // Text
  M5.Lcd.setCursor(0, 5);
  displayCenteredText("Maintenance Lab", true, false);

  // Battery percentage
  float battery = getBatteryPercentage();
  String batteryText = String(battery, 0) + "%"; // '0' specifies the number of decimal places
  writeText(batteryText, 280, 5);

  changeTextSize(tempFontSize); // Restore previous text size
}
} // namespace core2client