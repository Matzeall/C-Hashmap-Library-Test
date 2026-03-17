set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

cmake_minimum_required(VERSION 3.10)
project(WordCounter C)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -std=c11 -Wall -Wextra -Wpedantic -Werror")

include_directories(include)

add_library(hashmap src/hashmap.c)

add_executable(word_counter apps/word_counter.c)

target_link_libraries(word_counter hashmap)
