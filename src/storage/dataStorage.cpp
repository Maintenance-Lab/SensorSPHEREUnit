#include "storage/dataStorage.h"
#include "communication/MQTTTopic.h"
#include "utils/logging.h"

namespace Core2Client {
DataStorageType DataStorage::s_storageType = DataStorageType::MQTT_STORAGE;
String DataStorage::s_localStorageFilePath = "";
size_t DataStorage::s_maxBatchSize = 0;
size_t DataStorage::s_currentBatchSize = 0;
uint64_t DataStorage::s_lastPublishTime = 0;
uint32_t DataStorage::s_publishInterval = 0;
MQTTTopic DataStorage::s_topic;
bool DataStorage::s_dryRun = false;

StaticJsonDocument<STORAGE_BATCH_DOCUMENT_SIZE> DataStorage::s_batchDoc;
JsonArray DataStorage::s_batchArray;

void DataStorage::Initialize(uint32_t maxBatchSize, uint32_t publishInterval, DataStorageType storageType) {
    s_maxBatchSize = maxBatchSize;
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
    ++s_currentBatchSize;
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

void DataStorage::publishBatch() {
    if (s_currentBatchSize == 0) {
        return;
    }

    String output;
    serializeJson(s_batchDoc, output);

    storeData(output);

    resetBatch();
}

void DataStorage::resetBatch() {
    s_batchDoc.clear();
    JsonObject root = s_batchDoc.to<JsonObject>();
    s_batchArray = root.createNestedArray("batch");
    s_currentBatchSize = 0;
}

void DataStorage::storeData(const String& data) {
    if (s_dryRun) {
        LOG("Storing data (DRY RUN): ");
        LOGLN(data);
        return;
    }

    switch (s_storageType) {
    case DataStorageType::LOCAL_STORAGE:
        writeMessageSD(data);
        break;
    case DataStorageType::MQTT_STORAGE:
        MQTT::writeMessage(s_topic, data);
        break;
    }
}

void DataStorage::writeMessageSD(const String& data) {
    FileStorage::appendFile(s_localStorageFilePath, String(data.c_str()));
}
} // namespace Core2Client