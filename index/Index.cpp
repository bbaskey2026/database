#include "Index.h"

void Index::insert(const std::string& key, const std::string& value) {
    cache[key] = value;
}

bool Index::get(const std::string& key, std::string& outValue) const {
    auto it = cache.find(key);
    if (it != cache.end()) {
        outValue = it->second;
        return true;
    }
    return false;
}

bool Index::remove(const std::string& key) {
    auto it = cache.find(key);
    if (it != cache.end()) {
        cache.erase(it);
        return true;
    }
    return false;
}

const std::unordered_map<std::string, std::string>& Index::getAll() const {
    return cache;
}

void Index::clear() {
    cache.clear();
}
