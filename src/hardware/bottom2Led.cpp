#include "hardware/bottom2Led.h"
#include <FastLED.h>

namespace Core2Client {
namespace {
constexpr uint8_t LED_PIN = 25;
constexpr uint8_t LED_COUNT = 10;
constexpr uint8_t LED_BRIGHTNESS = 32;
constexpr uint8_t LED_BRIGHTNESS_DIM = 4;
constexpr uint32_t ANIMATION_INTERVAL_MS = 35;

CRGB leds[LED_COUNT];
uint32_t lastAnimationUpdate = 0;
uint8_t animationOffset = 0;

const CRGB MODE_COLORS[] = {
    CRGB(0, 72, 255),
    CRGB(156, 0, 255),
    CRGB(0, 220, 72),
};

CRGB selectionColor(uint8_t position) {
    uint16_t scaledPosition = static_cast<uint16_t>(position) * 3;
    uint8_t segment = scaledPosition >> 8;
    uint8_t blendAmount = scaledPosition & 0xff;
    return blend(MODE_COLORS[segment], MODE_COLORS[(segment + 1) % 3], blendAmount);
}
} // namespace

bool Bottom2Led::s_modeSelectionActive = false;

void Bottom2Led::initialize() {
    FastLED.addLeds<NEOPIXEL, LED_PIN>(leds, LED_COUNT);
    FastLED.setBrightness(LED_BRIGHTNESS);
    FastLED.clear(true);
}

void Bottom2Led::setColor(uint8_t red, uint8_t green, uint8_t blue) {
    s_modeSelectionActive = false;
    fill_solid(leds, LED_COUNT, CRGB(red, green, blue));
    FastLED.show();
}

void Bottom2Led::startModeSelection() {
    s_modeSelectionActive = true;
    lastAnimationUpdate = 0;
    animationOffset = 0;
    update();
}

void Bottom2Led::update() {
    if (!s_modeSelectionActive) return;

    uint32_t now = millis();
    if (lastAnimationUpdate != 0 && now - lastAnimationUpdate < ANIMATION_INTERVAL_MS) return;
    lastAnimationUpdate = now;

    for (uint8_t i = 0; i < LED_COUNT; ++i) {
        leds[i] = selectionColor(animationOffset + i * (255 / LED_COUNT));
    }
    FastLED.show();
    animationOffset += 2;
}

void Bottom2Led::setBrightness(uint8_t brightness) {
    FastLED.setBrightness(brightness);
    FastLED.show();
}

void Bottom2Led::setDimmed(bool dimmed) {
    setBrightness(dimmed ? LED_BRIGHTNESS_DIM : LED_BRIGHTNESS);
}
} // namespace Core2Client
