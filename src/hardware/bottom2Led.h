#pragma once
#include <Arduino.h>

namespace Core2Client {
class Bottom2Led {
  public:
    static void initialize();
    static void setColor(uint8_t red, uint8_t green, uint8_t blue);
    static void startModeSelection();
    static void update();

    // Adjusts global LED brightness without changing the current color/animation.
    // Used to dim the LEDs while the screen is asleep (kept on, not off).
    static void setBrightness(uint8_t brightness);
    static void setDimmed(bool dimmed);

  private:
    static bool s_modeSelectionActive;
};
} // namespace Core2Client
