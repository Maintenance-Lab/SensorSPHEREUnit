#pragma once
#include <Arduino.h>

namespace Core2Client {

// Manages display/LED power to extend battery life.
//
// After a period of no touch activity the LCD backlight rail is switched off
// and the bottom LEDs are dimmed (kept on, not off). Any touch wakes the
// display again. The wake touch is swallowed so it does not also trigger a
// button/menu action. Background work (such as Field-mode SD logging) keeps
// running regardless of screen state.
class PowerManager {
  public:
    static void initialize(uint8_t activeBrightness);

    // Call once per main loop, BEFORE the active state processes input.
    // Returns true if this cycle's touch was consumed as a wake event and the
    // state should skip its input handling for this cycle.
    static bool update();

    // Registers user activity to reset the inactivity timer (e.g. on a tap that
    // was handled by a state). Keeps the screen awake while in use.
    static void notifyActivity();

    static bool isScreenOn() { return s_screenOn; }

    // While set, a screen timeout does not lower the CPU clock to 80 MHz
    // (Field logging of sensors that need full speed).
    static void setHoldFullSpeed(bool hold) { s_holdFullSpeed = hold; }

  private:
    static bool s_holdFullSpeed;
    static void sleepScreen();
    static void wakeScreen();
    static void updateFade();

    static uint32_t s_lastActivity;
    static bool s_screenOn;
    static uint8_t s_activeBrightness;
    static bool s_initialized;
    static bool s_fadingOut;
    static uint32_t s_fadeStartTime;
};

} // namespace Core2Client
