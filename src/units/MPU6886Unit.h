#pragma once

#include "unit.h"
#include <I2C_MPU6886.h>
#include <Wire.h>

namespace Core2Client {

// TDK InvenSense MPU6886 6-axis IMU, shared by the Core2's internal chip
// (IMU_int, Wire1) and an M5Stack IMU unit on Port A (IMU_ext, Wire).
//
// Sampling (setSamplingRate > 0):
//  - FIFO mode (4-100 Hz): the chip samples at exactly the requested rate on its
//    own clock and stores up to 36 samples (14 bytes each: accel, temp, gyro) in
//    its 512-byte FIFO. gatherData() drains every stored sample, so a late call
//    (screen repaint, SD sync) loses nothing, and timestamps are evenly spaced
//    from the sample count instead of the moment of the read.
//  - Poll mode (rates the FIFO cannot do, or if its self-test fails): one
//    register read per call with the chip at 1 kHz, so the value is <= 1 ms old.
class MPU6886Unit : public Unit {
  public:
    enum MeasurementIndex { ACC_X = 0, ACC_Y = 1, ACC_Z = 2, GYRO_X = 3, GYRO_Y = 4, GYRO_Z = 5, TEMP = 6 };

    explicit MPU6886Unit(TwoWire& bus) : m_bus(bus), m_imu(I2C_MPU6886_DEFAULT_ADDRESS, bus) {}

    const String getManufacturer() const override { return "M5Stack"; }

    void gatherData() override;
    bool readLiveMeasurement(LiveMeasurement& measurement) override;
    bool testSensorConnection() override;
    uint32_t getMaxSampleRateHz() const override { return 100; }
    void setSamplingRate(uint32_t callRateHz) override;
    bool isBufferedSampling() const override { return m_fifoActive; }
    uint32_t getLostSamples() const override { return m_lostSamples; }

    const std::vector<Property>& getProperties() const override;

  private:
    static constexpr size_t FRAME_BYTES = 14;

    static void decode(const uint8_t* data, LiveMeasurement& measurement);
    void writeRecord(const LiveMeasurement& live);
    void drainFifo();

    bool writeRegister(uint8_t reg, uint8_t value);
    bool readRegisters(uint8_t start, uint8_t* data, size_t length);
    bool readFifoCount(uint16_t& count);
    bool readFifo(uint8_t* data, size_t length);
    void resetFifo();
    void stopFifo();
    bool fifoSelfTest();

    TwoWire& m_bus;
    I2C_MPU6886 m_imu;

    bool m_fifoActive = false;
    bool m_fifoNeedsReset = false; // discard samples taken before the first gatherData()
    // Sample clock: sample n was taken at m_firstDrainUs + intercept + slope * n
    // + offset (esp_timer us). The slope (the chip's real sample period) comes from
    // a least-squares fit of drain time against the newest sample index, so a chip
    // clock that runs a little fast or slow does not make timestamps drift.
    void observeClock(int64_t nowUs, uint32_t newestIndex);
    int64_t sampleTimeUs(uint32_t index) const;

    bool m_timingStarted = false;
    int64_t m_periodUs = 0;        // nominal sample period
    int64_t m_firstDrainUs = 0;
    uint32_t m_fitCount = 0;
    double m_sumX = 0, m_sumY = 0, m_sumXX = 0, m_sumXY = 0;
    double m_slopeUs = 0, m_interceptUs = 0, m_offsetUs = 0;
    uint32_t m_sampleIndex = 0;    // index of the next sample to read from the FIFO
    uint32_t m_lostSamples = 0;
};
} // namespace Core2Client
