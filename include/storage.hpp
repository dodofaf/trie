#pragma once

#include "trie.hpp"
#include <string>
#include <unordered_map>

class Storage{
private:
    std::unordered_map<std::string, Trie> sets;

public:
    bool add_set(const std::string &name);

    bool contains(const std::string &name);

    Trie* get_set(const std::string &name);
};
