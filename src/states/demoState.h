#pragma once
#include "state.h"
#include "units/unit.h"

namespace Core2Client {
class DemoState : public State {
  public:
    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    bool isFullScreen() const override { return true; }
    DEFINE_STATE_NAME(DemoState);

  private:
    enum class View { VALUES, GRAPH, ORIENTATION };
    static constexpr size_t HISTORY_SIZE = 100;

    LiveMeasurement m_measurement;
    float m_history[HISTORY_SIZE][3] = {{0}};
    size_t m_sensorIndex = 0;
    size_t m_historyIndex = 0;
    size_t m_historyCount = 0;
    uint32_t m_lastSample = 0;
    bool m_paused = false;
    bool m_layoutDrawn = false;
    View m_view = View::VALUES;

    void resetHistory();
    void addHistorySample();

    // True if the currently selected sensor supports the 3D tilt view
    // (i.e. it is an accelerometer / IMU). Used to hide the tab for
    // sensors like the microphone or ultrasonic range finder.
    bool selectedSensorSupportsTilt() const;

    // Clamp m_view to a view that is valid for the current sensor.
    void constrainViewToSensor();
};
} // namespace Core2Client
