#pragma once
#include "MQTT.h"
#include "fileStorage.h"
#include <string>
#include <ArduinoJson.h>

namespace Core2Client {
enum DataStorageType { LOCAL_STORAGE, MQTT_STORAGE };

class DataStorage {
  private:
    static DataStorageType storageType;
    static String filePath;

  public:
    static const String& getFileName();
    static void Initialize();
    static void StoreData(const JsonDocument& data);
    static void StoreData(const String& data);
    static void writeMessageSD(const String& data);
};
} // namespace Core2Client