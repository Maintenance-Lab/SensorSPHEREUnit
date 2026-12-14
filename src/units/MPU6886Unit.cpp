#include "MPU6886Unit.h"
#include "storage/dataStorage.h"
#include "utils/logging.h"
#include <ArduinoJson.h>
#include <esp_timer.h>

namespace Core2Client {
namespace {
constexpr uint8_t ADDR = I2C_MPU6886_DEFAULT_ADDRESS;
constexpr uint8_t REG_SMPLRT_DIV = 0x19;
constexpr uint8_t REG_CONFIG = 0x1A;
constexpr uint8_t REG_FIFO_EN = 0x23;
constexpr uint8_t REG_ACCEL_XOUT_H = 0x3B;
constexpr uint8_t REG_USER_CTRL = 0x6A;
constexpr uint8_t REG_FIFO_COUNTH = 0x72;
constexpr uint8_t REG_FIFO_R_W = 0x74;

constexpr uint8_t CONFIG_DLPF = 0x01;          // same filter as the library's begin()
constexpr uint8_t CONFIG_FIFO_STOP_WHEN_FULL = 0x40; // keeps the 14-byte frames aligned
constexpr uint8_t FIFO_EN_ACCEL_GYRO = 0x18;   // accel + gyro (+ temperature): 14 bytes per sample
constexpr uint8_t USER_CTRL_FIFO_EN = 0x40;
constexpr uint8_t USER_CTRL_FIFO_RST = 0x04;
constexpr uint8_t LIBRARY_SMPLRT_DIV = 0x05;   // 166.7 Hz, as set by I2C_MPU6886::begin()

constexpr size_t FIFO_FULL_BYTES = 504;  // 36 whole samples of the 512-byte FIFO
constexpr size_t MAX_READ_BYTES = 126;   // 9 samples; the ESP32 Wire buffer holds 128 bytes

int16_t toInt16(uint8_t high, uint8_t low) { return static_cast<int16_t>((static_cast<uint16_t>(high) << 8) | low); }
} // namespace

const std::vector<Property>& MPU6886Unit::getProperties() const {
    static const std::vector<Property> properties = {
        {"acceleration_x", "aX", "g", "±1%", -16.0f, 16.0f},
        {"acceleration_y", "aY", "g", "±1%", -16.0f, 16.0f},
        {"acceleration_z", "aZ", "g", "±1%", -16.0f, 16.0f},
        {"gyroscope_x", "gX", "dps", "±1%", -2000.0f, 2000.0f},
        {"gyroscope_y", "gY", "dps", "±1%", -2000.0f, 2000.0f},
        {"gyroscope_z", "gZ", "dps", "±1%", -2000.0f, 2000.0f},
        {"temperature", "temp", "°C", "±2.5%", -40.0f, 85.0f}};
    return properties;
}

bool MPU6886Unit::testSensorConnection() {
    bool connected = m_imu.begin() != -1; // resets the chip: FIFO off, 166.7 Hz
    m_fifoActive = false;
    if (connected) m_bus.setClock(400000);
    return connected;
}

// Register/FIFO layout: accel X,Y,Z, temperature, gyro X,Y,Z (big-endian int16).
void MPU6886Unit::decode(const uint8_t* data, LiveMeasurement& measurement) {
    measurement.valueCount = 7;
    measurement.values[ACC_X] = toInt16(data[0], data[1]) * (8.0f / 32768.0f);
    measurement.values[ACC_Y] = toInt16(data[2], data[3]) * (8.0f / 32768.0f);
    measurement.values[ACC_Z] = toInt16(data[4], data[5]) * (8.0f / 32768.0f);
    measurement.values[TEMP] = 25.0f + toInt16(data[6], data[7]) / 326.8f;
    measurement.values[GYRO_X] = toInt16(data[8], data[9]) * (2000.0f / 32768.0f);
    measurement.values[GYRO_Y] = toInt16(data[10], data[11]) * (2000.0f / 32768.0f);
    measurement.values[GYRO_Z] = toInt16(data[12], data[13]) * (2000.0f / 32768.0f);
    measurement.valid = true;
}

bool MPU6886Unit::readLiveMeasurement(LiveMeasurement& measurement) {
    measurement = LiveMeasurement();
    measurement.sensorType = getModel();
    uint8_t data[FRAME_BYTES];
    if (!readRegisters(REG_ACCEL_XOUT_H, data, sizeof(data))) return false;
    decode(data, measurement);
    measurement.timestamp = millis();
    return true;
}

void MPU6886Unit::writeRecord(const LiveMeasurement& live) {
    JsonObject measurement = DataStorage::getNewMeasurementObject();
    measurement["sensorType"] = getModel();
    JsonObject ms = measurement["measurements"].to<JsonObject>();
    ms["t"] = live.timestamp;
    if (m_configuration[ACC_X].isActive) ms["aX"] = live.values[ACC_X];
    if (m_configuration[ACC_Y].isActive) ms["aY"] = live.values[ACC_Y];
    if (m_configuration[ACC_Z].isActive) ms["aZ"] = live.values[ACC_Z];
    if (m_configuration[GYRO_X].isActive) ms["gX"] = live.values[GYRO_X];
    if (m_configuration[GYRO_Y].isActive) ms["gY"] = live.values[GYRO_Y];
    if (m_configuration[GYRO_Z].isActive) ms["gZ"] = live.values[GYRO_Z];
    if (m_configuration[TEMP].isActive) ms["tmp"] = live.values[TEMP];
}

void MPU6886Unit::gatherData() {
    if (!m_fifoActive) {
        LiveMeasurement live;
        if (readLiveMeasurement(live)) writeRecord(live);
        return;
    }
    if (m_fifoNeedsReset) {
        // First call of the session: drop what was buffered before sampling started.
        resetFifo();
        m_fifoNeedsReset = false;
        return;
    }
    drainFifo();
}

void MPU6886Unit::drainFifo() {
    int64_t nowUs = esp_timer_get_time();
    uint16_t count;
    if (!readFifoCount(count)) return;
    size_t samples = count / FRAME_BYTES;
    if (samples == 0) return;
    bool full = count >= FIFO_FULL_BYTES; // the chip stopped storing: samples were dropped

    // A full FIFO stopped storing, so its newest sample may be old: only use it
    // for the clock if there is nothing else yet.
    if (!full || !m_timingStarted) observeClock(nowUs, m_sampleIndex + samples - 1);

    uint8_t buffer[MAX_READ_BYTES];
    size_t remaining = samples * FRAME_BYTES;
    while (remaining > 0) {
        size_t chunk = remaining < MAX_READ_BYTES ? remaining : MAX_READ_BYTES;
        if (!readFifo(buffer, chunk)) {
            m_fifoNeedsReset = true; // alignment unknown after a failed read: start clean
            return;
        }
        for (size_t offset = 0; offset < chunk; offset += FRAME_BYTES) {
            LiveMeasurement live;
            live.sensorType = getModel();
            decode(buffer + offset, live);
            live.timestamp = static_cast<uint32_t>(sampleTimeUs(m_sampleIndex) / 1000); // same base as millis()
            writeRecord(live);
            m_sampleIndex++;
        }
        remaining -= chunk;
    }

    if (full) {
        // Count the samples taken while the FIFO was full, then restart it.
        int64_t lastStoredUs = sampleTimeUs(m_sampleIndex - 1);
        resetFifo();
        int64_t elapsed = esp_timer_get_time() - lastStoredUs;
        uint32_t lost = elapsed > 0 ? static_cast<uint32_t>(elapsed / m_slopeUs) : 0;
        m_lostSamples += lost;
        m_sampleIndex += lost;
        LOG("MPU6886: FIFO overflow, lost samples: ");
        LOGLN(lost);
    }
}

void MPU6886Unit::observeClock(int64_t nowUs, uint32_t newestIndex) {
    if (!m_timingStarted) {
        m_timingStarted = true;
        m_firstDrainUs = nowUs;
        m_fitCount = 0;
        m_sumX = m_sumY = m_sumXX = m_sumXY = 0;
        m_offsetUs = 0;
    }
    double x = newestIndex;
    double y = static_cast<double>(nowUs - m_firstDrainUs);
    m_fitCount++;
    m_sumX += x;
    m_sumY += y;
    m_sumXX += x * x;
    m_sumXY += x * y;

    double nominal = static_cast<double>(m_periodUs);
    double n = m_fitCount;
    double denominator = n * m_sumXX - m_sumX * m_sumX;
    m_slopeUs = nominal;
    if (m_fitCount >= 20 && denominator > 0) {
        double slope = (n * m_sumXY - m_sumX * m_sumY) / denominator;
        m_slopeUs = constrain(slope, nominal * 0.97, nominal * 1.03); // chip clock tolerance
    }
    // At a drain the newest sample is on average half a period old.
    m_interceptUs = (m_sumY - m_slopeUs * m_sumX) / n - m_slopeUs / 2;

    // Hard limit: the newest stored sample is 0..1 period old at nowUs.
    double predicted = static_cast<double>(sampleTimeUs(newestIndex));
    double now = static_cast<double>(nowUs);
    if (predicted > now) m_offsetUs -= predicted - now;
    else if (predicted < now - m_slopeUs) m_offsetUs += (now - m_slopeUs) - predicted;
}

int64_t MPU6886Unit::sampleTimeUs(uint32_t index) const {
    return m_firstDrainUs + static_cast<int64_t>(m_interceptUs + m_slopeUs * index + m_offsetUs);
}

void MPU6886Unit::setSamplingRate(uint32_t callRateHz) {
    stopFifo();
    m_fifoActive = m_fifoNeedsReset = m_timingStarted = false;
    m_sampleIndex = 0;
    m_lostSamples = 0;
    if (callRateHz == 0) {
        writeRegister(REG_SMPLRT_DIV, LIBRARY_SMPLRT_DIV);
        return;
    }

    // The chip samples at 1 kHz / (1 + SMPLRT_DIV); the divider is 8 bits, so the
    // FIFO covers 4-1000 Hz with an exact period for 5, 10, 20, 50 and 100 Hz.
    uint32_t divider = (1000 + callRateHz / 2) / callRateHz;
    if (divider >= 1 && divider <= 256) {
        writeRegister(REG_SMPLRT_DIV, static_cast<uint8_t>(divider - 1));
        m_periodUs = static_cast<int64_t>(divider) * 1000;
        writeRegister(REG_CONFIG, CONFIG_DLPF | CONFIG_FIFO_STOP_WHEN_FULL);
        writeRegister(REG_FIFO_EN, FIFO_EN_ACCEL_GYRO);
        if (fifoSelfTest()) {
            m_fifoActive = true;
            m_fifoNeedsReset = true;
            LOG("MPU6886: FIFO sampling at ");
            LOG(1000 / divider);
            LOGLN(" Hz");
            return;
        }
        LOGLN("MPU6886: FIFO self-test failed, using register polling");
        stopFifo();
    }
    // Poll mode: run the chip at 1 kHz so each register read is at most 1 ms old.
    writeRegister(REG_SMPLRT_DIV, 0x00);
}

// Checks the FIFO frame layout on this chip: the newest FIFO sample must equal
// the data registers byte for byte (both hold the same latest sample).
bool MPU6886Unit::fifoSelfTest() {
    uint32_t waitMs = static_cast<uint32_t>(m_periodUs / 1000) * 2 + 2;
    for (int attempt = 0; attempt < 3; ++attempt) {
        resetFifo();
        delay(waitMs);
        uint16_t before, after;
        uint8_t registers[FRAME_BYTES];
        if (!readFifoCount(before) || before < FRAME_BYTES || before % FRAME_BYTES != 0) continue;
        if (!readRegisters(REG_ACCEL_XOUT_H, registers, sizeof(registers))) continue;
        if (!readFifoCount(after) || after != before) continue; // a new sample arrived meanwhile

        uint8_t buffer[MAX_READ_BYTES];
        uint8_t newest[FRAME_BYTES];
        size_t remaining = before;
        bool ok = true;
        while (remaining > 0 && ok) {
            size_t chunk = remaining < MAX_READ_BYTES ? remaining : MAX_READ_BYTES;
            ok = readFifo(buffer, chunk);
            if (ok) memcpy(newest, buffer + chunk - FRAME_BYTES, FRAME_BYTES);
            remaining -= chunk;
        }
        if (ok && memcmp(newest, registers, FRAME_BYTES) == 0) {
            resetFifo();
            return true;
        }
    }
    return false;
}

void MPU6886Unit::resetFifo() {
    writeRegister(REG_USER_CTRL, USER_CTRL_FIFO_RST); // reset only works with the FIFO disabled
    writeRegister(REG_USER_CTRL, USER_CTRL_FIFO_EN);
}

void MPU6886Unit::stopFifo() {
    writeRegister(REG_FIFO_EN, 0x00);
    writeRegister(REG_USER_CTRL, 0x00);
    writeRegister(REG_CONFIG, CONFIG_DLPF);
}

bool MPU6886Unit::writeRegister(uint8_t reg, uint8_t value) {
    m_bus.beginTransmission(ADDR);
    m_bus.write(reg);
    m_bus.write(value);
    return m_bus.endTransmission() == 0;
}

bool MPU6886Unit::readRegisters(uint8_t start, uint8_t* data, size_t length) {
    m_bus.beginTransmission(ADDR);
    m_bus.write(start);
    if (m_bus.endTransmission(false) != 0) return false;
    if (m_bus.requestFrom(ADDR, static_cast<uint8_t>(length)) != length) return false;
    for (size_t i = 0; i < length; ++i) data[i] = m_bus.read();
    return true;
}

bool MPU6886Unit::readFifoCount(uint16_t& count) {
    uint8_t data[2];
    if (!readRegisters(REG_FIFO_COUNTH, data, sizeof(data))) return false;
    count = (static_cast<uint16_t>(data[0] & 0x1F) << 8) | data[1];
    return true;
}

// Reading FIFO_R_W repeatedly streams consecutive FIFO bytes.
bool MPU6886Unit::readFifo(uint8_t* data, size_t length) { return readRegisters(REG_FIFO_R_W, data, length); }
} // namespace Core2Client
