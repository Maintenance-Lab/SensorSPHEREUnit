#pragma once

namespace Core2Client {
class TimeoutGuard {
  public:
    explicit TimeoutGuard(uint32_t timeoutMillis) : m_timeoutMillis(timeoutMillis), m_startTime(0) {}

    void start() { m_startTime = millis(); }
    void reset() { start(); }

    bool hasTimedOut() const { return (millis() - m_startTime) >= m_timeoutMillis; }

  private:
    uint32_t m_timeoutMillis;
    unsigned long m_startTime;
};
} // namespace Core2Client