#include "executor.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "storage.hpp"
#include <iostream>
#include <string>

using namespace std;

int main() {
    string line;
    Storage storage;
    Lexer lexer;
    while (getline(cin, line)) {
        if (!lexer.feed(line)) {
            std::cerr << "Incorrect syntax" << std::endl;
            continue;
        }

        if (lexer.reached_end_of_command()) {
            auto command = parse(lexer.get_command());
            if (command != std::nullopt) {
                execute(*command, storage);
            }
            lexer.clear();
        }
    }
}
