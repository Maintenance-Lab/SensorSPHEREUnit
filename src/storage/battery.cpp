#include "storage/battery.h"
#include <M5Core2.h>
#include <Preferences.h>

namespace Core2Client {

// The AXP192 voltage range that maps to 0-100%:
//   3.2V = 0%, 4.2V = 100%  (1.0V usable range)
// Total battery capacity: Core2 (500 mAh) + Bottom2 (500 mAh) = 1000 mAh combined.
// When only Core2 is used the capacity is 500 mAh.
constexpr float BAT_VOLTAGE_MIN = 3.2f;
constexpr float BAT_VOLTAGE_MAX = 4.2f;
constexpr float BAT_VOLTAGE_RANGE = BAT_VOLTAGE_MAX - BAT_VOLTAGE_MIN; // 1.0V
// If only the Core2 is in use without the Bottom2 base, change to 500.0f.
constexpr float BAT_CAPACITY_MAH = 1000.0f; // Core2 + Bottom2 combined

// Peak voltage tracker for battery health estimation.
// A new battery should reach ~4.2V when fully charged.
// Degraded batteries peak noticeably lower.
static float s_peakVoltage = 0.0f;

// Load persisted peak voltage from NVS on startup
void loadBatteryPeakVoltage() {
    Preferences prefs;
    prefs.begin("battery", true);
    s_peakVoltage = prefs.getFloat("peakV", 0.0f);
    prefs.end();
}

// Save peak voltage to NVS when a new peak is recorded
static void saveBatteryPeakVoltage(float v) {
    Preferences prefs;
    prefs.begin("battery", false);
    prefs.putFloat("peakV", v);
    prefs.end();
}

int getBatteryPercentage() {
    // Li-ion open-circuit voltage breakpoints (approximate, unloaded)
    static const float voltages[] = {3.20f, 3.50f, 3.60f, 3.70f, 3.75f,
                                     3.80f, 3.85f, 3.90f, 3.95f, 4.05f, 4.20f};
    static const float percents[] = {  0.0f,  5.0f, 15.0f, 30.0f, 42.0f,
                                       55.0f, 65.0f, 75.0f, 85.0f, 95.0f, 100.0f};
    constexpr int N = sizeof(voltages) / sizeof(voltages[0]);

    // EMA smoothing to absorb load-induced voltage spikes
    static float s_smoothedVoltage = 0.0f;
    float raw = M5.Axp.GetBatVoltage();
    if (s_smoothedVoltage == 0.0f) s_smoothedVoltage = raw; // first call seed
    s_smoothedVoltage = 0.85f * s_smoothedVoltage + 0.15f * raw; // α = 0.15
    float v = s_smoothedVoltage;

    // Perform Li-ion OCV lookup with linear interpolation
    if (v <= voltages[0])   return 0;
    if (v >= voltages[N-1]) {
        int result = 100;
        // Clamp to 99% while charging to avoid showing "100%" while still on charger
        if (M5.Axp.isCharging()) result = 99;
        return result;
    }
    for (int i = 1; i < N; ++i) {
        if (v <= voltages[i]) {
            float t = (v - voltages[i-1]) / (voltages[i] - voltages[i-1]);
            int result = static_cast<int>(percents[i-1] + t * (percents[i] - percents[i-1]));
            // Clamp to 99% while charging
            if (M5.Axp.isCharging() && result >= 100) result = 99;
            return result;
        }
    }
    return 100;
}

float getBatteryVoltage() {
    return M5.Axp.GetBatVoltage();
}

float getBatteryDrawMilliamps() {
    // AXP192 on M5Core2 (m5stack/M5Core2 v0.1.9): GetBatCurrent() is negative
    // while discharging. Positive = charging current flowing in.
    // Report the magnitude of the discharge draw; return 0 when charging / externally powered.
    float current = M5.Axp.GetBatCurrent();
    return current < 0.0f ? -current : 0.0f;
}

void updateBatteryPeakVoltage() {
    // Only record peak when NOT charging and battery is at least 95% full.
    // This avoids charger inflation and load-induced sag corrupting the estimate.
    if (M5.Axp.isCharging()) return;
    int pct = getBatteryPercentage();
    if (pct < 95) return;  // only near-full readings are meaningful for SoH
    
    float v = M5.Axp.GetBatVoltage();
    if (v > s_peakVoltage) {
        s_peakVoltage = v;
        saveBatteryPeakVoltage(v);
    }
}

int getBatteryHealth() {
    // If we haven't seen a meaningful voltage yet, return -1 (unknown).
    if (s_peakVoltage < BAT_VOLTAGE_MIN) return -1;
    // Map peak observed voltage against the expected max (4.2V = 100% health).
    // A battery that only reaches 3.8V would score ~60%.
    float health = (s_peakVoltage - BAT_VOLTAGE_MIN) / BAT_VOLTAGE_RANGE * 100.0f;
    return constrain(static_cast<int>(health), 0, 100);
}

int estimateRuntimeMinutes(float currentDrawMa) {
    if (currentDrawMa < 1.0f) return -1; // Not discharging / no valid reading
    int pct = getBatteryPercentage();
    float remainingMah = BAT_CAPACITY_MAH * (pct / 100.0f);
    return static_cast<int>((remainingMah / currentDrawMa) * 60.0f);
}

void displayBattery() {
    displayBattery(318, 1, TFT_BLACK);
}

void displayBattery(int x, int y, uint16_t backgroundColor) {
    int batteryLevel = getBatteryPercentage();
    uint16_t color = batteryLevel > 50 ? TFT_GREEN : batteryLevel > 20 ? TFT_YELLOW : TFT_RED;
    String label = String(batteryLevel) + "%";

    M5.Lcd.fillRect(x - 55, y - 1, 55, 10, backgroundColor);
    M5.Lcd.setTextSize(1);
    M5.Lcd.setTextColor(color, backgroundColor);
    M5.Lcd.drawRightString(label, x - 20, y, 1);
    M5.Lcd.drawRect(x - 17, y, 15, 8, color);
    M5.Lcd.fillRect(x - 2, y + 2, 2, 4, color);
    int fillWidth = batteryLevel * 11 / 100;
    if (fillWidth > 0) M5.Lcd.fillRect(x - 15, y + 2, fillWidth, 4, color);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setTextColor(TFT_WHITE);
}

} // namespace Core2Client
