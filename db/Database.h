#ifndef DATABASE_H
#define DATABASE_H

#include "../index/Index.h"
#include "../storage/Storage.h"
#include <string>
#include <vector>

class Database {
private:
    Index index;
    Storage storage;
    std::string activeTable;
    std::vector<std::string> tables;

    void saveTablesList() const;
    void loadTablesList();

public:
    explicit Database(const std::string& dbFile);
    bool load();
    void put(const std::string& key, const std::string& value);
    bool get(const std::string& key, std::string& outValue) const;
    bool remove(const std::string& key);
    const std::unordered_map<std::string, std::string>& getAll() const;

    bool createTable(const std::string& tableName);
    bool switchTable(const std::string& tableName);
    std::vector<std::string> getTables() const;
    std::string getActiveTable() const;
    bool getTableData(const std::string& tableName, std::unordered_map<std::string, std::string>& outData) const;
};

#endif // DATABASE_H
