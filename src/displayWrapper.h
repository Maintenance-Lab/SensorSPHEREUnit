#pragma once

#include <M5Core2.h>

namespace core2client {
class DisplayWrapper {
    public:
        void initialize(bool LCDEnable = true, bool SDEnable = true,
                bool SerialEnable = true, bool I2CEnable = false,
                mbus_mode_t mode = kMBusModeOutput, bool SpeakerEnable = true);
        void writeText(String text, int x, int y);
        void renderTopBar();
        void changeTextSize(uint8_t textSize);
        uint8_t getTextSize() const;
    private:
        uint8_t currentTextSize = 1;
        void displayCenteredText(const String &text, bool centerHorizontally = true, bool centerVertically = true) {
            int screenWidth = M5.Lcd.width();
            int screenHeight = M5.Lcd.height();

            int textWidth = (6*currentTextSize) * text.length(); // Approximate width of each character is 12 pixels at text size 1
            int textHeight = 8 * currentTextSize; // Approximate height of each character is 8 pixels at text size 1
            
            int cursorX = M5.Lcd.getCursorX();
            int cursorY = M5.Lcd.getCursorY();

            int textX = (screenWidth - textWidth) / 2;
            int textY = (screenHeight - textHeight) / 2;

            if (centerHorizontally && centerVertically) {
                M5.Lcd.setCursor(textX, textY);
            } else if (centerHorizontally) {
                M5.Lcd.setCursor(textX, cursorY);
            } else if (centerVertically) {
                M5.Lcd.setCursor(cursorX, textY);
            }

            M5.Lcd.print(text);
        }
        float getBatteryPercentage() {
            float batVoltage = M5.Axp.GetBatVoltage();
            return ( batVoltage < 3.2 ) ? 0 : ( batVoltage - 3.2 ) * 100;
        }
};
}