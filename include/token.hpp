#pragma once

#include <string>

enum class TokenType {
    Command,
    Specifier,
    Name,
    Value,
    Comma
};

struct Token {
    TokenType type;
    std::string str;
};
