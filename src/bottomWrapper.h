#pragma once
#include <FastLED.h>
#include <M5Core2.h>

namespace core2client {
class BottomWrapper {
public:
  void initialize(int brightnessPercentage);
  void startup_lights();
  void turn_led_on(int led_index, CRGB color);
  void turn_all_led_on();
  void turn_led_off(int led_index);
  void turn_all_led_off();
  CRGB get_leds();
};
} // namespace core2client