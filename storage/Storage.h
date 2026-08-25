#ifndef STORAGE_H
#define STORAGE_H

#include <string>
#include <unordered_map>

class Storage {
private:
    std::string dbFile;

public:
    explicit Storage(const std::string& dbFile);
    void setDbFile(const std::string& file);
    bool load(std::unordered_map<std::string, std::string>& outCache);
    bool save(const std::unordered_map<std::string, std::string>& cache);
};

#endif // STORAGE_H
