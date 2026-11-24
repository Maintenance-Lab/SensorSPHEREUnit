#include "storage/dataStorage.h"
#include "communication/MQTTTopic.h"
#include "utils/logging.h"
#include "communication/MQTT.h"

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

bool DataStorage::beginLocalSession(uint32_t sampleRateHz, const String& sensorName) {
    if (!FileStorage::storageAvailable()) return false;
    flush();
    s_storageType = DataStorageType::LOCAL_STORAGE;
    s_maxBatchSize = 40;
    s_localStorageFilePath = FileStorage::newFilename();
    if (s_localStorageFilePath.length() == 0) return false;

    s_recordCount = 0;
    s_writeErrorCount = 0;
    s_sessionStart = millis();
    s_localSessionActive = true;
    resetBatch();

    String header = "{\"kind\":\"session\",\"format\":\"SensorSPHERE-NDJSON-1\",\"mac\":\"";
    header += MQTT::getMACAddress();
    header += "\",\"sensor\":\"" + sensorName + "\",\"sampleRateHz\":" + String(sampleRateHz) +
              ",\"startedAtMs\":" + String(s_sessionStart) + "}\n";
    if (!FileStorage::appendFile(s_localStorageFilePath, header)) {
        s_localSessionActive = false;
        s_writeErrorCount++;
        return false;
    }
    return true;
}

bool DataStorage::endLocalSession() {
    bool ok = flush();
    if (s_localSessionActive) {
        String footer = "{\"kind\":\"end\",\"elapsedMs\":" + String(millis() - s_sessionStart) +
                        ",\"records\":" + String(s_recordCount) + ",\"writeErrors\":" +
                        String(s_writeErrorCount) + "}\n";
        if (!FileStorage::appendFile(s_localStorageFilePath, footer)) {
            s_writeErrorCount++;
            ok = false;
        }
    }
    s_localSessionActive = false;
    return ok;
}

bool DataStorage::addMarker() {
    if (!s_localSessionActive) return false;
    bool ok = flush();
    String marker = "{\"kind\":\"marker\",\"elapsedMs\":" + String(millis() - s_sessionStart) +
                    ",\"record\":" + String(s_recordCount) + "}\n";
    bool markerStored = FileStorage::appendFile(s_localStorageFilePath, marker);
    if (!markerStored) s_writeErrorCount++;
    return ok && markerStored;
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
    return s_batchArray.createNestedObject();
}

// Must be called periodically to check time-based publishing
void DataStorage::update() {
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
    serializeJson(s_batchDoc, output);

    bool stored = storeData(output);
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
    String line = data;
    line += '\n';
    return FileStorage::appendFile(s_localStorageFilePath, line);
}
} // namespace Core2Client
