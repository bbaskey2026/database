#include "Database.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>

Database::Database(const std::string& dbFile) : storage("default.db"), activeTable("default") {
    loadTablesList();
    // Ensure default table is loaded
    load();
}

void Database::loadTablesList() {
    tables.clear();
    std::ifstream file("tables.txt");
    if (!file) {
        // First run: create tables.txt with default table
        tables.push_back("default");
        saveTablesList();
        return;
    }

    std::string name;
    while (std::getline(file, name)) {
        if (!name.empty()) {
            tables.push_back(name);
        }
    }

    // Double check that default table is in the list
    if (std::find(tables.begin(), tables.end(), "default") == tables.end()) {
        tables.push_back("default");
        saveTablesList();
    }
}

void Database::saveTablesList() const {
    std::ofstream file("tables.txt");
    if (!file) {
        std::cerr << "Error writing to tables.txt\n";
        return;
    }
    for (const auto& name : tables) {
        file << name << "\n";
    }
}

bool Database::load() {
    std::unordered_map<std::string, std::string> tempCache;
    // Load active table file (e.g. default.db, users.db)
    if (storage.load(tempCache)) {
        index.clear();
        for (const auto& pair : tempCache) {
            index.insert(pair.first, pair.second);
        }
        return true;
    }
    return false;
}

void Database::put(const std::string& key, const std::string& value) {
    index.insert(key, value);
    storage.save(index.getAll());
}

bool Database::get(const std::string& key, std::string& outValue) const {
    return index.get(key, outValue);
}

bool Database::remove(const std::string& key) {
    if (index.remove(key)) {
        storage.save(index.getAll());
        return true;
    }
    return false;
}

const std::unordered_map<std::string, std::string>& Database::getAll() const {
    return index.getAll();
}

bool Database::createTable(const std::string& tableName) {
    // Validate table name is alphanumeric/underscore
    if (tableName.empty()) return false;
    for (char c : tableName) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '_') {
            return false;
        }
    }

    // Check if it already exists
    if (std::find(tables.begin(), tables.end(), tableName) != tables.end()) {
        return false;
    }

    tables.push_back(tableName);
    saveTablesList();

    // Create empty database file for this table
    std::ofstream file(tableName + ".db", std::ios::app);
    return true;
}

bool Database::switchTable(const std::string& tableName) {
    auto it = std::find(tables.begin(), tables.end(), tableName);
    if (it == tables.end()) {
        return false;
    }

    activeTable = tableName;
    storage.setDbFile(activeTable + ".db");

    // Load new table's data into memory cache
    index.clear();
    load();
    return true;
}

std::vector<std::string> Database::getTables() const {
    return tables;
}

std::string Database::getActiveTable() const {
    return activeTable;
}

bool Database::getTableData(const std::string& tableName, std::unordered_map<std::string, std::string>& outData) const {
    auto it = std::find(tables.begin(), tables.end(), tableName);
    if (it == tables.end()) {
        return false;
    }
    Storage tempStorage(tableName + ".db");
    return tempStorage.load(outData);
}
