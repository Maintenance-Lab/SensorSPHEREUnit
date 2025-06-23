#pragma once
#include "communication/MQTT.h"
#include "storage/fileStorage.h"
#include <ArduinoJson.h>
#include <string>

namespace Core2Client {
class MQTTTopic;

enum DataStorageType { LOCAL_STORAGE, MQTT_STORAGE };
constexpr uint32_t STORAGE_BATCH_DOCUMENT_SIZE = 8196;

class DataStorage {
  public:
    static void Initialize(uint32_t maxBatchSize, uint32_t publishInterval, DataStorageType storageType);
    static void enableDryRun(bool enable);
    static void update();
    static JsonObject getNewMeasurementObject();
    static const String& getFileName() { return s_localStorageFilePath; }
    static void storeData(const String& data);

  private:
    static DataStorageType s_storageType;
    static String s_localStorageFilePath;
    static MQTTTopic s_topic;

    static size_t s_maxBatchSize;
    static size_t s_currentBatchSize;
    static uint64_t s_lastPublishTime;
    static uint32_t s_publishInterval;
    static StaticJsonDocument<STORAGE_BATCH_DOCUMENT_SIZE> s_batchDoc;
    static JsonArray s_batchArray;

    static void publishBatch();
    static void resetBatch();

    static void writeMessageSD(const String& data);
    static bool s_dryRun; // If true, don't actually send the data over MQTT, just log the data
};
} // namespace Core2Client