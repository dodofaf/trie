#include "lexer.hpp"
#include "token.hpp"
#include <cctype>

namespace {
    constexpr size_t MAX_NORMAL_COMMAND_LENGTH = 8;
}

Lexer::Lexer() : end_of_command(false) {
    tokens.reserve(MAX_NORMAL_COMMAND_LENGTH);
}

bool Lexer::feed(std::string_view line) {
    size_t start = 0;
    bool is_string = false;
    bool in_quotes = false;
    for (size_t i=0;!end_of_command && i<=line.length();++i) {
        if (!in_quotes && (i == line.length() || isspace(line[i]) || line[i] == ';' || line[i] == ',')) {
            if (i != start) {
                if (is_string) {
                    if (line[start] == '\"' && line[start] == line[i-1]) {
                        tokens.emplace_back(TokenType::Value, std::string(line.substr(start+1, i-start-2)));
                    } else {
                        this->clear();
                        return false;
                    }
                    is_string = false;
                } else {
                    std::string tmp(line.substr(start, i-start));
                    
                    for (auto & c : tmp) {
                        c = toupper(c);
                    }

                    if (tmp == "CREATE" || tmp == "INSERT" || tmp == "PRINT_TREE" || tmp == "CONTAINS" || tmp == "SEARCH") {
                        tokens.emplace_back(TokenType::Command, tmp);
                    } else if (tmp == "WHERE" || tmp == "BETWEEN" || tmp == "MATCH" || tmp == "ASC" || tmp == "DESC") {
                        tokens.emplace_back(TokenType::Specifier, tmp);
                    } else {
                        tokens.emplace_back(TokenType::Name, std::string(line.substr(start, i-start)));
                    }
                }
            }
            if (i < line.length() && line[i] == ',') {
                tokens.emplace_back(TokenType::Comma, ",");
            }
            if (i < line.length() && line[i] == ';') {
                end_of_command = true;
            }
            start = i+1;
        } else {
            if (i < line.length() && line[i] == '\"') {
                if (is_string && !in_quotes) {
                    this->clear();
                    return false;
                }
                is_string = true;
                in_quotes = !in_quotes;
            }
        }
    }
    
    if (in_quotes) {
        this->clear();
        return false;
    }

    return true;
}

bool Lexer::reached_end_of_command() const {
    return end_of_command;
}

std::vector<Token> Lexer::get_command() const {
    return tokens;
}

void Lexer::clear() {
    tokens.clear();
    end_of_command = false;
}
