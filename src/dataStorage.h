#pragma once
#include "MQTT.h"
#include "fileStorage.h"
#include <string>

namespace Core2Client {
enum DataStorageType { LOCAL_STORAGE, MQTT_STORAGE };

class DataStorage {
  private:
    static DataStorageType storageType;
    static String filePath;

  public:
    static void StoreData(const std::string& data);
    static void writeMessageSD(const std::string& data);
};
} // namespace Core2Client