#pragma once

#include "storage/dataStorage.h"
#include "unit.h"
#include <M5Core2.h>
#include <driver/i2s.h>
#include <math.h>

namespace Core2Client {

class Microphone : public Unit {
  public:
    enum MeasurementIndex { SOUND_LEVEL = 0, PEAK_LEVEL = 1 };

    const String getManufacturer() const override { return "M5Stack"; }
    const String getModel() const override { return "Microphone"; }

    void gatherData() override {
        LiveMeasurement live;
        if (!readLiveMeasurement(live)) return;

        JsonObject measurement = DataStorage::getNewMeasurementObject();
        measurement["sensorType"] = getModel();
        JsonObject values = measurement.createNestedObject("measurements");
        values["t"] = live.timestamp;
        if (m_configuration[SOUND_LEVEL].isActive) values["dB"] = live.values[SOUND_LEVEL];
        if (m_configuration[PEAK_LEVEL].isActive) values["peakDb"] = live.values[PEAK_LEVEL];
    }

    bool readLiveMeasurement(LiveMeasurement& measurement) override {
        if (!m_initialized && !initializeMicrophone()) return false;

        // 1024 samples provide a stable 23 ms measurement window at 44.1 kHz.
        int16_t samples[1024];
        size_t bytesRead = 0;
        esp_err_t result = i2s_read(Speak_I2S_NUMBER, samples, sizeof(samples), &bytesRead, pdMS_TO_TICKS(40));
        size_t sampleCount = bytesRead / sizeof(samples[0]);
        if (result != ESP_OK || sampleCount == 0) return false;

        int64_t sum = 0;
        for (size_t i = 0; i < sampleCount; ++i) sum += samples[i];
        float mean = static_cast<float>(sum) / sampleCount;

        float sumSquares = 0.0f;
        float peak = 0.0f;
        for (size_t i = 0; i < sampleCount; ++i) {
            float centered = samples[i] - mean;
            sumSquares += centered * centered;
            peak = max(peak, fabsf(centered));
        }

        measurement = LiveMeasurement();
        measurement.sensorType = getModel();
        measurement.timestamp = millis();
        float rmsFullScale = sqrtf(sumSquares / sampleCount) / 32768.0f;
        float peakFullScale = peak / 32768.0f;

        // SPM1423 nominal sensitivity is about -26 dBFS at 94 dB SPL.
        constexpr float DB_SPL_OFFSET = 120.0f;
        float soundLevel = 20.0f * log10f(max(rmsFullScale, 0.000001f)) + DB_SPL_OFFSET;
        float peakLevel = 20.0f * log10f(max(peakFullScale, 0.000001f)) + DB_SPL_OFFSET;
        measurement.values[SOUND_LEVEL] = constrain(soundLevel, 0.0f, 120.0f);
        measurement.values[PEAK_LEVEL] = constrain(peakLevel, 0.0f, 120.0f);
        measurement.valueCount = 2;
        measurement.valid = true;
        return true;
    }

    bool testSensorConnection() override { return initializeMicrophone(); }
    uint32_t getMaxSampleRateHz() const override { return 20; }

    const std::vector<Property>& getProperties() const override {
        static const std::vector<Property> properties = {
            {"sound_level", "dB", "dB SPL", "estimated", 0.0f, 120.0f},
            {"peak_sound_level", "peakDb", "dB SPL", "estimated", 0.0f, 120.0f}};
        return properties;
    }

  private:
    bool initializeMicrophone() {
        if (m_initialized) return true;
        m_initialized = M5.Spk.InitI2SSpeakOrMic(MODE_MIC);
        return m_initialized;
    }

    bool m_initialized = false;
};

} // namespace Core2Client
