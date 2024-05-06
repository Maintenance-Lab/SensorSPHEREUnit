#include "dataStorage.h"

namespace Core2Client {
DataStorageType DataStorage::storageType = DataStorageType::LOCAL_STORAGE;
String DataStorage::filePath = "";

void DataStorage::Initialize() {
    switch (storageType) {
    case DataStorageType::LOCAL_STORAGE:
        filePath = FileStorage::newFilename();
        break;
    case DataStorageType::MQTT_STORAGE:
        filePath = "MQTT";
        break;
    }
}

const String& DataStorage::getFileName() { return filePath; }
void DataStorage::StoreData(const std::string& data) {
    switch (storageType) {
    case DataStorageType::LOCAL_STORAGE:
        writeMessageSD(data);
        break;
    case DataStorageType::MQTT_STORAGE:
        MQTT::writeMessage(data);
        break;
    }
}

void DataStorage::writeMessageSD(const std::string& data) { FileStorage::appendFile(filePath, String(data.c_str())); }
} // namespace Core2Client