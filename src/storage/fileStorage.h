#pragma once
#include "FS.h"

namespace Core2Client {
class FileStorage {
  public:
    // Checks if an SD card is available
    static bool storageAvailable();

    // Creates a filename for a given index
    static String createFileName(int index);

    // Opens a file with the given path in either append or write mode
    static File openFile(fs::FS& fs, const String& path, const char* mode);

    // Creates a new file and writes a message to it
    static void createFile(fs::FS& fs, const String& path, const char* mode);

    // Appends data to a file, creating the file if it doesn't exist
    static bool appendFile(int index, const String& message);
    static bool appendFile(const String& path, const String& message);

    // Overwrites or creates a file
    static void writeFile(const String& path, const String& message);

    // Reads a file as a string
    static String readFile(const String& path);

    // Counts the number of files in the root directory
    static int countNumberOfFiles();

    // Next unused session file name: /data<N>.csv, or /data<N>_<tag>.csv with a tag
    static String newFilename(const String& tag = "");
};
} // namespace Core2Client
