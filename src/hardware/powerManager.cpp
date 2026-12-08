#include "hardware/powerManager.h"
#include "hardware/bottom2Led.h"
#include "utils/logging.h"
#include <M5Core2.h>
#include <esp32-hal-cpu.h>
#include <WiFi.h>

namespace Core2Client {
namespace {
constexpr uint32_t SCREEN_TIMEOUT_MS = 30000;
constexpr uint32_t FADE_DURATION_MS = 1000;  // 1 second fade-out
constexpr uint32_t FADE_STEP_INTERVAL_MS = 50;  // Update brightness every 50ms
constexpr uint8_t FADE_STEPS = FADE_DURATION_MS / FADE_STEP_INTERVAL_MS;
}

uint32_t PowerManager::s_lastActivity = 0;
bool PowerManager::s_screenOn = true;
uint8_t PowerManager::s_activeBrightness = 84;
bool PowerManager::s_initialized = false;
bool PowerManager::s_fadingOut = false;
uint32_t PowerManager::s_fadeStartTime = 0;

void PowerManager::initialize(uint8_t activeBrightness) {
    s_activeBrightness = activeBrightness;
    s_screenOn = true;
    s_fadingOut = false;
    s_fadeStartTime = 0;
    s_lastActivity = millis();
    s_initialized = true;
}

void PowerManager::notifyActivity() {
    s_lastActivity = millis();
    s_fadingOut = false;
    s_fadeStartTime = 0;
    if (!s_screenOn) wakeScreen();
}

bool PowerManager::update() {
    if (!s_initialized) return false;

    uint32_t now = millis();
    bool touched = M5.Touch.ispressed();

    if (touched) {
        bool wasAsleep = !s_screenOn;
        s_lastActivity = now;
        s_fadingOut = false;
        s_fadeStartTime = 0;
        if (wasAsleep) {
            wakeScreen();
            // Swallow this touch so the active state does not act on the wake tap.
            M5.Buttons.event = Event();
            return true;
        }
        return false;
    }

    // Check if we should start fading
    if (s_screenOn && !s_fadingOut && (now - s_lastActivity) >= SCREEN_TIMEOUT_MS) {
        s_fadingOut = true;
        s_fadeStartTime = now;
    }

    // Update fade animation
    if (s_fadingOut) {
        updateFade();
    }

    return false;
}

void PowerManager::updateFade() {
    uint32_t now = millis();
    uint32_t elapsedMs = now - s_fadeStartTime;

    if (elapsedMs >= FADE_DURATION_MS) {
        // Fade complete, turn off screen
        sleepScreen();
        s_fadingOut = false;
        return;
    }

    // Calculate current brightness level (linear fade from active to 0)
    uint8_t brightness = static_cast<uint8_t>(
        static_cast<uint32_t>(s_activeBrightness) * (FADE_DURATION_MS - elapsedMs) / FADE_DURATION_MS
    );

    M5.Lcd.setBrightness(brightness);

    // Fade LEDs proportionally
    uint8_t ledBrightness = static_cast<uint8_t>(
        static_cast<uint32_t>(32) * (FADE_DURATION_MS - elapsedMs) / FADE_DURATION_MS
    );
    Bottom2Led::setBrightness(ledBrightness);
}

void PowerManager::sleepScreen() {
    if (!s_screenOn) return;
    s_screenOn = false;
    s_fadingOut = false;
    LOGLN("[Power] Screen timeout, backlight off");
    M5.Axp.SetDCDC3(false); // Cut the LCD backlight/panel rail (largest display drain)
    Bottom2Led::setDimmed(true);
    // Reduce CPU clock to 80 MHz while screen is off, but only with the radio off:
    // changing the CPU frequency while WiFi runs drops the setup-portal access
    // point and can break the MQTT connection.
    if (WiFi.getMode() == WIFI_OFF) setCpuFrequencyMhz(80);
}

void PowerManager::wakeScreen() {
    if (s_screenOn) return;
    s_screenOn = true;
    if (getCpuFrequencyMhz() != 240) setCpuFrequencyMhz(240); // Restore full CPU clock for smooth UI response
    LOGLN("[Power] Wake, backlight on");
    M5.Axp.SetDCDC3(true);
    M5.Lcd.setBrightness(s_activeBrightness);
    Bottom2Led::setDimmed(false);
}

} // namespace Core2Client
