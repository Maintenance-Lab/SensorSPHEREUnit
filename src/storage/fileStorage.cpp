#include "fileStorage.h"
#include "utils/executionTimer.h"
#include "utils/logging.h"
#include <M5Core2.h>
#include <SD.h>
#include <SPI.h>

namespace Core2Client {
namespace {
// M5Core2 microSD slot is on the VSPI bus.
constexpr int SD_SCK_PIN = 18;
constexpr int SD_MISO_PIN = 38;
constexpr int SD_MOSI_PIN = 23;
}

String FileStorage::createFileName(int index) { return "/data" + String(index) + ".txt"; }

bool FileStorage::storageAvailable() {
    if (SD.cardType() != CARD_NONE) return true;

    // Re-init the SPI bus explicitly: other peripherals (LCD, microphone I2S)
    // may have left it in a state where SD.begin() alone cannot find the card.
    SD.end();
    SPI.begin(SD_SCK_PIN, SD_MISO_PIN, SD_MOSI_PIN, TFCARD_CS_PIN);
    for (int attempt = 0; attempt < 3; ++attempt) {
        if (SD.begin(TFCARD_CS_PIN, SPI, 4000000) && SD.cardType() != CARD_NONE) {
            return true;
        }
        SD.end();
        delay(50);
    }
    LOGLN("FileStorage: SD initialization failed");
    return false;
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

bool FileStorage::appendFile(const String& path, const String& data) {
    if (!SD.exists(path.c_str())) {
        createFile(SD, path, FILE_APPEND);
        if (!SD.exists(path.c_str())) {
            LOG("FileStorage: Failed to create file: ");
            LOGLN(path);
            return false;
        }
    }

    File file = openFile(SD, path, FILE_APPEND);
    if (!file)
        return false;
    size_t written = file.print(data);
    file.close();
    return written == data.length();
}

bool FileStorage::appendFile(int index, const String& data) {
    String path = createFileName(index);
    return appendFile(path, data);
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

String FileStorage::newFilename() {
    for (int index = 1; index < 10000; ++index) {
        String path = createFileName(index);
        if (!SD.exists(path.c_str())) return path;
    }
    return "";
}

}; // namespace Core2Client
