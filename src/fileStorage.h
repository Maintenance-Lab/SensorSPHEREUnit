#pragma once
#include "FS.h"

class FileStorage {
    public:
        // Creates a filename for a given index
        static String createFileName(int index);

        // Opens a file with the given path in either append or write mode
        static File openFile(fs::FS &fs, const char* const path, bool appendMode = true);

        // Creates a new file and writes a message to it
        static void createFile(fs::FS &fs, const char* const path);

        // Appends data to a file, creating the file if it doesn't exist
        static void appendFile(int index, const String &message);
        static void appendFile(String path, const String &message);

        // Counts the number of files in the root directory
        static int countNumberOfFiles();

        // Generates a new filename based on the count of existing files
        static String newFilename();
};