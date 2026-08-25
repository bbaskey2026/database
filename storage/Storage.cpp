#include "Storage.h"
#include <fstream>
#include <iostream>

Storage::Storage(const std::string& dbFile) : dbFile(dbFile) {}

void Storage::setDbFile(const std::string& file) {
    dbFile = file;
}

bool Storage::load(std::unordered_map<std::string, std::string>& outCache) {
    std::ifstream file(dbFile);
    if (!file) {
        return false; // File doesn't exist yet, which is fine
    }

    outCache.clear();
    std::string line;
    while (std::getline(file, line)) {
        size_t separator = line.find('|');
        if (separator == std::string::npos)
            continue;

        std::string key = line.substr(0, separator);
        std::string value = line.substr(separator + 1);
        outCache[key] = value;
    }
    return true;
}

bool Storage::save(const std::unordered_map<std::string, std::string>& cache) {
    std::ofstream file(dbFile);
    if (!file) {
        std::cerr << "Error opening database for writing\n";
        return false;
    }

    for (const auto& pair : cache) {
        file << pair.first << "|" << pair.second << "\n";
    }
    return true;
}
