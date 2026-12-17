#pragma once

#include "trie.hpp"

#include <string>
#include <variant>

struct CreateCmd {
    std::string set_name;
};

struct InsertCmd {
    std::string set_name;
    std::string value;
};

struct PrintCmd {
    std::string set_name;
};

struct ContainsCmd {
    std::string set_name;
    std::string value;
};

struct SearchCmd {
    std::string set_name;
    Query query;
    SortOrder order;
};

using Command = std::variant<CreateCmd, InsertCmd, PrintCmd, ContainsCmd, SearchCmd>;

