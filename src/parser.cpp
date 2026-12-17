#include "parser.hpp"
#include <iostream>

std::optional<Command> parse(const std::vector<Token>& tokens) {
    if (tokens.size() < 2 || tokens.size() > 8) {
        std::cerr << "Wrong number of arguments." << std::endl;
        return std::nullopt;
    }

    if (tokens[0].type != TokenType::Command) {
        std::cerr << "Unknown command." << std::endl;
        return std::nullopt;
    }

    if (tokens[1].type != TokenType::Name) {
        std::cerr << "The command cannot be followed by another command, a key word or a string." << std::endl;
        return std::nullopt;
    }

    if (tokens[0].str == "CREATE") {
        if (tokens.size() > 2) {
            std::cerr << "Too many arguments." << std::endl;
            return std::nullopt;
        }

        return CreateCmd{tokens[1].str};
    } else if (tokens[0].str == "INSERT") {
        if (tokens.size() != 3) {
            std::cerr << "Wrong number of arguments." << std::endl;
            return std::nullopt;
        }

        if (tokens[2].type != TokenType::Value) {
            std::cerr << "Second argument for the INSERT command has to be a string." << std::endl;
            return std::nullopt;
        }

        return InsertCmd{tokens[1].str, tokens[2].str};
    } else if (tokens[0].str == "PRINT_TREE") {
        if (tokens.size() > 2) {
            std::cerr << "Too many arguments." << std::endl;
            return std::nullopt;
        }

        return PrintCmd{tokens[1].str};
    } else if (tokens[0].str == "CONTAINS") {
        if (tokens.size() != 3) {
            std::cerr << "Wrong number of arguments." << std::endl;
            return std::nullopt;
        }

        if (tokens[2].type != TokenType::Value) {
            std::cerr << "Second argument for the CONTAINS command has to be a string." << std::endl;
            return std::nullopt;
        }

        return ContainsCmd{tokens[1].str, tokens[2].str};
    } else if (tokens[0].str == "SEARCH") {
        if (tokens.size() == 2) {
            return SearchCmd{tokens[1].str, MatchQuery{"*"}, SortOrder::Asc};
        }

        if (tokens[2].type != TokenType::Specifier) {
            std::cerr << "If SEARCH command has more than two arguments, the third one has to be WHERE, ASC or DESC." << std::endl;
            return std::nullopt;
        }

        if (tokens[2].str == "WHERE") {
            if (tokens.size() < 5) {
                std::cerr << "Not enough arguments." << std::endl;
                return std::nullopt;
            }

            if (tokens[3].type != TokenType::Specifier) {
                std::cerr << "A WHERE specifier has to be followed by either BETWEEN or MATCH." << std::endl;
                return std::nullopt;
            }

            if (tokens[3].str == "BETWEEN") {
                if (tokens.size() < 7) {
                    std::cerr << "Not enough arguments." << std::endl;
                    return std::nullopt;
                }

                if (tokens[4].type != TokenType::Value || tokens[5].type != TokenType::Comma || tokens[6].type != TokenType::Value) {
                    std::cerr << "BETWEEN specifier has to be followed by two comma-separated strings." << std::endl;
                    return std::nullopt;
                }

                SortOrder order = SortOrder::Asc;
                if (tokens.size() == 8) {
                    if (tokens[7].type != TokenType::Specifier || (tokens[7].str != "ASC" && tokens[7].str != "DESC")) {
                        std::cerr << "Expected ASC or DESC." << std::endl;
                        return std::nullopt;
                    }
                    order = (tokens[7].str == "DESC") ? SortOrder::Dsc : SortOrder::Asc;
                }

                return SearchCmd{tokens[1].str, BetweenQuery{tokens[4].str, tokens[6].str}, order};
            } else if (tokens[3].str == "MATCH") {
                if (tokens.size() > 6) {
                    std::cerr << "Too many arguments." << std::endl;
                    return std::nullopt;
                }

                if (tokens[4].type != TokenType::Value) {
                    std::cerr << "MATCH specifier has to be followed by a string." << std::endl;
                    return std::nullopt;
                }

                SortOrder order = SortOrder::Asc;
                if (tokens.size() == 6) {
                    if (tokens[5].type != TokenType::Specifier || (tokens[5].str != "ASC" && tokens[5].str != "DESC")) {
                        std::cerr << "Expected ASC or DESC." << std::endl;
                        return std::nullopt;
                    }
                    order = (tokens[5].str == "DESC") ? SortOrder::Dsc : SortOrder::Asc;
                }

                return SearchCmd{tokens[1].str, MatchQuery{tokens[4].str}, order};
            } else {
                std::cerr << "A WHERE specifier has to be followed by either BETWEEN or MATCH." << std::endl;
                return std::nullopt;
            }
        } else if (tokens[2].str == "ASC" || tokens[2].str == "DESC") {
            if (tokens.size() > 3) {
                std::cerr << "Too many arguments." << std::endl;
                return std::nullopt;
            }

            SortOrder order = (tokens[2].str == "DESC") ? SortOrder::Dsc : SortOrder::Asc;
            return SearchCmd{tokens[1].str, MatchQuery{"*"}, order};
        } else {
            std::cerr << "If SEARCH command has more than two arguments, the third one has to be WHERE, ASC or DESC." << std::endl;
            return std::nullopt;
        }
    } else {
        std::cerr << "Unknown command." << std::endl;
        return std::nullopt;
    }
}
