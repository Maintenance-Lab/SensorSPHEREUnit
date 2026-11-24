#pragma once
#include "utils/periodicExecutor.h"
#include <Arduino.h>
#include <functional>

namespace Core2Client {
class State;
class Interface {
  public:
    void initialize();
    void loop(State* currentState);
    void drawHeader(uint16_t accentColor, const char* mode = nullptr);
    void drawFooter();

    // Draws an immediate full-screen "loading" overlay. Used during slow state
    // transitions (WiFi connect, sensor discovery) to give instant visual
    // feedback so users don't think the tap was ignored.
    void drawLoadingScreen(uint16_t accentColor, const char* message);

    void redraw() { m_redraw = true; }

    // Register a callback that is invoked when the user taps the info icon in
    // the header. Called from loop() so it runs in the main context.
    void setInfoCallback(std::function<void()> cb) { m_infoCallback = cb; }

  private:
    bool m_redraw = true;
    bool m_batteryRedraw = false;
    bool m_infoPending = false;
    PeriodicExecutor m_batteryRefresh = PeriodicExecutor(30000, [this] { m_batteryRedraw = true; });
    std::function<void()> m_infoCallback;
};
} // namespace Core2Client
