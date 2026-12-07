#include "storage/environmentLog.h"
#include "storage/fileStorage.h"
#include "utils/logging.h"
#include <SD.h>
#include <math.h>

namespace Core2Client {
namespace {
// Rows that could not be written are kept and retried; cap the RAM they use if
// the card stays unavailable.
constexpr size_t MAX_PENDING_BYTES = 16384;

const char* SECONDS_HEADER = "time_s,temperature_C,humidity_%RH,pressure_hPa,samples,marker\r\n";
const char* MINUTES_HEADER = "time_s,temperature_C,temperature_min_C,temperature_max_C,humidity_%RH,pressure_hPa,"
                             "dew_point_C,absolute_humidity_g/m3,pressure_trend_hPa/3h,samples,marker\r\n";

// Magnus formula with Sensirion's constants (valid -45..60 °C).
float dewPointC(float temperatureC, float humidityPct) {
    constexpr float A = 17.62f, B = 243.12f;
    float gamma = logf(max(humidityPct, 0.1f) / 100.0f) + A * temperatureC / (B + temperatureC);
    return B * gamma / (A - gamma);
}

// Water vapour content of the air in g/m³.
float absoluteHumidityGm3(float temperatureC, float humidityPct) {
    float saturationHpa = 6.112f * expf(17.67f * temperatureC / (temperatureC + 243.5f));
    return saturationHpa * humidityPct * 2.1674f / (273.15f + temperatureC);
}
} // namespace

void EnvironmentLog::Window::start(int32_t newIndex) {
    index = newIndex;
    samples = 0;
    temperatureSum = humiditySum = pressureSum = 0;
    markers = "";
}

void EnvironmentLog::Window::add(float temperatureC, float humidityPct, float pressureHpa) {
    if (samples == 0) {
        temperatureMin = temperatureMax = temperatureC;
    } else {
        temperatureMin = min(temperatureMin, temperatureC);
        temperatureMax = max(temperatureMax, temperatureC);
    }
    temperatureSum += temperatureC;
    humiditySum += humidityPct;
    pressureSum += pressureHpa;
    samples++;
}

bool EnvironmentLog::begin(uint32_t sampleRateHz) {
    m_active = false;
    m_sampleRateHz = max<uint32_t>(sampleRateHz, 1);
    m_secondsPath = FileStorage::newFilename();
    if (m_secondsPath.length() == 0) return false;
    m_minutesPath = m_secondsPath;
    m_minutesPath.replace(".csv", "_min.csv");
    // newFilename() only checks dataN.csv; never append to a leftover summary.
    if (SD.exists(m_minutesPath.c_str())) SD.remove(m_minutesPath.c_str());

    m_pendingSeconds = "";
    m_pendingMinutes = "";
    m_pendingMarkers = "";
    m_secondRows = 0;
    m_writeErrors = 0;
    m_markerCount = 0;
    m_historyHead = 0;
    m_historyCount = 0;
    m_second = Window();
    m_minute = Window();

    if (!FileStorage::appendFile(m_secondsPath, SECONDS_HEADER) ||
        !FileStorage::appendFile(m_minutesPath, MINUTES_HEADER)) {
        m_writeErrors++;
        return false;
    }
    m_active = true;
    return true;
}

void EnvironmentLog::addSample(uint32_t slot, float temperatureC, float humidityPct, float pressureHpa) {
    if (!m_active) return;
    if (slot == 0) slot = 1;
    // Slots 1..rate form second 0 (labelled 1 s), and so on.
    int32_t second = static_cast<int32_t>((slot - 1) / m_sampleRateHz);
    int32_t minute = second / 60;

    if (m_second.index >= 0 && second != m_second.index) closeSecond();
    if (m_minute.index >= 0 && minute != m_minute.index) closeMinute();
    if (m_second.index < 0) m_second.start(second);
    if (m_minute.index < 0) m_minute.start(minute);

    if (m_pendingMarkers.length()) {
        m_second.markers += (m_second.markers.length() ? " " : "") + m_pendingMarkers;
        m_minute.markers += (m_minute.markers.length() ? " " : "") + m_pendingMarkers;
        m_pendingMarkers = "";
    }
    m_second.add(temperatureC, humidityPct, pressureHpa);
    m_minute.add(temperatureC, humidityPct, pressureHpa);
}

void EnvironmentLog::addMarker() {
    if (!m_active) return;
    if (m_pendingMarkers.length()) m_pendingMarkers += ' ';
    m_pendingMarkers += String(++m_markerCount);
}

bool EnvironmentLog::end() {
    if (!m_active) return true;
    if (m_pendingMarkers.length() && m_second.index >= 0) {
        // No sample followed the last MARK: keep it on the final rows.
        m_second.markers += (m_second.markers.length() ? " " : "") + m_pendingMarkers;
        m_minute.markers += (m_minute.markers.length() ? " " : "") + m_pendingMarkers;
        m_pendingMarkers = "";
    }
    closeSecond();
    closeMinute();
    // Retry anything an earlier write left behind.
    bool ok = append(m_secondsPath, m_pendingSeconds, "") && append(m_minutesPath, m_pendingMinutes, "");
    m_active = false;
    return ok;
}

void EnvironmentLog::closeSecond() {
    if (m_second.index < 0 || m_second.samples == 0) return;
    char row[96];
    snprintf(row, sizeof(row), "%ld,%.2f,%.2f,%.2f,%lu,%s\r\n", static_cast<long>(m_second.index + 1),
             m_second.temperatureSum / m_second.samples, m_second.humiditySum / m_second.samples,
             m_second.pressureSum / m_second.samples, static_cast<unsigned long>(m_second.samples),
             m_second.markers.c_str());
    append(m_secondsPath, m_pendingSeconds, row);
    m_secondRows++;
    m_second.index = -1;
}

void EnvironmentLog::closeMinute() {
    if (m_minute.index < 0 || m_minute.samples == 0) return;
    float temperature = m_minute.temperatureSum / m_minute.samples;
    float humidity = m_minute.humiditySum / m_minute.samples;
    float pressure = m_minute.pressureSum / m_minute.samples;

    m_pressureHistory[m_historyHead] = pressure;
    m_pressureMinute[m_historyHead] = m_minute.index;
    m_historyHead = (m_historyHead + 1) % TREND_WINDOW_MIN;
    if (m_historyCount < TREND_WINDOW_MIN) m_historyCount++;

    char trend[16] = "";
    float trendValue;
    if (pressureTrend(trendValue)) snprintf(trend, sizeof(trend), "%.2f", trendValue);

    char row[192];
    snprintf(row, sizeof(row), "%ld,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%s,%lu,%s\r\n",
             static_cast<long>((m_minute.index + 1) * 60), temperature, m_minute.temperatureMin,
             m_minute.temperatureMax, humidity, pressure, dewPointC(temperature, humidity),
             absoluteHumidityGm3(temperature, humidity), trend, static_cast<unsigned long>(m_minute.samples),
             m_minute.markers.c_str());
    append(m_minutesPath, m_pendingMinutes, row);
    m_minute.index = -1;
}

// Least-squares slope of the minute-mean pressures over the last 3 hours,
// expressed as hPa per 3 hours. A fit uses every minute instead of just the two
// end points, so a door slam or a gust in one minute barely moves it. Until 3
// hours have passed, the slope so far is scaled to 3 hours.
bool EnvironmentLog::pressureTrend(float& hPaPer3h) const {
    if (m_historyCount == 0) return false;
    int32_t newest = m_pressureMinute[(m_historyHead + TREND_WINDOW_MIN - 1) % TREND_WINDOW_MIN];

    double sumX = 0, sumY = 0;
    size_t n = 0;
    for (size_t i = 0; i < m_historyCount; ++i) {
        if (newest - m_pressureMinute[i] >= static_cast<int32_t>(TREND_WINDOW_MIN)) continue;
        sumX += m_pressureMinute[i];
        sumY += m_pressureHistory[i];
        n++;
    }
    if (n < TREND_MIN_POINTS) return false;

    double meanX = sumX / n, meanY = sumY / n, sxx = 0, sxy = 0;
    for (size_t i = 0; i < m_historyCount; ++i) {
        if (newest - m_pressureMinute[i] >= static_cast<int32_t>(TREND_WINDOW_MIN)) continue;
        double dx = m_pressureMinute[i] - meanX;
        sxx += dx * dx;
        sxy += dx * (m_pressureHistory[i] - meanY);
    }
    if (sxx <= 0) return false;
    hPaPer3h = static_cast<float>(sxy / sxx * TREND_WINDOW_MIN);
    return true;
}

bool EnvironmentLog::append(const String& path, String& pending, const String& rows) {
    pending += rows;
    if (pending.length() == 0) return true;
    if (FileStorage::appendFile(path, pending)) {
        pending = "";
        return true;
    }
    m_writeErrors++;
    if (pending.length() > MAX_PENDING_BYTES) {
        LOGLN("EnvironmentLog: SD unavailable, dropping unsaved rows");
        pending = "";
    }
    return false;
}
} // namespace Core2Client
