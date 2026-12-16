#pragma once

#include "token.hpp"

#include <string_view>
#include <vector>

class Lexer {
private:
    std::vector<Token> tokens;
    
    bool end_of_command;
public:
    Lexer();

    bool feed(const std::string_view line);

    bool reached_end_of_command() const;
    
    std::vector<Token> get_command() const;

    void clear();
};
