#pragma once

#include <map>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

enum class SortOrder { Asc, Dsc };

struct BetweenQuery {
    std::string from;
    std::string to;
};

struct MatchQuery {
    std::string pattern;
};

using Query = std::variant<BetweenQuery, MatchQuery>;

struct Node {
    std::map<char, Node> children;
    bool is_word = false;
};

class Trie {
private:
    Node root;

    size_t depth = 0;

public:
    bool insert(const std::string_view str);

    bool contains(const std::string_view str) const;

    std::vector<std::string> search(Query query = MatchQuery{ "*" }, SortOrder sort_order = SortOrder::Asc) const;

    void print_tree() const;
};
