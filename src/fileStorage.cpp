#include "fileStorage.h"
#include "utils/executionTimer.h"
#include "utils/logging.h"
#include <SD.h>

namespace Core2Client {
String FileStorage::createFileName(int index) { return "/data" + String(index) + ".txt"; }

bool FileStorage::storageAvailable() {
    int cardType = SD.cardType();
    return cardType == CARD_SD || cardType == CARD_SDHC;
}

File FileStorage::openFile(fs::FS& fs, const String& path, const char* mode) {
    File file = fs.open(path.c_str(), mode);
    if (!file) {
        LOG("FileStorage: failed to open file: ");
        LOGLN(path);
        return File();
    }
    if (file.isDirectory()) {
        LOG("FileStorage: path is a directory: ");
        LOGLN(path);
        return File();
    }
    return file;
}

void FileStorage::createFile(fs::FS& fs, const String& path, const char* mode) {
    File file = openFile(fs, path, mode);
    if (!file) {
        LOG("FileStorage: Failed to create file: ");
        LOGLN(path);
        return;
    }
    file.close();
}

void FileStorage::appendFile(const String& path, const String& data) {
    if (!SD.exists(path.c_str())) {
        createFile(SD, path, FILE_APPEND);
        if (!SD.exists(path.c_str())) {
            LOG("FileStorage: Failed to create file: ");
            LOGLN(path);
            return;
        }
    }

    File file = openFile(SD, path, FILE_APPEND);
    if (!file)
        return;
    file.print(data);
    file.close();
}

void FileStorage::appendFile(int index, const String& data) {
    String path = createFileName(index);
    appendFile(path, data);
}

void FileStorage::writeFile(const String& path, const String& message) {
    File file = openFile(SD, path.c_str(), FILE_WRITE);
    if (!file) {
        LOG("FileStorage: Failed to open file for writing: ");
        LOGLN(path);
        return;
    }

    // Write the message to the file
    file.print(message);
    file.close();
}

String FileStorage::readFile(const String& path) {
    File file = openFile(SD, path.c_str(), FILE_READ);
    if (!file)
        return "";
    String toRet = file.readString();
    file.close();
    return toRet;
}

int FileStorage::countNumberOfFiles() {
    int fileCount = 0;
    File root = SD.open("/");
    while (File entry = root.openNextFile()) {
        if (!entry.isDirectory()) {
            fileCount++;
        }
        entry.close();
    }
    return fileCount;
}

String FileStorage::newFilename() { return createFileName(countNumberOfFiles() + 1); }

}; // namespace Core2Client