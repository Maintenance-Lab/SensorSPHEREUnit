#pragma once
#include "state.h"
#include "storage/environmentLog.h"

namespace Core2Client {
class FieldLoggingState : public State {
  public:
    void enter(Context& ctx) override;
    void loop(Context& ctx) override;
    void exit(Context& ctx) override;
    void draw(Interface& interface) override;
    bool isFullScreen() const override { return true; }
    DEFINE_STATE_NAME(FieldLoggingState);

  private:
    enum class Phase { READY, RECORDING, COMPLETE, ERROR };
    Phase m_phase = Phase::READY;
    size_t m_rateIndex = 2;
    uint32_t m_lastSample = 0;
    uint32_t m_startedAt = 0;
    uint32_t m_finishedElapsed = 0;
    uint32_t m_finishedRecords = 0;
    String m_finishedFile;
    size_t m_sensorIndex = 0;
    uint32_t m_lastDisplayUpdate = 0;
    uint32_t m_lastFullRefresh = 0;

    // ENV III sessions are averaged into 1 s / 1 min tables instead of one row per sample.
    EnvironmentLog m_envLog;
    bool m_usingEnvLog = false;

    const String& sessionFileName() const;
    uint32_t sessionRecordCount() const;
    void drawReadySensor();
    void drawReadyRate();
    void selectNextRate();
    void constrainRateToSensor();
};
} // namespace Core2Client
