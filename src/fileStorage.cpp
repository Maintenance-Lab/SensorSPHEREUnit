#include "fileStorage.h"
#include "utils/executionTimer.h"
#include "utils/logging.h"
#include <SD.h>

namespace Core2Client {
String FileStorage::createFileName(int index) { return "/data" + String(index) + ".txt"; }

File FileStorage::openFile(fs::FS& fs, const char* path, bool appendMode) {
    File file = appendMode ? fs.open(path, FILE_APPEND) : fs.open(path, FILE_WRITE);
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

void FileStorage::createFile(fs::FS& fs, const char* path) {
    File file = openFile(fs, path);
    if (!file)
        return;
    file.close();
}

void FileStorage::appendFile(String path, const String& data) {
    if (!SD.exists(path.c_str())) {
        createFile(SD, path.c_str());
    }

    File file = openFile(SD, path.c_str(), true);
    if (!file)
        return;
    file.print(data);
    file.close();
}

void FileStorage::appendFile(int index, const String& data) {
    String path = createFileName(index);
    appendFile(path, data);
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