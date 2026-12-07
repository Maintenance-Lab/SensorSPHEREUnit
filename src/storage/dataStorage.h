#pragma once
#include "communication/MQTT.h"
#include "configuration/property.h"
#include "storage/fileStorage.h"
#include <ArduinoJson.h>
#include <string>
#include <vector>

namespace Core2Client {
class MQTTTopic;

enum DataStorageType { LOCAL_STORAGE, MQTT_STORAGE };
constexpr uint32_t STORAGE_BATCH_DOCUMENT_SIZE = 8196;
// Hard cap on records held in RAM while retrying a failed SD write. Prevents
// unbounded memory growth if the SD card stays unavailable for a long time.
constexpr size_t STORAGE_MAX_RETAINED_RECORDS = 400;

class DataStorage {
  public:
    static void Initialize(uint32_t publishInterval, DataStorageType storageType);
    // Field logging: records are written to SD as a plain CSV table (one row per
    // sample). The properties are used to give the columns readable names.
    static bool beginLocalSession(const std::vector<Property>& properties);
    static bool endLocalSession();
    static bool flush();
    static bool addMarker();
    static void enableDryRun(bool enable);
    static void update();
    static JsonObject getNewMeasurementObject();
    static const String& getFileName() { return s_localStorageFilePath; }
    static uint32_t getRecordCount() { return s_recordCount; }
    static uint32_t getWriteErrorCount() { return s_writeErrorCount; }
    static bool isLocalSessionActive() { return s_localSessionActive; }
    static bool storeData(const String& data);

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

    static bool publishBatch();
    static void resetBatch();

    static bool writeMessageSD(const String& data);
    static String batchToCsv();
    static String columnLabel(const String& key);

    static std::vector<Property> s_sessionProperties;
    static std::vector<String> s_csvColumns; // measurement keys, in column order
    static bool s_csvHeaderWritten;
    static uint32_t s_pendingMarkers;
    static uint32_t s_markerCount;
    static bool s_dryRun; // If true, don't actually send the data over MQTT, just log the data
    static bool s_localSessionActive;
    static uint32_t s_recordCount;
    static uint32_t s_writeErrorCount;
    static uint32_t s_sessionStart;
};
} // namespace Core2Client
