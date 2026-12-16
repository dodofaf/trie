#include "storage.hpp"

bool Storage::add_set(const std::string &name) {
    if (sets.find(name) == sets.end()) {
        sets[name];
        return true;
    }

    return false;
}

bool Storage::contains(const std::string &name) {
    return sets.contains(name);
}

Trie* Storage::get_set(const std::string &name) {
    auto it = sets.find(name);
    if (it == sets.end()) {
        return nullptr;
    }

    return &it->second;
}
