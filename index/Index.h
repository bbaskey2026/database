#ifndef INDEX_H
#define INDEX_H

#include <string>
#include <unordered_map>

class Index {
private:
    std::unordered_map<std::string, std::string> cache;

public:
    void insert(const std::string& key, const std::string& value);
    bool get(const std::string& key, std::string& outValue) const;
    bool remove(const std::string& key);
    const std::unordered_map<std::string, std::string>& getAll() const;
    void clear();
};

#endif // INDEX_H
