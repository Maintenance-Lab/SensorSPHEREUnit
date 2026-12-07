#pragma once
#include <Arduino.h>

namespace Core2Client {

// Field logging for the ENV III unit. Temperature and humidity respond over
// seconds, so instead of one row per sample the raw samples are averaged:
//
//  - dataN.csv      one row per second: mean temperature, humidity, pressure
//  - dataN_min.csv  one row per minute: mean/min/max temperature, mean humidity
//                   and pressure, dew point and absolute humidity (from the
//                   minute means) and the 3-hour pressure trend
//
// Windows are counted on the sampling grid from START, and each row is labelled
// with the end of its window: time_s = 1, 2, 3 ... and 60, 120, 180 ...
// The samples column shows how many readings went into a row, so a partial
// window (at STOP, or after a failed read) is visible.
class EnvironmentLog {
  public:
    // Creates both files and writes their headers.
    bool begin(uint32_t sampleRateHz);
    // slot: 1-based index of the sample on the sampling grid (1 = first sample after START).
    void addSample(uint32_t slot, float temperatureC, float humidityPct, float pressureHpa);
    // The marker number goes into the row of the window the next sample falls in.
    void addMarker();
    // Writes the last (possibly partial) second and minute rows.
    bool end();

    bool isActive() const { return m_active; }
    const String& getFileName() const { return m_secondsPath; }
    uint32_t getRowCount() const { return m_secondRows; }
    uint32_t getWriteErrorCount() const { return m_writeErrors; }

  private:
    struct Window {
        int32_t index = -1; // -1 = no samples yet
        uint32_t samples = 0;
        double temperatureSum = 0, humiditySum = 0, pressureSum = 0;
        float temperatureMin = 0, temperatureMax = 0;
        String markers;

        void start(int32_t newIndex);
        void add(float temperatureC, float humidityPct, float pressureHpa);
    };

    static constexpr size_t TREND_WINDOW_MIN = 180; // 3 hours
    static constexpr size_t TREND_MIN_POINTS = 30;  // trend left empty for the first 30 minutes

    void closeSecond();
    void closeMinute();
    bool pressureTrend(float& hPaPer3h) const;
    bool append(const String& path, String& pending, const String& rows);

    bool m_active = false;
    uint32_t m_sampleRateHz = 1;
    String m_secondsPath;
    String m_minutesPath;
    String m_pendingSeconds; // rows not yet on the card (retried on the next write)
    String m_pendingMinutes;
    uint32_t m_secondRows = 0;
    uint32_t m_writeErrors = 0;
    uint32_t m_markerCount = 0;
    String m_pendingMarkers;

    Window m_second;
    Window m_minute;

    // Minute-mean pressures for the trend (ring buffer of the last 3 hours).
    float m_pressureHistory[TREND_WINDOW_MIN] = {0};
    int32_t m_pressureMinute[TREND_WINDOW_MIN] = {0};
    size_t m_historyHead = 0;
    size_t m_historyCount = 0;
};
} // namespace Core2Client
