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

    if(!storeData(output)){
        s_maxBatchSize -= 1;
        if(s_maxBatchSize < 1) s_maxBatchSize = 1;
        LOG("Failed to store data, reducing batch size to ");
        LOG(s_maxBatchSize);
        LOGLN();
    }

    resetBatch();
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
        writeMessageSD(data);
        return true;
    case DataStorageType::MQTT_STORAGE:
        return MQTT::writeMessage(s_topic, data);
    }
}

void DataStorage::writeMessageSD(const String& data) {
    FileStorage::appendFile(s_localStorageFilePath, String(data.c_str()));
}
} // namespace Core2Client