cmake_minimum_required(VERSION 3.16)
project(trie LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(trie
    src/main.cpp
    src/trie.cpp
    src/storage.cpp
    src/lexer.cpp
    src/parser.cpp
    src/executor.cpp
)

target_include_directories(trie PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(trie PRIVATE cxx_std_20)
target_compile_options(trie PRIVATE -Wall -Wextra -Wpedantic)
