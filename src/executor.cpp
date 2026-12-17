#include "executor.hpp"
#include <iostream>

namespace {

template<class... Ts>
struct overloaded : Ts... { using Ts::operator()...; };

}


void execute(const Command& command, Storage& storage) {


    std::visit(overloaded{
        [&](const CreateCmd& cmd) {
                if (storage.contains(cmd.set_name)) {
                    std::cout << "This set already exists." << std::endl;
                    return;
                }
                
                storage.add_set(cmd.set_name);
                std::cout << "Successfully created set: " << cmd.set_name << std::endl;
            },
        [&](const InsertCmd& cmd) {
                if (!storage.contains(cmd.set_name)) {
                    std::cout << "No matching set found." << std::endl;
                    return;
                }
                if (storage.get_set(cmd.set_name)->insert(cmd.value)) {
                    std::cout << "\"" << cmd.value << "\" was successfully inserted into " << cmd.set_name << std::endl;
                } else {
                    std::cout << "\"" << cmd.value << "\" was already in " << cmd.set_name << std::endl;
                }
            },
        [&](const PrintCmd& cmd) {
                if (!storage.contains(cmd.set_name)) {
                    std::cout << "No matching set found." << std::endl;
                    return;
                }
                storage.get_set(cmd.set_name)->print_tree();
            },
        [&](const ContainsCmd& cmd) {
                if (!storage.contains(cmd.set_name)) {
                    std::cout << "No matching set found." << std::endl;
                    return;
                }
                if (storage.get_set(cmd.set_name)->contains(cmd.value)) {
                    std::cout << cmd.set_name << " contains \"" << cmd.value << "\"" << std::endl;
                } else {
                    std::cout << cmd.set_name << " doesn't contain \"" << cmd.value << "\"" << std::endl;
                }
            },
        [&](const SearchCmd& cmd) {
                if (!storage.contains(cmd.set_name)) {
                    std::cout << "No matching set found." << std::endl;
                    return;
                }
                
                std::vector<std::string> result = storage.get_set(cmd.set_name)->search(cmd.query, cmd.order);
                
                if (result.empty()) {
                    std::cout << "No strings satisfy set query." << std::endl;
                } else {
                    std::cout << "Following strings satisfy set query:" << std::endl;
                    for (const auto& str : result) {
                        std::cout << "\t\"" << str << "\"" << std::endl;
                    }
                }
            },
    }, command);
}
