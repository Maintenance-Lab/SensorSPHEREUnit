#include "ENV3.h"
#include "storage/dataStorage.h"
#include "utils/constants.h"
#include <ArduinoJson.h>
#include <Wire.h>

namespace Core2Client {
namespace {
constexpr uint8_t SHT30_ADDR = 0x44;
// Datasheet: https://sensirion.com/media/documents/213E6A3B/63A5A569/Datasheet_SHT3x_DIS.pdf
// Single shot, high repeatability, clock stretching disabled. Max conversion time is 15.5 ms.
constexpr uint8_t SHT30_SINGLE_SHOT_HIGH[] = {0x24, 0x00};
constexpr uint32_t SHT30_CONVERSION_MS = 16;
// Stops periodic mode, in case a previous firmware left it running.
constexpr uint8_t SHT30_BREAK[] = {0x30, 0x93};

uint8_t sht30Crc(const uint8_t* data) {
    uint8_t crc = 0xFF;
    for (int i = 0; i < 2; ++i) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; ++bit) crc = (crc & 0x80) ? (crc << 1) ^ 0x31 : crc << 1;
    }
    return crc;
}

bool sendCommand(const uint8_t* command) {
    Wire.beginTransmission(SHT30_ADDR);
    Wire.write(command, 2);
    return Wire.endTransmission() == 0;
}

bool devicePresent(uint8_t address) {
    Wire.beginTransmission(address);
    return Wire.endTransmission() == 0;
}

// A PaHUB (TCA9548A) also answers on 0x70, so confirm the QMP6988 chip id.
bool qmp6988Present() {
    Wire.beginTransmission(QMP6988_SLAVE_ADDRESS_L);
    Wire.write(QMP6988_CHIP_ID_REG);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom(static_cast<uint8_t>(QMP6988_SLAVE_ADDRESS_L), static_cast<uint8_t>(1)) != 1) return false;
    return Wire.read() == QMP6988_CHIP_ID;
}
} // namespace

bool ENV3::testSensorConnection() {
    if (!devicePresent(SHT30_ADDR) || !qmp6988Present()) return false;
    // QMP6988::begin restarts Wire on the same Port A pins at 400 kHz, which
    // the other external sensors (IMU_ext, TOF) also use.
    if (!m_qmp.begin(&Wire, QMP6988_SLAVE_ADDRESS_L, SDA_EXTERNAL, SCL_EXTERNAL, 400000U)) return false;
    sendCommand(SHT30_BREAK);
    delay(2);
    return readSht30();
}

// Reading an SHT30 that has no result ready makes it NACK, and on the ESP32
// I2C driver that stalls the bus for ~1 s. Waiting out the full conversion
// time before reading means the result is always ready.
bool ENV3::readSht30() {
    if (!sendCommand(SHT30_SINGLE_SHOT_HIGH)) return false;
    delay(SHT30_CONVERSION_MS);
    uint8_t data[6];
    if (Wire.requestFrom(SHT30_ADDR, static_cast<uint8_t>(sizeof(data))) != sizeof(data)) return false;
    for (uint8_t& byte : data) byte = Wire.read();
    if (sht30Crc(&data[0]) != data[2] || sht30Crc(&data[3]) != data[5]) return false;

    uint16_t rawTemp = (static_cast<uint16_t>(data[0]) << 8) | data[1];
    uint16_t rawHum = (static_cast<uint16_t>(data[3]) << 8) | data[4];
    m_temperature = -45.0f + 175.0f * rawTemp / 65535.0f;
    m_humidity = 100.0f * rawHum / 65535.0f;
    return true;
}

bool ENV3::readLiveMeasurement(LiveMeasurement& measurement) {
    measurement = LiveMeasurement();
    measurement.sensorType = getModel();

    // Timestamp the start of the measurement so records sit on the sampling
    // grid instead of being shifted by the SHT30 conversion time.
    uint32_t startedAt = millis();
    if (!readSht30()) return false;
    float pressurePa = m_qmp.calcPressure();
    if (pressurePa <= 0.0f) return false;

    measurement.timestamp = startedAt;
    measurement.values[TEMPERATURE] = m_temperature;
    measurement.values[HUMIDITY] = m_humidity;
    measurement.values[PRESSURE] = pressurePa / 100.0f;
    measurement.valueCount = MEASUREMENT_COUNT;
    measurement.valid = true;
    return true;
}

void ENV3::setSamplingRate(uint32_t callRateHz) {
    // Online measuring calls every unit at the session rate, which can be far
    // above what the ENV III supports. Decimate on the caller's own sampling
    // grid: at <= 5 Hz (Field logging) every call is sampled, at 100 Hz every
    // 20th call is. Following the caller's grid means its loop jitter can never
    // make us skip a sample it scheduled.
    uint32_t maxRate = getMaxSampleRateHz();
    m_decimation = callRateHz == 0 ? 0 : (callRateHz + maxRate - 1) / maxRate;
    m_callCount = 0;
    m_hasSampled = false;
}

bool ENV3::sampleDue() {
    if (m_decimation > 0) return (m_callCount++ % m_decimation) == 0;

    // Caller rate unknown (e.g. the configuration dry run, which loops as fast
    // as it can): limit by time so the 16 ms SHT30 read does not run every pass.
    uint32_t now = millis();
    if (m_hasSampled && now - m_lastSampleAt < 1000 / getMaxSampleRateHz()) return false;
    m_lastSampleAt = now;
    m_hasSampled = true;
    return true;
}

void ENV3::gatherData() {
    bool anyActive = false;
    for (size_t i = 0; i < MEASUREMENT_COUNT && i < m_configuration.size(); ++i) anyActive |= m_configuration[i].isActive;
    if (!anyActive || !sampleDue()) return;

    LiveMeasurement live;
    if (!readLiveMeasurement(live)) return;

    JsonObject measurement = DataStorage::getNewMeasurementObject();
    measurement["sensorType"] = getModel();
    JsonObject ms = measurement.createNestedObject("measurements");
    ms["t"] = live.timestamp;
    if (m_configuration[TEMPERATURE].isActive) ms["temp"] = live.values[TEMPERATURE];
    if (m_configuration[HUMIDITY].isActive) ms["hum"] = live.values[HUMIDITY];
    if (m_configuration[PRESSURE].isActive) ms["pres"] = live.values[PRESSURE];}
} // namespace Core2Client
