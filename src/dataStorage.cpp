#include "dataStorage.h"
#include "utils/logging.h"

namespace Core2Client {
DataStorageType DataStorage::storageType = DataStorageType::MQTT_STORAGE;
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

void DataStorage::StoreData(const JsonDocument& data) {
    static const size_t BUFFER_SIZE = 1024;
    static char buffer[BUFFER_SIZE];
    size_t bytesWritten = serializeJson(data, buffer, BUFFER_SIZE);
    if (bytesWritten == 0 || bytesWritten >= BUFFER_SIZE - 1) {
        LOGLN("Error: JSON serialization failed or buffer too small.");
        return;
    }
    if (bytesWritten < BUFFER_SIZE - 1) {
        buffer[bytesWritten] = '\n';
        buffer[bytesWritten + 1] = '\0';
        bytesWritten += 1;
    } else {
        Serial.println("Warning: No space to append newline character.");
    }

    StoreData(buffer);
}

void DataStorage::StoreData(const String& data) {
    switch (storageType) {
    case DataStorageType::LOCAL_STORAGE:
        writeMessageSD(data);
        break;
    case DataStorageType::MQTT_STORAGE:
        MQTT::writeMessage(data);
        break;
    }
}

void DataStorage::writeMessageSD(const String& data) { FileStorage::appendFile(filePath, String(data.c_str())); }
} // namespace Core2Client