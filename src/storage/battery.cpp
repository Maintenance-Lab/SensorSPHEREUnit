#include <M5Core2.h>

namespace Core2Client {

int getBatteryPercentage() {
    float batVoltage = M5.Axp.GetBatVoltage();
    return (batVoltage < 3.2) ? 0 : (batVoltage - 3.2) * 100;
}

void displayBattery() {
    int batteryLevel = getBatteryPercentage();
    M5.Lcd.setTextSize(1);
    if (batteryLevel > 75) {
        M5.Lcd.setTextColor(TFT_GREEN);
        M5.Lcd.drawRightString("[|||||] ", 318, 1, 1); 
    } else if (batteryLevel > 50) {
        M5.Lcd.setTextColor(TFT_YELLOW);
        M5.Lcd.drawRightString("[|||| ] ", 318, 1, 1); 
    } else if (batteryLevel > 25) {
        M5.Lcd.setTextColor(TFT_ORANGE);
        M5.Lcd.drawRightString("[|||  ] ", 318, 1, 1); 
    } else if (batteryLevel > 10) {
        M5.Lcd.setTextColor(TFT_RED);
        M5.Lcd.drawRightString("[||   ] ", 318, 1, 1); 
    } else {
        M5.Lcd.setTextColor(TFT_RED);
        M5.Lcd.drawRightString("[|    ] ", 318, 1, 1); 
    }
    M5.Lcd.setTextSize(2);
    M5.Lcd.setTextColor(TFT_WHITE);
}
} // namespace Core2Client