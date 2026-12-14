#include "storage/dataStorage.h"
#include "communication/MQTTTopic.h"
#include "utils/logging.h"
#include "communication/MQTT.h"
#include <SD.h>

namespace Core2Client {
DataStorageType DataStorage::s_storageType = DataStorageType::MQTT_STORAGE;
String DataStorage::s_localStorageFilePath = "";
size_t DataStorage::s_maxBatchSize = 12;
size_t DataStorage::s_currentBatchSize = 0;
uint64_t DataStorage::s_lastPublishTime = 0;
uint32_t DataStorage::s_publishInterval = 0;
MQTTTopic DataStorage::s_topic;
bool DataStorage::s_dryRun = false;
bool DataStorage::s_localSessionActive = false;
uint32_t DataStorage::s_recordCount = 0;
uint32_t DataStorage::s_writeErrorCount = 0;
uint32_t DataStorage::s_sessionStart = 0;
std::vector<Property> DataStorage::s_sessionProperties;
std::vector<String> DataStorage::s_csvColumns;
bool DataStorage::s_csvHeaderWritten = false;
uint32_t DataStorage::s_pendingMarkers = 0;
uint32_t DataStorage::s_markerCount = 0;
fs::File DataStorage::s_localFile;
String DataStorage::s_fieldTag;
uint32_t DataStorage::s_lastSync = 0;
uint32_t DataStorage::s_lastWriteFailure = 0;
bool DataStorage::s_writeFailed = false;

namespace {
// How often a Field session syncs the open file to the card.
constexpr uint32_t LOCAL_SYNC_INTERVAL_MS = 2000;
// After a failed SD write, wait this long before touching the card again: each
// failing SPI call can block for up to 500 ms, which would stall sampling.
constexpr uint32_t WRITE_RETRY_BACKOFF_MS = 2000;
} // namespace

StaticJsonDocument<STORAGE_BATCH_DOCUMENT_SIZE> DataStorage::s_batchDoc;
JsonArray DataStorage::s_batchArray;

void DataStorage::Initialize(uint32_t publishInterval, DataStorageType storageType) {
    s_publishInterval = publishInterval;
    s_storageType = storageType;
    s_topic = MQTTTopic::create("data", "sendBatch");

    switch (storageType) {
    case DataStorageType::LOCAL_STORAGE:
        s_localStorageFilePath = FileStorage::newFilename();
        break;
    case DataStorageType::MQTT_STORAGE:
        s_localStorageFilePath = "MQTT";
        break;
    }
    s_maxBatchSize = 12;
    s_lastPublishTime = millis();
    resetBatch();
}

bool DataStorage::beginLocalSession(const std::vector<Property>& properties, const String& tag,
                                    uint32_t sampleRateHz) {
    if (!FileStorage::storageAvailable()) return false;
    flush();
    s_storageType = DataStorageType::LOCAL_STORAGE;
    // Hand rows to the file about every 100 ms. Writes go into the file's RAM
    // buffer; the card itself is only touched per 4 KB and at each sync.
    s_maxBatchSize = max<uint32_t>(1, sampleRateHz / 10);
    s_localStorageFilePath = FileStorage::newFilename(tag);
    if (s_localStorageFilePath.length() == 0) return false;

    s_recordCount = 0;
    s_writeErrorCount = 0;
    s_sessionStart = millis();
    s_fieldTag = tag;
    s_sessionProperties = properties;
    s_csvColumns.clear();
    s_csvHeaderWritten = false;
    s_pendingMarkers = 0;
    s_markerCount = 0;
    s_writeFailed = false;
    resetBatch();

    // Create the file now so a missing/full card is reported before recording.
    if (!openLocalFile(FILE_WRITE)) {
        s_writeErrorCount++;
        return false;
    }
    s_lastSync = millis();
    s_localSessionActive = true;
    return true;
}

bool DataStorage::openLocalFile(const char* mode) {
    if (s_localFile) s_localFile.close();
    s_localFile = SD.open(s_localStorageFilePath.c_str(), mode);
    return static_cast<bool>(s_localFile);
}

void DataStorage::serviceLocalSession() {
    if (!s_localSessionActive) return;
    uint32_t now = millis();
    if (now - s_lastSync < LOCAL_SYNC_INTERVAL_MS) return;
    // Stay on the +2, +4, +6 ... s grid from setSessionStart(), so the screen
    // repaints (at +2.5, +7.5 ... s) never coincide with a sync.
    s_lastSync += (now - s_lastSync) / LOCAL_SYNC_INTERVAL_MS * LOCAL_SYNC_INTERVAL_MS;
    flush();
    // fsync: puts the rows and the file size on the card, so at most ~2 s of
    // data is lost if power fails or the card is pulled.
    if (s_localFile) s_localFile.flush();
}

bool DataStorage::endLocalSession() {
    bool ok = flush();
    if (s_localSessionActive && !s_csvHeaderWritten) {
        // No samples were recorded: still leave a valid (header-only) table.
        if (!writeMessageSD("time_s,marker\r\n")) {
            s_writeErrorCount++;
            ok = false;
        }
    }
    if (s_localFile) s_localFile.close(); // close() syncs the remaining rows
    s_localSessionActive = false;
    return ok;
}

// The marker is stored in the "marker" column of the next sample row.
bool DataStorage::addMarker() {
    if (!s_localSessionActive) return false;
    s_pendingMarkers++;
    return true;
}

bool DataStorage::flush() {
    if (s_currentBatchSize == 0) return true;
    return publishBatch();
}

void DataStorage::enableDryRun(bool enable) { s_dryRun = enable; }

// Get a new measurement json object to write a measurement to
JsonObject DataStorage::getNewMeasurementObject() {
    if (s_dryRun) {
        static StaticJsonDocument<64> dummyDoc;
        dummyDoc.clear();
        return dummyDoc.to<JsonObject>();
    }
    if (s_currentBatchSize >= s_maxBatchSize) {
        publishBatch();
    }

    // If a store failed, publishBatch() keeps the unsaved records in the batch so they
    // can be retried. Guard against unbounded RAM growth if the SD card stays unavailable:
    // once we reach a hard retention cap we drop the oldest batch to stay alive.
    if (s_currentBatchSize >= STORAGE_MAX_RETAINED_RECORDS) {
        LOGLN("DataStorage: retention cap reached, dropping unsaved records");
        s_writeErrorCount++;
        resetBatch();
    }

    ++s_currentBatchSize;
    ++s_recordCount;
    JsonObject measurement = s_batchArray.createNestedObject();
    if (s_localSessionActive && s_pendingMarkers > 0) {
        s_pendingMarkers = 0;
        measurement["marker"] = ++s_markerCount;
    }
    return measurement;
}

// Must be called periodically to check time-based publishing
void DataStorage::update() {
    // A Field session writes and syncs from serviceLocalSession(), right after a
    // sample; a flush here would land at a random moment and delay a sample.
    if (s_localSessionActive) return;
    unsigned long now = millis();
    if ((now - s_lastPublishTime) >= s_publishInterval) {
        if (s_currentBatchSize > 0) {
            publishBatch();
        }
        s_lastPublishTime = now;
    }
}

bool DataStorage::publishBatch() {
    if (s_currentBatchSize == 0) {
        return true;
    }

    String output;
    bool csvHeaderPending = false;
    if (s_storageType == DataStorageType::LOCAL_STORAGE && s_localSessionActive) {
        csvHeaderPending = !s_csvHeaderWritten;
        output = batchToCsv();
    } else {
        serializeJson(s_batchDoc, output);
    }

    bool stored = storeData(output);
    if (stored && csvHeaderPending) s_csvHeaderWritten = true;
    if (!stored) {
        s_writeErrorCount++;
        if (s_storageType == DataStorageType::LOCAL_STORAGE) {
            // Field logging: never throw data away on a transient SD failure.
            // Keep the batch intact so the next flush retries the same records.
            LOGLN("DataStorage: SD write failed, retaining batch for retry");
            return false;
        }
        // MQTT: no persistence possible, reduce batch size and drop this batch.
        s_maxBatchSize -= 1;
        if (s_maxBatchSize < 1) s_maxBatchSize = 1;
        LOG("Failed to store data, reducing batch size to ");
        LOG(s_maxBatchSize);
        LOGLN();
    }

    resetBatch();
    return stored;
}

void DataStorage::resetBatch() {
    s_batchDoc.clear();
    JsonObject root = s_batchDoc.to<JsonObject>();
    root["mac"] = MQTT::getMACAddress();
    s_batchArray = root.createNestedArray("data");
    s_currentBatchSize = 0;
}

bool DataStorage::storeData(const String& data) {
    if (s_dryRun) {
        LOG("Storing data (DRY RUN): ");
        LOGLN(data);
        return true;
    }

    switch (s_storageType) {
    case DataStorageType::LOCAL_STORAGE:
        return writeMessageSD(data);
    case DataStorageType::MQTT_STORAGE:
        return MQTT::writeMessage(s_topic, data);
    }
    return false;
}

bool DataStorage::writeMessageSD(const String& data) {
    if (!s_localSessionActive) {
        String line = data;
        line += '\n';
        return FileStorage::appendFile(s_localStorageFilePath, line);
    }

    // Field session: CSV rows go to the file that stays open for the session.
    if (s_writeFailed) {
        if (millis() - s_lastWriteFailure < WRITE_RETRY_BACKOFF_MS) return false; // keep rows in RAM
        if (!openLocalFile(FILE_APPEND)) { // card back? continue at the end of the file
            s_lastWriteFailure = millis();
            return false;
        }
        s_writeFailed = false;
    }
    if (s_localFile && s_localFile.write(reinterpret_cast<const uint8_t*>(data.c_str()), data.length()) == data.length())
        return true;
    s_writeFailed = true;
    s_lastWriteFailure = millis();
    if (s_localFile) s_localFile.close();
    return false;
}

// "temp" -> "temperature_C", "hum" -> "humidity_%RH"; with a sensor tag:
// "aX" -> "MPU6886_int_acceleration_x_g". Keys that do not match a property
// alias keep their own name.
String DataStorage::columnLabel(const String& key) {
    // The IMUs write their temperature as "tmp" although the property alias is "temp".
    const String alias = key == "tmp" ? String("temp") : key;
    String prefix = s_fieldTag.length() ? s_fieldTag + "_" : String("");
    for (const auto& property : s_sessionProperties) {
        if (property.alias != alias) continue;
        String unit = property.unit;
        unit.replace("°", "");
        unit.replace(" ", "");
        return prefix + (unit.length() ? property.type + "_" + unit : property.type);
    }
    return prefix + key;
}

// One row per record: time_s (seconds since START), one column per value, marker.
String DataStorage::batchToCsv() {
    String csv;
    for (JsonObject record : s_batchArray) {
        JsonObject values = record["measurements"];
        if (s_csvColumns.empty()) {
            // Columns are taken from the first record, so they match what the
            // sensor actually writes (only active channels).
            for (JsonPair pair : values) {
                if (strcmp(pair.key().c_str(), "t") != 0) s_csvColumns.push_back(pair.key().c_str());
            }
        }
        if (!s_csvHeaderWritten && csv.length() == 0) {
            csv = "time_s";
            for (const auto& key : s_csvColumns) csv += "," + columnLabel(key);
            csv += ",marker\r\n";
        }

        uint32_t elapsed = values["t"].as<uint32_t>() - s_sessionStart;
        char time[16];
        snprintf(time, sizeof(time), "%lu.%03lu", (unsigned long)(elapsed / 1000), (unsigned long)(elapsed % 1000));
        csv += time;
        for (const auto& key : s_csvColumns) {
            csv += ',';
            JsonVariant value = values[key];
            if (!value.isNull()) {
                char number[24];
                serializeJson(value, number, sizeof(number));
                csv += number;
            }
        }
        csv += ',';
        if (record.containsKey("marker")) csv += record["marker"].as<uint32_t>();
        csv += "\r\n";
    }
    return csv;
}
} // namespace Core2Client
