#include "trie.hpp"
#include <algorithm>
#include <iostream>
#include <ranges>
#include <string>
#include <string_view>
#include <variant>

bool Trie::insert(const std::string_view str) {
    Node *node = &root;
    for (char c : str) {
        node = &node->children[c];
    }
    bool result = !node->is_word;
    node->is_word = true;
    depth = std::max(depth, str.length());
    return result;
}

bool Trie::contains(const std::string_view str) const {
    Node const *node = &root;
    for (char c : str) {
        if (node->children.find(c) == node->children.end()) {
            return false;
        }
        node = &node->children.find(c)->second;
    }
    return node->is_word;
}

namespace {

void expand_stars(std::vector<bool>& states, std::string_view pattern) {
    for (size_t i = 0; i < pattern.size(); ++i) {
        if (states[i] && pattern[i] == '*') {
            states[i + 1] = true;
        }
    }
}

std::vector<bool> step(const std::vector<bool>& states, std::string_view pattern, char ch) {
    std::vector<bool> next(pattern.size() + 1, false);
    for (size_t i = 0; i < pattern.size(); ++i) {
        if (!states[i]) {
            continue;
        }
        if (pattern[i] == '*') {
            next[i] = true;
        } else if (pattern[i] == '?' || pattern[i] == ch) {
            next[i + 1] = true;
        }
    }
    expand_stars(next, pattern);
    return next;
}

void match_search(const Node* node,
                  std::string& word,
                  std::string_view pattern,
                  const std::vector<bool>& states,
                  SortOrder sort_order,
                  std::vector<std::string>& result) {
    if (sort_order == SortOrder::Asc && node->is_word && states[pattern.size()]) {
        result.push_back(word);
    }

    auto visit_child = [&](char ch, const Node& child) {
        auto next = step(states, pattern, ch);
        if (std::none_of(next.begin(), next.end(), [](bool b) { return b; })) {
            return;
        }
        word.push_back(ch);
        match_search(&child, word, pattern, next, sort_order, result);
        word.pop_back();
    };

    if (sort_order == SortOrder::Asc) {
        for (const auto& [ch, child] : node->children) {
            visit_child(ch, child);
        }
    } else {
        for (const auto& [ch, child] : std::views::reverse(node->children)) {
            visit_child(ch, child);
        }
    }

    if (sort_order == SortOrder::Dsc && node->is_word && states[pattern.size()]) {
        result.push_back(word);
    }
}

void between_search(const Node* node,
                  std::string& word,
                  std::string_view from,
                  std::string_view to,
                  bool tight_low,
                  bool tight_high,
                  SortOrder sort_order,
                  std::vector<std::string>& result) {
    size_t d = word.length();

    if (sort_order == SortOrder::Asc && node->is_word && !(tight_low && d < from.size())) {
        result.push_back(word);
    }
    
    auto visit_child = [&](char ch, const Node& child) {
        if ((tight_low && d < from.length() && ch < from[d]) || (tight_high && ch > to[d])) {
            return;
        }
        bool next_tight_low = tight_low && d < from.length() && ch == from[d];
        bool next_tight_high = tight_high && ch == to[d];
        word.push_back(ch);
        between_search(&child, word, from, to, next_tight_low, next_tight_high,sort_order, result);
        word.pop_back();
    };
    
    if (!(tight_high && d == to.length())) {
        if (sort_order == SortOrder::Asc) {
            for (const auto& [ch, child] : node->children) {
                visit_child(ch, child);
            }
        } else {
            for (const auto& [ch, child] : std::views::reverse(node->children)) {
                visit_child(ch, child);
            }
        }
    }

    if (sort_order == SortOrder::Dsc && node->is_word && !(tight_low && d < from.size())) {
        result.push_back(word);
    }
}

void print_node(const Node& node, const std::string& prefix) {
    size_t idx = 0;
    size_t count = node.children.size();
    for (const auto& [ch, child] : node.children) {
        bool is_last = (++idx == count);
        std::cout << prefix << (is_last ? "└── " : "├── ") << ch;
        if (child.is_word) {
            std::cout << " *";
        }
        std::cout << '\n';
        print_node(child, prefix + (is_last ? "    " : "│   "));
    }
}

} // namespace

std::vector<std::string> Trie::search(Query query, SortOrder sort_order) const {
    std::vector<std::string> result;
    if (const auto* match_query = std::get_if<MatchQuery>(&query)) {
        std::string_view pattern = match_query->pattern;
        std::string word;
        word.reserve(depth);

        std::vector<bool> init(pattern.size() + 1, false);
        init[0] = true;
        expand_stars(init, pattern);

        match_search(&root, word, pattern, init, sort_order, result);
    } else {
        const auto* between_query = std::get_if<BetweenQuery>(&query);
        std::string_view from = between_query->from;
        std::string_view to = between_query->to;
        if (from <= to) {
            std::string word;
            word.reserve(depth);

            between_search(&root, word, from, to, true, true, sort_order, result);
        }
    }
    return result;
}

void Trie::print_tree() const {
    if (root.children.empty() && !root.is_word) {
        std::cout << "(empty)\n";
        return;
    }
    std::cout << "[root]" << (root.is_word ? " *" : "") << '\n';
    print_node(root, "");
}
