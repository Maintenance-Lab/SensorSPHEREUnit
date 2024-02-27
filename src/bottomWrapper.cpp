#include "bottomWrapper.h"

namespace core2client {

#define NUM_LEDS 10
#define DATA_PIN 25

CRGB leds[NUM_LEDS];

void BottomWrapper::initialize(int brightnessPercentage) {
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);

  // short hand if statement to check
  int brightnessValue = (brightnessPercentage * 255) / 100;
  brightnessValue = (brightnessValue > 255) ? 255 : brightnessValue;
  FastLED.setBrightness(brightnessValue); // Set to a value between 0 and 255
}

void BottomWrapper::startup_lights() {
  CRGB blueLight = CRGB(0, 120, 215);

  // Set the first half of the LEDs to custom blue color
  for (int i = 0; i < NUM_LEDS / 2; ++i) {
    turn_led_on(i, blueLight);
  }
  for (int i = NUM_LEDS / 2; i < NUM_LEDS; ++i) {
    turn_led_on(i, CRGB::Red);
  }
}

void BottomWrapper::turn_led_on(int led_index, CRGB color) {
  leds[led_index] = color;
  FastLED.show();
}

void BottomWrapper::turn_all_led_on() {
  fill_solid(leds, NUM_LEDS, CRGB::Red);
  FastLED.show();
}

void BottomWrapper::turn_led_off(int led_index) {
  fill_solid(leds, led_index, CRGB::Black);
  FastLED.show();
}

void BottomWrapper::turn_all_led_off() {
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();
}

CRGB BottomWrapper::get_leds() { return leds[NUM_LEDS]; }
} // namespace core2client